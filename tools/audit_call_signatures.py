"""Audit declared function signatures against retail's machine code.

A wrong parameter list in a shared header silently costs every caller: a
dummy argument retail never materializes (GetLanguage's old `s32 unused`)
adds an `li r3,0` at each call, and a missing parameter drops a register
setup retail has. This tool checks every declared prototype against two
kinds of ground truth from retail's objects (build/GKREB2/obj):

1. The callee's own body: which argument registers (r3-r10, f1-f8) it reads
   before writing them on some path from its entry. Arguments can pass
   through with ZERO instructions - a function that hands its untouched r3
   straight to another call still takes r3 - so this is an interprocedural
   liveness fixpoint: a register reaching a `bl G` or tail call untouched is
   live if it is live into G.

2. Retail's call sites. Each argument register at each `bl` is classified
   by looking back to the previous call, a branch target, or the entry:

     provided  written before the call and not read again before it (a
               register written then read may be just a scratch)
     maybe     not written, but a zero-instruction passthrough is possible:
               r3/r4/f1 right after a previous call (its return value), a
               register the caller itself declares as a parameter, or a
               value flowing in from a branch target
     absent    a volatile register left over from a previous call, or an
               entry register the caller doesn't take - nothing meaningful
               can be in it, so no real argument is being passed

   A register no caller writes can still be a real argument, so call sites
   alone never prove a parameter fake; they only corroborate the body.

Findings cover game-owned functions (--all adds SDK/MusyX/runtime), and only
those where the callee or one of its callers is at 90-99.99% fuzzy in
report.json, where a signature fix turns into matched bytes (--everywhere
lifts that):

  FAKE_PARAM   the prototype declares the register, the body never reads it
               (even through passthrough calls), no retail call site ever
               writes it, and at least one site proves it absent.
  FAKE_PARAM?  as above, but every site could be a zero-instruction
               passthrough - the more sites, the stronger the case.
  MISSING_PARAM the body reads the register at entry (not counting reads
               through indirect calls) but the prototype doesn't declare it.

Liveness errs toward "read" for FAKE: an indirect call counts as reading
every argument register and a non-void return reads its return register.
Jump tables are followed through their relocations; MWCC's _savegpr/_restgpr
prologue helpers are transparent; a call to a variadic function reads only
its fixed parameters. Variadic prototypes and functions with no direct
retail call site (dispatch-table-only callees) are skipped.

Usage:
    python tools/audit_call_signatures.py                  # findings report
    python tools/audit_call_signatures.py --all            # include SDK/MusyX/libs
    python tools/audit_call_signatures.py --callee NAME    # one function's evidence
    python tools/audit_call_signatures.py --json out.json
"""
import argparse
import glob
import json
import os
import re
import struct
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elfutil  # noqa: E402

import capstone  # noqa: E402

GPRS = ["r%d" % n for n in range(3, 11)]
FPRS = ["f%d" % n for n in range(1, 9)]
ARG_REGS = GPRS + FPRS
BIT = {reg: 1 << i for i, reg in enumerate(ARG_REGS)}
ALL_ARGS = (1 << len(ARG_REGS)) - 1
RETURN_BITS = BIT["r3"] | BIT["r4"] | BIT["f1"]

R_PPC_ADDR32 = 1
R_PPC_ADDR16_LO = 4
R_PPC_ADDR16_HA = 6
R_PPC_REL24 = 10
OP_REG = 1
OP_MEM = 0x80
ACCESS_READ = 1
ACCESS_WRITE = 2

OBJ_ROOT = "build/GKREB2/obj"
TRANSPARENT_CALL = re.compile(r"^_+(save|rest|restore)_?(gpr|fpr)(_\d+)?$")
GAME_UNIT = re.compile(r"^(game/|auto_)")

_md = capstone.Cs(
    capstone.CS_ARCH_PPC,
    capstone.CS_MODE_BIG_ENDIAN | capstone.CS_MODE_32 | capstone.CS_MODE_PS | capstone.CS_MODE_BOOKE,
)
_md.detail = True


def mask_regs(mask):
    return [reg for reg in ARG_REGS if mask & BIT[reg]]


# ---------------------------------------------------------------- decoding

def _branch_info(word):
    """(kind, (displacement, absolute) or None) from a raw instruction word.
    kind is 'call', 'jump' (unconditional), 'cond', 'return', 'indirect_call',
    'indirect_jump' or None."""
    op = word >> 26
    if op == 18:
        li = word & 0x03FFFFFC
        if li & 0x02000000:
            li -= 0x04000000
        return ("call" if word & 1 else "jump"), (li, bool(word & 2))
    if op == 16:
        bd = word & 0xFFFC
        if bd & 0x8000:
            bd -= 0x10000
        return ("call" if word & 1 else "cond"), (bd, bool(word & 2))
    if op == 19:
        xo = (word >> 1) & 0x3FF
        bo = (word >> 21) & 0x1F
        if xo in (16, 528):
            if word & 1:
                return "indirect_call", None
            if (bo & 0x14) != 0x14:
                return "cond", None
            return ("return" if xo == 16 else "indirect_jump"), None
    return None, None


def _reg_access(insn):
    """(written, read) argument-register bitmasks of a decoded instruction."""
    written = read = 0
    if insn is None:
        return 0, 0
    regs = [o.reg for o in insn.operands if o.type == OP_REG]
    if insn.mnemonic in ("xor", "subf", "sub") and len(regs) == 3 and regs[1] == regs[2]:
        return BIT.get(insn.reg_name(regs[0]), 0), 0  # zeroing idiom: no real read
    for o in insn.operands:
        if o.type == OP_REG:
            bit = BIT.get(insn.reg_name(o.reg), 0)
            if o.access & ACCESS_WRITE:
                written |= bit
            if o.access & ACCESS_READ:
                read |= bit
        elif o.type == OP_MEM and o.mem.base:
            bit = BIT.get(insn.reg_name(o.mem.base), 0)
            read |= bit
            if insn.mnemonic.endswith(("u", "ux")):
                written |= bit
    return written, read


class Insn:
    __slots__ = ("addr", "kind", "callee", "local_target", "table_targets", "written", "read")


class Function:
    def __init__(self, name, unit):
        self.name = name
        self.unit = unit
        self.insns = []
        self.succ = []

    def build_cfg(self):
        index = {ins.addr: i for i, ins in enumerate(self.insns)}
        self.succ = []
        for i, ins in enumerate(self.insns):
            nxt = [i + 1] if i + 1 < len(self.insns) else []
            if ins.kind == "cond":
                tgt = [index[ins.local_target]] if ins.local_target in index else []
                self.succ.append(nxt + tgt)
            elif ins.kind == "jump":
                self.succ.append([index[ins.local_target]] if ins.local_target in index else [])
            elif ins.kind == "indirect_jump":
                self.succ.append(sorted({index[t] for t in ins.table_targets if t in index}))
            elif ins.kind in ("return", "tail", "indirect_tail"):
                self.succ.append([])
            else:
                self.succ.append(nxt)


def load_jump_tables(paths):
    """{table symbol: [(function symbol, offset into it)]} from the ADDR32
    relocations inside every defined data symbol."""
    tables = {}
    for path in paths:
        data = open(path, "rb").read()
        sections, shstrtab_off = elfutil.read_elf_sections(data)
        by_section = defaultdict(list)
        for name, value, size, info, shndx, secname in elfutil.list_symbols(path):
            if size and 0 < shndx < len(sections) and not secname.startswith((".text", ".init")):
                by_section[shndx].append((value, size, name))
        for shndx, syms in by_section.items():
            relocs = elfutil.read_relocations(path, shndx)
            if not relocs:
                continue
            for value, size, name in syms:
                entries = [(relocs[o][0], relocs[o][2]) for o in range(value, value + size, 4)
                           if o in relocs and relocs[o][1] == R_PPC_ADDR32]
                if entries:
                    tables[name] = entries
    return tables


def load_object(path, unit, tables):
    data = open(path, "rb").read()
    sections, _ = elfutil.read_elf_sections(data)
    funcs = [(value, size, shndx, name)
             for name, value, size, info, shndx, secname in elfutil.list_symbols(path)
             if (info & 0xF) == 2 and size and secname.startswith((".text", ".init"))]
    by_section = defaultdict(list)
    for value, size, shndx, name in funcs:
        by_section[shndx].append((value, size, name))
    out = []
    for shndx, entries in by_section.items():
        relocs = elfutil.read_relocations(path, shndx)
        sec_off = sections[shndx][2]
        starts = {value: name for value, size, name in entries}
        for value, size, name in entries:
            code = data[sec_off + value: sec_off + value + size]
            out.append(_decode_function(name, unit, code, value, relocs, starts, tables))
    return out


def _decode_function(name, unit, code, base, relocs, starts, tables):
    fn = Function(name, unit)
    decoded = {i.address: i for i in _md.disasm(code, base)}
    end = base + len(code)
    last_table = None
    for off in range(0, len(code) - 3, 4):
        addr = base + off
        word = struct.unpack_from(">I", code, off)[0]
        kind, target = _branch_info(word)
        ins = Insn()
        ins.addr = addr
        ins.kind = kind
        ins.callee = None
        ins.local_target = None
        ins.table_targets = ()
        reloc = relocs.get(addr)
        if reloc is None:
            reloc = relocs.get(addr + 2)
        if reloc and reloc[1] in (R_PPC_ADDR16_HA, R_PPC_ADDR16_LO) and reloc[0] in tables:
            last_table = reloc[0]
        dest = None
        if target is not None:
            disp, absolute = target
            dest = disp if absolute else addr + disp
        if kind == "call":
            if reloc and reloc[1] == R_PPC_REL24:
                ins.callee = reloc[0]
            elif dest is not None:
                ins.callee = starts.get(dest)
        elif kind == "jump":
            if reloc and reloc[1] == R_PPC_REL24:
                ins.kind = "tail"
                ins.callee = reloc[0]
            elif dest is not None and not (base <= dest < end):
                ins.kind = "tail"
                ins.callee = starts.get(dest)
            else:
                ins.local_target = dest
        elif kind == "cond":
            ins.local_target = dest
        elif kind == "indirect_jump":
            targets = [base + addend for sym, addend in tables.get(last_table, ()) if sym == name]
            if targets:
                ins.table_targets = targets
            else:
                ins.kind = "indirect_tail"
        ins.written, ins.read = _reg_access(decoded.get(addr))
        fn.insns.append(ins)
    fn.build_cfg()
    return fn


# ---------------------------------------------------------------- liveness

def live_in(functions, return_use, variadic_fixed, conservative):
    """Interprocedural fixpoint: {name: bitmask of argument registers read
    before written on some path from entry}. conservative=True counts an
    indirect call as reading every argument register and a non-void return
    as reading its return register (upper bound); False counts neither."""
    result = {fn.name: 0 for fn in functions}
    indirect_use = ALL_ARGS if conservative else 0
    changed = True
    while changed:
        changed = False
        for fn in functions:
            summaries = result
            live = _function_live_in(fn, summaries, variadic_fixed,
                                     return_use.get(fn.name, 0) if conservative else 0, indirect_use)
            merged = result[fn.name] | live
            if merged != result[fn.name]:
                result[fn.name] = merged
                changed = True
    return result


def _call_use(callee, summaries, variadic_fixed, indirect_use):
    if not callee:
        return indirect_use
    if callee in variadic_fixed:
        return variadic_fixed[callee]
    return summaries.get(callee, 0)


def _function_live_in(fn, summaries, variadic_fixed, ret_use, indirect_use):
    n = len(fn.insns)
    live = [0] * n
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            ins = fn.insns[i]
            out = 0
            for s in fn.succ[i]:
                out |= live[s]
            if ins.kind == "call" and ins.callee and TRANSPARENT_CALL.match(ins.callee):
                val = out
            elif ins.kind in ("call", "tail"):
                # A call clobbers every argument register, so nothing live
                # after it flows back past it; it reads what the callee reads.
                val = _call_use(ins.callee, summaries, variadic_fixed, indirect_use)
            elif ins.kind in ("indirect_call", "indirect_tail"):
                val = indirect_use
            elif ins.kind == "return":
                val = ret_use
            else:
                val = ins.read | (out & ~ins.written)
            if val != live[i]:
                live[i] = val
                changed = True
    return live[0] if n else 0


# ------------------------------------------------------------ call sites

def call_sites(fn, caller_params):
    """[(callee, provided, maybe, absent)] bitmasks for fn's direct calls."""
    labels = set()
    index = {ins.addr: i for i, ins in enumerate(fn.insns)}
    for i, ins in enumerate(fn.insns):
        if ins.local_target in index:
            labels.add(index[ins.local_target])
        for t in ins.table_targets:
            if t in index:
                labels.add(index[t])
    out = []
    for i, ins in enumerate(fn.insns):
        if ins.kind not in ("call", "tail") or not ins.callee or TRANSPARENT_CALL.match(ins.callee):
            continue
        written = 0
        read_after = 0
        set_only = 0
        boundary = "entry"
        j = i
        while j > 0:
            prev = fn.insns[j - 1]
            if j in labels or prev.kind in ("jump", "return", "tail", "indirect_jump", "indirect_tail"):
                boundary = "label"
                break
            if prev.kind in ("call", "indirect_call") and not (
                    prev.callee and TRANSPARENT_CALL.match(prev.callee)):
                boundary = "call"
                break
            # A register written and then read again before the call may be
            # just a scratch (e.g. `mr r5, r4` as a load base), so only a
            # write nothing reads afterwards counts as passing an argument.
            fresh = prev.written & ~written
            set_only |= fresh & ~read_after
            written |= prev.written
            read_after |= prev.read
            j -= 1
        rest = ALL_ARGS & ~written
        if boundary == "call":
            maybe = rest & RETURN_BITS
        elif boundary == "label":
            maybe = rest
        elif caller_params is None:
            maybe = rest
        else:
            maybe = rest & caller_params
        out.append((ins.callee, set_only, maybe, rest & ~maybe))
    return out


# ------------------------------------------------------------ prototypes

PROTO_RE = re.compile(r"^[ \t]*(?:extern[ \t]+)?([A-Za-z_][\w \t\*]*?)[ \t\*]*\b([A-Za-z_]\w*)[ \t]*\(([^;{}]*)\)[ \t]*;",
                      re.MULTILINE)
DEF_RE = re.compile(r"^([A-Za-z_][\w \t\*]*?)[ \t\*]*\b([A-Za-z_]\w*)[ \t]*\(([^;{}]*)\)[ \t]*\{", re.MULTILINE)
FLOAT_TYPES = {"f32", "f64", "float", "double"}
WIDE_TYPES = {"s64", "u64", "OSTime", "OSTick64"}
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "typedef", "else", "do"}


def _split_params(text):
    depth = 0
    cur = ""
    parts = []
    for ch in text:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    return [re.sub(r"\s+", " ", p.strip()) for p in parts if p.strip()]


def declared_regs(ret, params_text):
    """(argument-register bitmask, return-use bitmask, variadic) for a
    prototype. A variadic prototype's mask covers its fixed parameters."""
    params = _split_params(params_text)
    if params == ["void"]:
        params = []
    gpr = 3
    fpr = 1
    mask = 0
    variadic = False
    for p in params:
        if p.endswith("..."):
            variadic = True
            break
        pointer = "*" in p or "[" in p or "(" in p
        words = set(re.findall(r"\w+", p))
        if not pointer and words & FLOAT_TYPES:
            if fpr <= 8:
                mask |= BIT["f%d" % fpr]
            fpr += 1
        elif not pointer and (words & WIDE_TYPES or "long long" in p):
            if gpr % 2 == 0:
                gpr += 1
            for r in (gpr, gpr + 1):
                if r <= 10:
                    mask |= BIT["r%d" % r]
            gpr += 2
        else:
            if gpr <= 10:
                mask |= BIT["r%d" % gpr]
            gpr += 1
    ret = re.sub(r"\b(extern|static|inline|const|volatile|asm)\b", "", ret).strip()
    ret_words = set(re.findall(r"\w+", ret))
    if ret == "void":
        ret_use = 0
    elif "*" in ret:
        ret_use = BIT["r3"]
    elif ret_words & FLOAT_TYPES:
        ret_use = BIT["f1"]
    elif ret_words & WIDE_TYPES:
        ret_use = BIT["r3"] | BIT["r4"]
    else:
        ret_use = BIT["r3"]
    return mask, ret_use, variadic


def load_prototypes():
    """{name: (where, text, regs_mask, ret_use, variadic)} from include/
    headers, with src/ definitions filling in names no header declares."""
    protos = {}
    for pattern, regex in (("include/**/*.h", PROTO_RE), ("src/**/*.c", DEF_RE)):
        for path in glob.glob(pattern, recursive=True):
            try:
                text = open(path, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.DOTALL)
            text = re.sub(r"//[^\n]*", "", text)
            for m in regex.finditer(text):
                ret, name, params = m.group(1), m.group(2), m.group(3)
                if name in KEYWORDS or name in protos or "typedef" in ret:
                    continue
                mask, ret_use, variadic = declared_regs(ret, params)
                line = text[:m.start()].count("\n") + 1
                protos[name] = ("%s:%d" % (path.replace("\\", "/"), line),
                                re.sub(r"\s+", " ", m.group(0).strip()), mask, ret_use, variadic)
    return protos


# ------------------------------------------------------------------ main

def analyze():
    paths = sorted(glob.glob(os.path.join(OBJ_ROOT, "**", "*.o"), recursive=True))
    tables = load_jump_tables(paths)
    functions = []
    for path in paths:
        unit = os.path.relpath(path, OBJ_ROOT)[:-2].replace("\\", "/")
        functions.extend(load_object(path, unit, tables))
    protos = load_prototypes()
    return_use = {name: p[3] for name, p in protos.items()}
    variadic_fixed = {name: p[2] for name, p in protos.items() if p[4]}
    upper = live_in(functions, return_use, variadic_fixed, conservative=True)
    lower = live_in(functions, return_use, variadic_fixed, conservative=False)
    sites = defaultdict(list)
    for fn in functions:
        proto = protos.get(fn.name)
        caller_params = proto[2] if proto else None
        for callee, provided, maybe, absent in call_sites(fn, caller_params):
            sites[callee].append(("%s:%s" % (fn.unit, fn.name), provided, maybe, absent))
    units = {fn.name: fn.unit for fn in functions}
    return protos, upper, lower, sites, units


def near_matching_functions(low=90.0):
    """Names of functions report.json puts at low..99.99% fuzzy."""
    try:
        report = json.load(open("build/GKREB2/report.json"))
    except OSError:
        return None
    names = set()
    for unit in report.get("units", []):
        for f in unit.get("functions", []):
            pct = f.get("fuzzy_match_percent") or 0
            if low <= pct < 100:
                names.add(f["name"])
    return names


def findings(protos, upper, lower, sites, units, include_libraries, near):
    out = []
    for name, (where, text, declared, _, variadic) in protos.items():
        if variadic or name not in upper:
            continue
        if not include_libraries and not GAME_UNIT.match(units.get(name, "")):
            continue
        callers = sites.get(name, [])
        if not callers:
            continue
        if near is not None and name not in near and not any(
                w.split(":", 1)[1] in near for w, p, m, a in callers):
            continue
        provided = absent = 0
        for _, p, m, a in callers:
            provided |= p
            absent |= a
        fake = declared & ~upper[name] & ~provided
        if fake & absent:
            out.append(("FAKE_PARAM", name, mask_regs(fake), where, len(callers)))
        elif fake:
            out.append(("FAKE_PARAM?", name, mask_regs(fake), where, len(callers)))
        missing = lower[name] & ~declared
        if missing:
            out.append(("MISSING_PARAM", name, mask_regs(missing), where, len(callers)))
    order = {"FAKE_PARAM": 0, "MISSING_PARAM": 1, "FAKE_PARAM?": 2}
    out.sort(key=lambda f: (order[f[0]], -f[4], f[1]))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--callee", help="show the evidence for one function")
    ap.add_argument("--all", action="store_true", help="include SDK/MusyX/runtime functions")
    ap.add_argument("--everywhere", action="store_true",
                    help="don't limit findings to callees/callers at 90-99.99%% fuzzy")
    ap.add_argument("--json", help="write findings to this JSON file")
    args = ap.parse_args()

    protos, upper, lower, sites, units = analyze()

    if args.callee:
        name = args.callee
        proto = protos.get(name)
        print("prototype:", "%s  (%s)" % (proto[1], proto[0]) if proto else None)
        if proto:
            print("declared regs:     ", " ".join(mask_regs(proto[2])) or "-")
        print("body live-in upper:", " ".join(mask_regs(upper.get(name, 0))) or "-")
        print("body live-in lower:", " ".join(mask_regs(lower.get(name, 0))) or "-")
        print("retail call sites: provided / maybe passthrough / absent")
        for where, p, m, a in sites.get(name, []):
            print("  %-64s %s / %s / %s" % (where, " ".join(mask_regs(p)) or "-",
                                            " ".join(mask_regs(m)) or "-", " ".join(mask_regs(a)) or "-"))
        return

    near = None if args.everywhere else near_matching_functions()
    found = findings(protos, upper, lower, sites, units, args.all, near)
    if args.json:
        with open(args.json, "w") as f:
            json.dump([{"kind": k, "name": n, "regs": r, "where": w, "call_sites": c}
                       for k, n, r, w, c in found], f, indent=1)
    for kind, name, regs, where, count in found:
        print("%-13s %-44s %-14s %3d sites  %s" % (kind, name, ",".join(regs), count, where))
    print("%d findings" % len(found))


if __name__ == "__main__":
    main()
