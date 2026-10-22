"""Source-shape search for one NonMatching function: find the statement order,
declaration style and declaration order that bring the compiled instruction
order (and then the register allocation) closest to retail.

MWCC schedules before it allocates registers, so a function whose residual is
"same instructions, different order/registers" is usually closed by moving
scalar assignments between statements, turning `f32 x = expr;` into a bare
declaration plus a later `x = expr;`, or reordering declarations. This tool
enumerates those moves automatically and scores each candidate by compiling
the real translation unit with its own ninja flags.

Workflow (each step prints what to do next):

    python tools/shape_search.py candidates [N]
        Lists NonMatching functions whose compiled size equals retail's (run
        `ninja build/GKREB2/report.json` first), closest match first.
    python tools/shape_search.py init src/game/Foo.c FooFunc
        Extracts FooFunc, builds the statement model, checks that regenerating
        the unchanged function still compiles to the same bytes, prints the
        baseline score and the search directory (tools/shape_work/FooFunc).
    python tools/shape_search.py run tools/shape_work/FooFunc --hours 2 [--workers 10] [--seed N]
        Simulated annealing. Logs to <dir>/search.log with "% done" lines and
        every NEW BEST; checkpoints the best candidate in <dir>/best.json.
        Several runs with different seeds may share a directory.
    python tools/shape_search.py show tools/shape_work/FooFunc
        Prints the best candidate's score and source.
    python tools/shape_search.py apply tools/shape_work/FooFunc
        Writes the best candidate into the real source file. Then verify as
        always: ninja build/GKREB2/src/<unit>.o, elfutil.py rawdiff on EVERY
        function of the unit, ninja build/GKREB2/report.json,
        tools/update_match_note.py <Func>.

Score: sched*1000 + full, where sched = register-blind instruction-sequence
distance to retail (+20 per instruction of length difference) and full = the
same distance with registers. 0 means byte-identical code. The score is not
the same thing as report.json's fuzzy percent, which can move the other way
on a small step; trust rawdiff and the report after applying.

What moves: a scalar local assigned exactly once (its definition may sit
anywhere between the definitions of what it reads and its first use); the
initializer/assignment style of each such local; the order of the leading
declarations. What stays put: field/pointer stores, calls, control flow and
multiply-assigned locals (they keep their relative order), so the search
never changes what the function computes.
"""
import difflib
import json
import os
import random
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elfutil  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK_ROOT = os.path.join(ROOT, "tools", "shape_work")
TYPE_WORDS = {"s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64", "int", "unsigned", "signed",
              "char", "short", "long", "float", "double", "void", "BOOL", "Vec", "Mtx", "register", "static",
              "const", "volatile", "struct", "enum", "union"}


# ---------------------------------------------------------------------------
# build flags
# ---------------------------------------------------------------------------
def unit_of(src_path):
    rel = os.path.relpath(os.path.abspath(src_path), os.path.join(ROOT, "src")).replace("\\", "/")
    return rel[:-2] if rel.endswith(".c") else rel


def ninja_flags(unit):
    """(compiler exe, flag string) for build/GKREB2/src/<unit>.o from build.ninja."""
    text = open(os.path.join(ROOT, "build.ninja"), encoding="utf-8").read()
    i = text.find("build build/GKREB2/src/" + unit + ".o:")
    if i < 0:
        raise SystemExit(f"{unit}: no build.ninja rule (is the file in configure.py and configured?)")
    block = text[i:text.find("\nbuild ", i + 1)]
    mw = re.search(r"mw_version = (\S+)", block).group(1)
    cflags = re.search(r"cflags = (.*?)\n  \w+ =", block, re.S).group(1)
    cflags = cflags.replace("$\n", "").replace("\n", " ")
    cflags = re.sub(r"\s+", " ", cflags).strip()
    exe = os.path.join(ROOT, "build", "compilers", mw, "mwcceppc.exe")
    if os.name != "nt":  # the compiler runs under wibo off Windows
        exe = os.path.join(ROOT, "build", "tools", "wibo") + '" "' + exe
    return exe, cflags


# ---------------------------------------------------------------------------
# extraction and parsing
# ---------------------------------------------------------------------------
def find_function(text, func):
    """(start, body_start, body_end, end): the definition's first line, the
    brace span of its body, and the end of the closing brace."""
    m = re.search(r"^[A-Za-z_][^;{}]*?\b" + re.escape(func) + r"\s*\([^;{}]*\)\s*\{", text, re.M)
    if not m:
        raise SystemExit(f"{func}: definition not found")
    body_start = m.end()
    depth, i = 1, body_start
    in_str = in_chr = in_lc = in_bc = False
    while i < len(text) and depth:
        c = text[i]
        if in_lc:
            if c == "\n": in_lc = False
        elif in_bc:
            if text.startswith("*/", i): in_bc = False; i += 1
        elif in_str:
            if c == "\\": i += 1
            elif c == '"': in_str = False
        elif in_chr:
            if c == "\\": i += 1
            elif c == "'": in_chr = False
        elif text.startswith("//", i): in_lc = True
        elif text.startswith("/*", i): in_bc = True
        elif c == '"': in_str = True
        elif c == "'": in_chr = True
        elif c == "{": depth += 1
        elif c == "}": depth -= 1
        i += 1
    return m.start(), body_start, i - 1, i


def split_statements(body):
    """Top-level statements of a function body, each with any trailing //
    comment kept. Brace blocks (if/for/while/switch/compound) are one
    statement, including else chains."""
    stmts, cur, depth, i = [], "", 0, 0
    in_str = in_chr = in_lc = in_bc = False
    n = len(body)
    while i < n:
        c = body[i]
        cur += c
        if in_lc:
            if c == "\n":
                in_lc = False
                if depth == 0 and cur.strip():
                    if not re.search(r"[;}]\s*//[^\n]*\n$", cur) and not cur.strip().startswith("//"):
                        pass
                    else:
                        stmts.append(cur); cur = ""
        elif in_bc:
            if body.startswith("*/", i): in_bc = False; cur += "/"; i += 1
        elif in_str:
            if c == "\\": cur += body[i + 1]; i += 1
            elif c == '"': in_str = False
        elif in_chr:
            if c == "\\": cur += body[i + 1]; i += 1
            elif c == "'": in_chr = False
        elif body.startswith("//", i): in_lc = True
        elif body.startswith("/*", i): in_bc = True; cur += "*"; i += 1
        elif c == '"': in_str = True
        elif c == "'": in_chr = True
        elif c == "{": depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                rest = body[i + 1:]
                if not re.match(r"\s*else\b", rest):
                    # swallow a trailing comment on the same line
                    m = re.match(r"[ \t]*//[^\n]*", rest)
                    if m: cur += m.group(0); i += len(m.group(0))
                    stmts.append(cur); cur = ""
        elif c == ";" and depth == 0:
            rest = body[i + 1:]
            m = re.match(r"[ \t]*//[^\n]*", rest)
            if m: cur += m.group(0); i += len(m.group(0))
            stmts.append(cur); cur = ""
        i += 1
    if cur.strip():
        stmts.append(cur)
    return [s.strip("\n") for s in stmts]


IDENT = re.compile(r"\b[A-Za-z_]\w*\b")


def strip_comments(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    return re.sub(r"//[^\n]*", " ", s)


def split_top_commas(s):
    out, cur, depth = [], "", 0
    for c in s:
        if c in "([{": depth += 1
        elif c in ")]}": depth -= 1
        if c == "," and depth == 0:
            out.append(cur); cur = ""
        else:
            cur += c
    out.append(cur)
    return [p.strip() for p in out if p.strip()]


class Item:
    """One statement of the function body."""

    def __init__(self, text):
        self.text = text.strip()
        self.code = strip_comments(self.text).strip()
        self.kind = "other"        # decl | assign | anchor | other
        self.typ = None            # decl: base type text
        self.names = []            # decl: [(name_with_array, init_or_None)]
        self.target = None         # assign: name
        self.uses = set()
        self.defs = set()
        self.anchor = True         # keeps relative order with other anchors
        self.parse()

    def parse(self):
        c = self.code
        if not c.endswith(";") or c.startswith(("if", "for", "while", "switch", "do", "return", "{", "#")):
            if c.startswith("return"):
                self.uses = set(IDENT.findall(c)) - {"return"}
            self.kind = "other"; self.anchor = True
            self.uses |= set(IDENT.findall(c))
            return
        body = c[:-1].strip()
        # declaration?  <type words...> name [= init] {, name [= init]}
        m = re.match(r"^((?:(?:register|static|const|volatile|unsigned|signed|struct|enum|union)\s+)*[A-Za-z_]\w*(?:\s*\*+)?)\s+(\**[A-Za-z_]\w*(?:\[[^\]]*\])?(?:\s*=.*)?(?:\s*,.*)?)$", body, re.S)
        if m and m.group(1).split()[-1].rstrip("*") not in ("return",) and self._looks_like_type(m.group(1)) and "(" not in m.group(1):
            self.kind = "decl"
            self.typ = re.sub(r"\s+", " ", m.group(1)).strip()
            for part in split_top_commas(m.group(2)):
                if "=" in part:
                    nm, init = part.split("=", 1)
                    nm, init = nm.strip(), init.strip()
                    self.names.append((nm, init))
                    self.uses |= set(IDENT.findall(init))
                else:
                    self.names.append((part.strip(), None))
            self.defs = {re.sub(r"\[.*", "", n.lstrip("*")) for n, _ in self.names}
            self.anchor = any("(" in (init or "") and not self._only_macros(init) for _, init in self.names)
            return
        # simple scalar assignment: name = expr
        m = re.match(r"^([A-Za-z_]\w*)\s*=(?!=)\s*(.+)$", body, re.S)
        if m and not re.search(r"[^=!<>]=(?!=)", m.group(2)):
            self.kind = "assign"
            self.target = m.group(1)
            self.defs = {self.target}
            self.uses = set(IDENT.findall(m.group(2)))
            self.anchor = ("(" in m.group(2) and not self._only_macros(m.group(2)))
            return
        # anything else (field/pointer stores, calls, compound assignments): anchor
        self.kind = "anchor"
        self.uses = set(IDENT.findall(body))
        self.anchor = True

    @staticmethod
    def _looks_like_type(t):
        w = t.replace("*", " ").split()
        return bool(w) and (w[-1] in TYPE_WORDS or w[-1][0].isupper() or w[-1].endswith("_t") or len(w) > 1)

    @staticmethod
    def _only_macros(expr):
        """Calls whose callee is an ALL-CAPS or known-pure name are treated as
        pure (macros, s_curve/lerp-style helpers). Anything else anchors."""
        for callee in re.findall(r"\b([A-Za-z_]\w*)\s*\(", expr):
            if callee in PURE or callee.isupper() or callee in ("s_curve", "lerp", "MIN", "MAX", "ABS", "CLAMP"):
                continue
            return False
        return True


PURE = set()


# ---------------------------------------------------------------------------
# model: items + movable scalars
# ---------------------------------------------------------------------------
class Model:
    def __init__(self, items, params):
        self.items = items
        self.params = set(params)
        # single-assignment scalars: declared (bare or with init) and assigned at most once overall
        assign_counts = {}
        for it in items:
            for d in it.defs:
                if it.kind == "decl":
                    for nm, init in it.names:
                        if init is not None:
                            assign_counts[re.sub(r"\[.*", "", nm.lstrip("*"))] = assign_counts.get(nm, 0) + 1
                elif it.kind == "assign":
                    assign_counts[d] = assign_counts.get(d, 0) + 1
            # compound/field/pointer writes to a scalar name make it multiply-defined
            if it.kind in ("anchor", "other"):
                for nm in re.findall(r"\b([A-Za-z_]\w*)\s*(?:\+\+|--|[-+*/|&^]?=(?!=))", it.code):
                    assign_counts[nm] = assign_counts.get(nm, 0) + 2
                for nm in re.findall(r"&\s*([A-Za-z_]\w*)", it.code):
                    assign_counts[nm] = assign_counts.get(nm, 0) + 2   # address taken: leave alone
        declared = {}
        for it in items:
            if it.kind == "decl":
                for nm, init in it.names:
                    base = re.sub(r"\[.*", "", nm.lstrip("*"))
                    if "[" in nm or nm.startswith("*") or it.typ.endswith("*"):
                        continue   # arrays/pointers: never restyled
                    declared[base] = (it.typ, nm)
        self.movable = {}   # name -> (type, init expr)
        for nm, (typ, raw) in declared.items():
            if assign_counts.get(nm, 0) != 1:
                continue
            init = None
            for it in items:
                if it.kind == "decl":
                    for n2, i2 in it.names:
                        if re.sub(r"\[.*", "", n2.lstrip("*")) == nm and i2 is not None:
                            init = i2
                elif it.kind == "assign" and it.target == nm:
                    init = it.code[:-1].split("=", 1)[1].strip()
                    if it.anchor:
                        init = None   # defined by a real call: fixed
            if init is not None:
                self.movable[nm] = (typ, init)
        # fixed sequence: every item except the definitions of movable scalars
        self.fixed = []
        for it in items:
            if it.kind == "decl":
                rest = [(n, i) for n, i in it.names if re.sub(r"\[.*", "", n.lstrip("*")) not in self.movable]
                if rest:
                    self.fixed.append(("decl", it, rest))
            elif it.kind == "assign" and it.target in self.movable:
                continue
            else:
                self.fixed.append(("stmt", it, None))
        self.decl_names = [re.sub(r"\[.*", "", n.lstrip("*")) for it in items if it.kind == "decl" for n, _ in it.names]

    def initial_state(self):
        """Positions reproduce the original order: each movable definition
        sits right before the fixed item that followed it originally."""
        pos = {}
        style = {}
        idx = 0
        for it in self.items:
            if it.kind == "decl":
                for n, i in it.names:
                    base = re.sub(r"\[.*", "", n.lstrip("*"))
                    if base in self.movable:
                        if i is not None:
                            pos[base] = idx; style[base] = "init"
                        else:
                            style[base] = "assign"
                rest = [(n, i) for n, i in it.names if re.sub(r"\[.*", "", n.lstrip("*")) not in self.movable]
                if rest: idx += 1
            elif it.kind == "assign" and it.target in self.movable:
                pos[it.target] = idx
            else:
                idx += 1
        for nm in self.movable:
            pos.setdefault(nm, 0)
        return {"pos": pos, "style": style, "order": list(self.decl_names), "seq": self._seq_names()}

    def _seq_names(self):
        """Movable names in the order their definitions appear in the source."""
        seq = []
        for it in self.items:
            if it.kind == "decl":
                for n, i in it.names:
                    base = re.sub(r"\[.*", "", n.lstrip("*"))
                    if base in self.movable and i is not None and base not in seq:
                        seq.append(base)
            elif it.kind == "assign" and it.target in self.movable and it.target not in seq:
                seq.append(it.target)
        return seq + [n for n in self.movable if n not in seq]

    def n_slots(self):
        return len(self.fixed) + 1

    def first_statement_slot(self):
        """Slot index of the first non-declaration fixed item (C89: declarations first)."""
        for i, (kind, it, _) in enumerate(self.fixed):
            if kind != "decl":
                return i
        return len(self.fixed)

    # --- legality ---------------------------------------------------------
    def def_slot(self, name, state):
        if name in self.movable:
            return state["pos"][name]
        # fixed definition: slot after the fixed item that defines it; params/globals: -1
        for i, (kind, it, rest) in enumerate(self.fixed):
            if name in it.defs or (kind == "decl" and any(re.sub(r"\[.*", "", n.lstrip("*")) == name for n, _ in rest)):
                return i + 1 if kind != "decl" or any(i2 is not None for _, i2 in rest) else -1
        return -1

    def first_use_slot(self, name, state):
        best = self.n_slots()
        for i, (kind, it, rest) in enumerate(self.fixed):
            if name in it.uses:
                best = min(best, i)
        for other, (typ, init) in self.movable.items():
            if other != name and name in set(IDENT.findall(init)):
                best = min(best, state["pos"][other])
        return best

    def legal_range(self, name, state):
        typ, init = self.movable[name]
        lo = 0
        for u in set(IDENT.findall(init)):
            if u in self.movable and u != name:
                lo = max(lo, state["pos"][u])          # same slot: emitted in seq order, checked below
            elif u not in self.params:
                lo = max(lo, self.def_slot(u, state))
        hi = self.first_use_slot(name, state)
        return lo, hi

    def valid(self, state):
        for nm in self.movable:
            lo, hi = self.legal_range(nm, state)
            p = state["pos"][nm]
            if p < lo or p > hi:
                return False
            if state["style"][nm] == "init" and p > self.first_statement_slot():
                return False
        # same-slot ordering: a movable that reads another movable in the same slot must come later in seq
        seq = state["seq"]
        for nm in self.movable:
            for u in set(IDENT.findall(self.movable[nm][1])):
                if u in self.movable and u != nm and state["pos"][u] == state["pos"][nm] and seq.index(u) > seq.index(nm):
                    return False
        return True

    # --- rendering --------------------------------------------------------
    def render(self, state, indent="    "):
        out = []
        # The declaration block follows state["order"], so a movable's bare
        # declaration (and an initialized one still in the block) keeps its
        # place among the fixed declarations; declaration order changes
        # register and stack allocation.
        lead = 0
        while lead < len(self.fixed) and self.fixed[lead][0] == "decl":
            lead += 1
        item_of = {}
        for i, (kind, it, rest) in enumerate(self.fixed[:lead]):
            for n, _ in rest:
                item_of[re.sub(r"\[.*", "", n.lstrip("*"))] = i
        done_items, declared_init = set(), set()

        def emit_decl_item(it, rest):
            parts = [f"{n} = {i2}" if i2 is not None else n for n, i2 in rest]
            comment = ""
            cm = re.search(r"(//[^\n]*)$", it.text)
            if cm: comment = " " + cm.group(1)
            out.append(f"{indent}{it.typ} {', '.join(parts)};{comment}")

        for nm in state["order"]:
            if nm in self.movable:
                typ, init = self.movable[nm]
                if state["style"][nm] == "assign":
                    out.append(f"{indent}{typ} {nm};")
                elif state["pos"][nm] < lead:
                    out.append(f"{indent}{typ} {nm} = {init};")
                    declared_init.add(nm)
            elif nm in item_of and item_of[nm] not in done_items:
                kind, it, rest = self.fixed[item_of[nm]]
                emit_decl_item(it, rest)
                done_items.add(item_of[nm])
        for i in range(lead):
            if i not in done_items:
                emit_decl_item(self.fixed[i][1], self.fixed[i][2])
                done_items.add(i)
        per_slot = {}
        for nm in state["seq"]:
            per_slot.setdefault(state["pos"][nm], []).append(nm)

        def emit_movables(slot):
            for nm in per_slot.get(slot, []):
                if nm in declared_init:
                    continue
                typ, init = self.movable[nm]
                if state["style"][nm] == "init":
                    out.append(f"{indent}{typ} {nm} = {init};")
                else:
                    out.append(f"{indent}{nm} = {init};")

        # Movables placed among the declarations come right after them.
        for i in range(lead):
            emit_movables(i)
        for i, (kind, it, rest) in enumerate(self.fixed):
            if i >= lead:
                emit_movables(i)
            if kind == "decl":
                if i not in done_items:
                    emit_decl_item(it, rest)
            else:
                for line in it.text.split("\n"):
                    out.append(indent + line.strip() if line.strip() else "")
        emit_movables(len(self.fixed))
        return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------
# scoring
# ---------------------------------------------------------------------------
import capstone  # noqa: E402

_md = capstone.Cs(capstone.CS_ARCH_PPC, capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_32
                  | capstone.CS_MODE_PS | capstone.CS_MODE_BOOKE)
_md.detail = False


def insns(o_path, func):
    b, _, _ = elfutil.raw_symbol_bytes(o_path, func)
    out = []
    for i in range(0, len(b) - 3, 4):
        ins = list(_md.disasm(b[i:i + 4], i))
        s = f"{ins[0].mnemonic} {ins[0].op_str}" if ins else ".long"
        s = re.sub(r"\b(lis r\d+), -?0x?[0-9a-f]+", r"\1, REL", s)
        s = re.sub(r"\b(addi r\d+, r\d+), -?0x?[0-9a-f]+", r"\1, IMM", s)
        s = re.sub(r"\b(l[fwhb][sdzau]x? [rf]\d+), -?0x?[0-9a-f]+\((r2|r13)\)", r"\1, POOL(\2)", s)
        s = re.sub(r"\b(st[fwhb][sdw]u? [rf]\d+), -?0x?[0-9a-f]+\((r2|r13)\)", r"\1, POOL(\2)", s)
        s = re.sub(r"\b(b[a-z]*) 0x[0-9a-f]+", r"\1 TGT", s)
        out.append(s)
    return out


def blind(seq):
    return [re.sub(r"\br\d+\b", "r", re.sub(r"\bf\d+\b", "f", s)) for s in seq]


def distance(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return len(a) + len(b) - 2 * sum(bl.size for bl in sm.get_matching_blocks())


class Scorer:
    def __init__(self, src_path, func, workdir):
        self.src_path = os.path.abspath(src_path)
        self.func = func
        self.unit = unit_of(src_path)
        self.exe, self.cflags = ninja_flags(self.unit)
        self.workdir = workdir
        self.retail_o = os.path.join(ROOT, "build", "GKREB2", "obj", self.unit + ".o")
        if not os.path.exists(self.retail_o):
            raise SystemExit(f"{self.retail_o} missing: run `ninja build/GKREB2/report.json` once")
        self.retail = insns(self.retail_o, func)
        self.retail_blind = blind(self.retail)
        text = open(self.src_path, encoding="utf-8").read()
        s, bs, be, e = find_function(text, func)
        self.prefix, self.sig, self.suffix = text[:s], text[s:bs], text[be:]
        self.body = text[bs:be]

    def source_with(self, body):
        return self.prefix + self.sig + "\n" + body + self.suffix

    def compile_and_score(self, body, tag):
        src = self.source_with(body)
        cdir = os.path.join(self.workdir, "cc")
        os.makedirs(cdir, exist_ok=True)
        cpath = os.path.join(cdir, f"{tag}.c")
        opath = os.path.join(cdir, f"{tag}.o")
        open(cpath, "w", encoding="utf-8", newline="\n").write(src)
        # compile from the real source's directory so relative includes resolve as in the build
        r = subprocess.run(f'"{self.exe}" {self.cflags} -c "{cpath}" -o "{opath}"', shell=True,
                           capture_output=True, text=True, cwd=ROOT)
        if r.returncode or not os.path.exists(opath):
            msg = (r.stdout + r.stderr).strip().splitlines()
            return 10 ** 9, "compile error: " + " | ".join(msg[-3:])[:200]
        try:
            ours = insns(opath, self.func)
        except Exception as e:
            return 10 ** 9, f"symbol error {e}"
        full = distance(self.retail, ours)
        sched = distance(self.retail_blind, blind(ours)) + 20 * abs(len(ours) - len(self.retail))
        pos = sum(1 for a, b in zip(self.retail, ours) if a == b)
        return sched * 1000 + full, f"sched {sched} full {full} len {len(ours)} vs {len(self.retail)} pos-exact {pos}"


# ---------------------------------------------------------------------------
# search
# ---------------------------------------------------------------------------
def mutate(model, state, rng):
    s = {"pos": dict(state["pos"]), "style": dict(state["style"]), "order": list(state["order"]), "seq": list(state["seq"])}
    names = list(model.movable)
    for _ in range(rng.choice([1, 1, 1, 2, 2, 3])):
        r = rng.random()
        if names and r < 0.55:
            nm = rng.choice(names)
            lo, hi = model.legal_range(nm, s)
            if hi >= lo:
                s["pos"][nm] = rng.randint(lo, hi)
                if s["pos"][nm] > model.first_statement_slot():
                    s["style"][nm] = "assign"
        elif names and r < 0.75:
            nm = rng.choice(names)
            s["style"][nm] = "assign" if s["style"][nm] == "init" else "init"
            if s["style"][nm] == "init" and s["pos"][nm] > model.first_statement_slot():
                s["pos"][nm] = min(s["pos"][nm], model.first_statement_slot())
        elif len(s["order"]) > 1 and r < 0.9:
            a, b = rng.sample(range(len(s["order"])), 2)
            s["order"][a], s["order"][b] = s["order"][b], s["order"][a]
        elif len(s["seq"]) > 1:
            a, b = rng.sample(range(len(s["seq"])), 2)
            s["seq"][a], s["seq"][b] = s["seq"][b], s["seq"][a]
    return s


def load_model(workdir):
    meta = json.load(open(os.path.join(workdir, "model.json")))
    scorer = Scorer(meta["src"], meta["func"], workdir)
    items = [Item(t) for t in split_statements(scorer.body)]
    model = Model(items, meta["params"])
    return meta, scorer, model


def cmd_init(src, func):
    workdir = os.path.join(WORK_ROOT, func)
    os.makedirs(workdir, exist_ok=True)
    scorer = Scorer(src, func, workdir)
    params = re.findall(r"\b([A-Za-z_]\w*)\s*(?:,|\)\s*\{)", scorer.sig)
    meta = {"src": os.path.relpath(scorer.src_path, ROOT).replace("\\", "/"), "func": func, "params": params}
    json.dump(meta, open(os.path.join(workdir, "model.json"), "w"), indent=1)
    items = [Item(t) for t in split_statements(scorer.body)]
    model = Model(items, params)
    st = model.initial_state()
    body = model.render(st)
    sc, info = scorer.compile_and_score(body, "baseline")
    orig_sc, orig_info = scorer.compile_and_score(scorer.body, "original")
    print(f"{func}: {len(items)} statements, {len(model.movable)} movable scalar(s): {', '.join(model.movable) or '-'}")
    print(f"original source : {orig_sc} ({orig_info})")
    print(f"regenerated     : {sc} ({info})")
    if sc != orig_sc:
        print("WARNING: the regenerated function does not score like the original; the parser mis-modelled a statement."
              " Inspect <workdir>/baseline.c against the source before trusting a run.")
    open(os.path.join(workdir, "baseline.c"), "w", newline="\n").write(body)
    if not os.path.exists(os.path.join(workdir, "best.json")) or json.load(open(os.path.join(workdir, "best.json")))["score"] > sc:
        json.dump({"score": sc, "info": info, "state": st, "body": body}, open(os.path.join(workdir, "best.json"), "w"), indent=1)
    if not model.movable:
        print("Nothing movable: this function has no single-assignment scalar locals; shape search cannot help it.")
    print(f"next: python tools/shape_search.py run {os.path.relpath(workdir, ROOT)} --hours 1")


def cmd_run(workdir, hours, workers, seed):
    meta, scorer, model = load_model(workdir)
    best = json.load(open(os.path.join(workdir, "best.json")))
    cur, cur_sc = best["state"], best["score"]
    gbest, gbest_sc = dict(cur), cur_sc
    rng = random.Random(seed)
    log = open(os.path.join(workdir, "search.log"), "a")
    t0 = time.time(); deadline = t0 + hours * 3600
    temp, gen, stale = 6000.0, 0, 0
    tag = f"s{seed % 1000}_"
    log.write(f"[{time.strftime('%H:%M:%S')}] run seed {seed} workers {workers} hours {hours} start {cur_sc} ({best['info']})\n"); log.flush()

    def evaluate(st, t):
        if not model.valid(st):
            return 10 ** 9, "invalid", ""
        body = model.render(st)
        sc, info = scorer.compile_and_score(body, t)
        return sc, info, body

    with ThreadPoolExecutor(max_workers=workers) as ex:
        while time.time() < deadline:
            gen += 1
            batch = [mutate(model, cur, rng) for _ in range(workers * 2)]
            res = list(ex.map(lambda p: evaluate(p[1], f"{tag}{p[0]}"), enumerate(batch)))
            res = sorted(zip([r[0] for r in res], [r[1] for r in res], batch, [r[2] for r in res]), key=lambda r: r[0])
            sc, info, st, body = res[0]
            if sc < gbest_sc:
                gbest, gbest_sc = st, sc
                stale = 0
                try:
                    shared = json.load(open(os.path.join(workdir, "best.json")))["score"]
                except Exception:
                    shared = 10 ** 12
                if sc < shared:
                    json.dump({"score": sc, "info": info, "state": st, "body": body}, open(os.path.join(workdir, "best.json"), "w"), indent=1)
                log.write(f"[{time.strftime('%H:%M:%S')}] gen {gen} NEW BEST {sc} {info}\n"); log.flush()
            else:
                stale += 1
            if sc <= cur_sc or rng.random() < pow(2.718, -(sc - cur_sc) / temp):
                cur, cur_sc = st, sc
            temp = max(300.0, temp * 0.995)
            if stale > 150:
                cur, cur_sc = mutate(model, gbest, rng), gbest_sc
                temp, stale = 6000.0, 0
            if gen % 10 == 0:
                pct = 100.0 * (time.time() - t0) / (hours * 3600)
                log.write(f"[{time.strftime('%H:%M:%S')}] {pct:5.1f}% done, gen {gen} cur {cur_sc} best {gbest_sc}\n"); log.flush()
    log.write(f"[{time.strftime('%H:%M:%S')}] done; best {gbest_sc}\n"); log.close()
    print(f"done; best {gbest_sc}. next: python tools/shape_search.py show {os.path.relpath(workdir, ROOT)}")


def cmd_show(workdir):
    best = json.load(open(os.path.join(workdir, "best.json")))
    print(best["score"], best["info"]); print(best["body"])


def cmd_apply(workdir):
    meta, scorer, model = load_model(workdir)
    best = json.load(open(os.path.join(workdir, "best.json")))
    src = scorer.source_with(best["body"])
    open(scorer.src_path, "w", encoding="utf-8", newline="\n").write(src)
    print(f"wrote {meta['src']} ({best['score']} {best['info']}). Now verify:")
    print(f"  ninja build/GKREB2/src/{scorer.unit}.o")
    print(f"  python tools/elfutil.py rawdiff build/GKREB2/obj/{scorer.unit}.o build/GKREB2/src/{scorer.unit}.o <every function in the unit>")
    print(f"  ninja build/GKREB2/report.json && python tools/update_match_note.py {meta['func']}")


def cmd_progress(workdir):
    log = os.path.join(workdir, "search.log")
    if not os.path.exists(log):
        print("no search.log yet"); return
    lines = [l for l in open(log).read().splitlines() if "% done" in l or "NEW BEST" in l or "done;" in l]
    if lines:
        print(lines[-1])
        bests = [l for l in lines if "NEW BEST" in l]
        if bests: print("last improvement:", bests[-1])


def cmd_candidates(limit):
    """NonMatching functions whose compiled size equals retail's, best fuzzy first:
    the 'same instructions, different order/registers' class this tool targets."""
    rep = json.load(open(os.path.join(ROOT, "build", "GKREB2", "report.json"), encoding="utf-8"))
    rows = []
    for u in rep["units"]:
        name = u["name"].split("/", 1)[1] if u["name"].startswith("main/") else u["name"]
        if "/auto_" in name or not name.startswith(("game/", "perlin/", "doom/")):
            continue
        src_o = os.path.join(ROOT, "build", "GKREB2", "src", name + ".o")
        obj_o = os.path.join(ROOT, "build", "GKREB2", "obj", name + ".o")
        if not (os.path.exists(src_o) and os.path.exists(obj_o)):
            continue
        ours = {n: s for n, v, s, i, sh, sec in elfutil.list_symbols(src_o) if (i & 0xF) == 2}
        theirs = {n: s for n, v, s, i, sh, sec in elfutil.list_symbols(obj_o) if (i & 0xF) == 2}
        for f in u.get("functions", []):
            pct = float(f.get("fuzzy_match_percent", 0.0))
            fn = f["name"]
            if pct >= 100.0 or fn not in ours or fn not in theirs or fn.startswith("fn_"):
                continue
            if ours[fn] == theirs[fn]:
                rows.append((pct, fn, name, ours[fn]))
    rows.sort(reverse=True)
    print(f"{'fuzzy%':>7}  {'size':>5}  function  (unit)")
    for pct, fn, name, size in rows[:limit]:
        print(f"{pct:7.2f}  {size:5d}  {fn}  ({name})")
    print(f"{len(rows)} same-size NonMatching functions in all; run `init` on one, then `run`.")


def main():
    if len(sys.argv) < 2:
        print(__doc__); return
    cmd = sys.argv[1]
    if cmd == "candidates":
        cmd_candidates(int(sys.argv[2]) if len(sys.argv) > 2 else 40)
    elif cmd == "init":
        cmd_init(sys.argv[2], sys.argv[3])
    elif cmd == "run":
        a = sys.argv[3:]
        hours = float(a[a.index("--hours") + 1]) if "--hours" in a else 1.0
        workers = int(a[a.index("--workers") + 1]) if "--workers" in a else 10
        seed = int(a[a.index("--seed") + 1]) if "--seed" in a else int(time.time()) % 100000
        cmd_run(sys.argv[2], hours, workers, seed)
    elif cmd == "show":
        cmd_show(sys.argv[2])
    elif cmd == "apply":
        cmd_apply(sys.argv[2])
    elif cmd == "progress":
        cmd_progress(sys.argv[2])
    else:
        print(__doc__)


if __name__ == "__main__":
    main()
