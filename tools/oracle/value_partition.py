#!/usr/bin/env python3
"""Which values share a virtual register in retail? A search over the allocator's own graph.

    MWCC_ORACLE_ROOT=... python tools/oracle/value_partition.py FUNC [--class GPR|FPR] [--depth 2] [--source FILE]

When a function's code is retail's except for registers (tools/asm_equiv.py:
EQUIVALENT), every value has retail's live range, so the value-level
interference is retail's too. What can still differ is how values are
grouped into virtual registers (a variable reused for two values, or one
value split into two webs) and how those registers are numbered. trace.search
only renumbers and edits edges; this models the grouping.

It reads the last colouring round of FUNC from the oracle (every node, its
neighbours, the mask) and retail's register for each node (trace.target,
whose per-instruction votes also show a node retail splits), replays
Coloring_SimplifyGraph and Coloring_SelectColors exactly (checked against the
compiler's own colours first), and then searches merges: two nodes that do
not interfere and that retail gives the same register become one node, with
both neighbour sets, numbered as either one. It reports the merge sets that
make the replay give retail's registers, best first. Each merge names two
values to put in one variable (or one copy the compiler should coalesce);
mapping that back to source is the person's job, helped by the node labels
(their line and kind, from numbering.py's report).
"""
import argparse
import itertools
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lever_sweep as ls  # noqa: E402
from _env import Engine, Trace, Unit, ROOT  # noqa: E402

NONVOLATILE = {'GPR': list(range(31, 13, -1)), 'FPR': list(range(31, 13, -1))}


class Graph:
    def __init__(self, cls_info, cls):
        self.cls = cls
        self.k = cls_info['k']
        self.mask = cls_info['mask']
        self.nodes = {}     # number -> set of neighbour numbers (physical ones < 32 included)
        self.cost = {}
        self.phys = {}
        self.coalesced = set()
        # The replay picks Coloring_SimplifyGraph's spill candidates by cost / degree, so it needs every
        # register's cost. An oracle built without the patch reports it only for the registers the compiler
        # pushed as candidates; every other cost reads 0 and the replay's order, and with it every colour,
        # is wrong (a flood of "the replay does not reproduce the compiler").
        vregs = [v for v in cls_info['vregs'] if v.get('state') != 'coalesced' and v['vreg'] >= 32]
        if vregs and not any('spill_cost' in v for v in vregs):
            sys.exit('the oracle does not report spill costs, so the colouring replay cannot match the compiler.\n'
                     'Apply tools/oracle/patches/mwcc-spill-cost.patch to the mwcc-tools checkout and rebuild it:\n'
                     '  git -C "$MWCC_ORACLE_ROOT" apply "<kero>/tools/oracle/patches/mwcc-spill-cost.patch"\n'
                     '  (cd "$MWCC_ORACLE_ROOT" && cargo build --release)\n'
                     '(a patched source with a binary built before the patch gives the same error)')
        for v in cls_info['vregs']:
            n = v['vreg']
            if v.get('state') == 'coalesced':
                self.coalesced.add(n)
                continue
            if n < 32 or not v.get('neighbors') and v.get('degree') is None:
                continue
            self.nodes[n] = {x['vreg'] for x in v.get('neighbors', [])}
            # the cost Coloring_SimplifyGraph divides by the degree to pick a spill candidate; every node's
            # (needs tools/oracle/patches/mwcc-spill-cost.patch), else only the candidates' that were pushed
            self.cost[n] = v.get('spill_cost', (v.get('pushed') or {}).get('cost', 0) or 0)
            # the colour Coloring_SelectColors chose (what the replay models); the final code's register can
            # differ for a node rewritten after colouring (GetConveyorBeltVelocity FPR %342/%343, degree 0)
            p = (v.get('select') or {}).get('color', v.get('phys'))
            self.phys[n] = p if isinstance(p, int) else None
        # after a spilling round the graph also holds the spill code's new registers, numbered above every
        # original one (gColoringRegisterCount); Coloring_SimplifyGraph never picks those as spill candidates
        self.limit = None
        rounds = cls_info.get('rounds') or []
        if len(rounds) > 1 and rounds[-1].get('nodes', 0) > rounds[0].get('nodes', 0):
            extra = rounds[-1]['nodes'] - rounds[0]['nodes']
            numbers = sorted(set(self.nodes) | self.coalesced)
            if extra < len(numbers):
                self.limit = numbers[-extra]
        # make the edge sets symmetric among virtual nodes
        for a, ns in list(self.nodes.items()):
            for b in ns:
                if b >= 32 and b in self.nodes:
                    self.nodes[b].add(a)

    def spill_key(self, n, degree):
        """Coloring_SimplifyGraph's spill-candidate measure: spill cost / current degree (lowest is taken)."""
        if (self.limit is not None and n >= self.limit) or degree == 0:
            return float('inf')
        return self.cost.get(n, 0) / degree

    def copy(self):
        g = Graph.__new__(Graph)
        g.cls, g.k, g.mask, g.cost, g.phys, g.coalesced = self.cls, self.k, self.mask, self.cost, self.phys, self.coalesced
        g.limit = self.limit
        g.nodes = {n: set(s) for n, s in self.nodes.items()}
        return g

    def merge(self, keep, drop):
        """drop's value joins keep's node (keep's number)."""
        for b in self.nodes.pop(drop):
            if b >= 32 and b in self.nodes:
                self.nodes[b].discard(drop)
                if b != keep:
                    self.nodes[b].add(keep)
            if b != keep:
                self.nodes[keep].add(b)
        self.nodes[keep].discard(drop)

    def colour(self):
        """Coloring_SimplifyGraph + Coloring_SelectColors: number -> register."""
        order = sorted(self.nodes)
        degree = {n: len(self.nodes[n]) for n in order}
        removed, stack = set(), []

        def scan():
            changed = False
            for n in order:
                if n in removed:
                    continue
                if degree[n] < self.k:
                    removed.add(n)
                    stack.append(n)
                    for b in self.nodes[n]:
                        if b in degree:
                            degree[b] -= 1
                    changed = True
            return changed

        while scan():
            pass
        while len(removed) < len(order):
            rest = [n for n in order if n not in removed]
            best = min(rest, key=lambda n: (self.spill_key(n, degree[n]), -rest.index(n)))
            removed.add(best)
            stack.append(best)
            for b in self.nodes[best]:
                if b in degree:
                    degree[b] -= 1
            while scan():
                pass
        colours = self.mask
        claim = [r for r in NONVOLATILE[self.cls] if not (self.mask >> r) & 1]
        out = {}
        for n in reversed(stack):
            avail = colours
            for b in self.nodes[n]:
                c = b if b < 32 else out.get(b)
                if c is not None:
                    avail &= ~(1 << c)
            if avail:
                out[n] = (avail & -avail).bit_length() - 1
            else:
                while claim and (colours >> claim[0]) & 1:
                    claim.pop(0)
                if not claim:
                    out[n] = None
                    continue
                c = claim.pop(0)
                colours |= 1 << c
                out[n] = c
        return out


def load(func, cls, source=None):
    unit_name = ls.unit_of(func)
    with Engine(project=ROOT) as engine:
        unit = Unit(engine, unit_name)
        src = unit.info['source']
        text = open(source or os.path.join(ROOT, src), encoding='utf-8').read()
        r = engine.call_one('oracle.trace', handle=unit.handle, files={src: text}, function=func,
                            views={'schedule': True})
        # the trace can return other functions too (a name it is a prefix of: DrawDentedShapePrimitive
        # brings DrawDentedShapePrimitiveFlagged first), so take FUNC's own document
        docs = r['document']['functions']
        doc = next((f for f in docs if f.get('function') == func), docs[0])
        classes = doc['classes']
        if cls not in classes:
            print(f'== {func} {cls}: no {cls} registers')
            sys.exit(0)
        info = classes[cls]
        tr = Trace(engine, unit, files={src: text}, function=func)
        t = tr.target(func, class_=cls)['result']
    targets = {int(k): v for k, v in t['targets'].items()}
    split = {int(k): sorted(int(c) for c in v) for k, v in t.get('votes', {}).items() if len(v) > 1}
    return Graph(info, cls), targets, split, info


ROW = re.compile(r'^\s+%(\d+)\s+\S+\s+(\S+)?\s+(local|codegen|inline|cse|temporary)\s+\S+\s+(line \d+|block \d+)\s+(.*)$')


USES = {}  # number -> use count, filled by labels()
OPS = {}  # number -> its defining instruction's opcode, filled by labels()


def labels(func, cls, source=None):
    """number -> (kind, name, where, instruction) from numbering.py; a parameter's copy reads as 'param'."""
    args = [sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'numbering.py'), func,
            '--class', cls] + (['--source', source] if source else [])
    out = subprocess.run(args, capture_output=True, text=True).stdout
    lab = {}
    for line in out.splitlines():
        m = re.match(r'^\s+%(\d+)\s+(\S+)\s+(.*)$', line)
        if not m:
            continue
        n, rest = int(m.group(1)), m.group(3)
        kind = next((k for k in ('local', 'codegen', 'inline', 'cse', 'temporary') if f' {k} ' in f' {rest} '), '?')
        name = rest.split(kind)[0].strip() if kind != '?' else ''
        where = re.search(r'(line \d+|block \d+)', rest)
        instr = rest.split(where.group(1), 1)[1].strip() if where else rest
        OPS[n] = instr.split()[0] if instr.split() else ''
        instr = re.sub(r'^\S+\s+', '', instr, count=1)  # drop the opcode: the operands alone
        du = re.search(r'(\d+)d/(\d+)u', rest)
        USES[n] = int(du.group(2)) if du else None
        if kind == 'codegen' and where and where.group(1) == 'block 1' and re.search(r'%[rf]\d+, [rf]\d+,? ?-?$', instr):
            kind = 'param'
        lab[n] = (kind, name, where.group(1) if where else '', instr.strip())
    return lab


INT_OPS = {'lhz', 'lha', 'lbz', 'lhzx', 'lhax', 'lbzx', 'lhzu', 'lbzu', 'extsh', 'extsb', 'rlwinm', 'rlwimi',
           'srawi', 'sraw', 'slw', 'srw', 'mulli', 'mullw', 'mulhw', 'mulhwu', 'divw', 'divwu', 'cntlzw', 'neg',
           'subfic', 'li', 'xori', 'ori', 'oris', 'andi.', 'xor', 'and', 'or', 'nor', 'andc', 'addze', 'subfe',
           'adde', 'srwi', 'slwi', 'clrlwi'}
INT_TYPES = {'s8', 'u8', 's16', 'u16', 's32', 'u32', 'int', 'char', 'short', 'long', 'unsigned', 'BOOL', 'bool',
             'size_t', 'uint', 'u64', 's64'}
FLOAT_TYPES = {'f32', 'f64', 'float', 'double'}
KW = {'return', 'goto', 'break', 'continue', 'case', 'default', 'else', 'do', 'if', 'for', 'while', 'switch',
      'sizeof', 'typedef'}
DECL_LINE = re.compile(r'^\s+((?:const |volatile |unsigned |signed |struct |union |enum |register |static )*'
                       r'[A-Za-z_]\w*)\s+(\**\s*[A-Za-z_]\w*.*);\s*$')
CLASSES = {}  # number -> ('int',) / ('float',) / ('ptr', base) / None, filled by value_classes()


def local_types(text):
    """name -> {(base type, pointer depth)} for every declaration and parameter in text."""
    out = {}
    for line in text.split('\n'):
        m = DECL_LINE.match(line)
        if not m or m.group(1).split()[-1] in KW:
            continue
        base, rest = m.group(1).split()[-1], m.group(2)
        items = rest.split(',') if '(' not in rest else [rest]
        for item in items:
            mm = re.match(r'\s*(\**)\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*(?:=.*)?$', item)
            if mm:
                out.setdefault(mm.group(2), set()).add((base, len(mm.group(1))))
    for sig in re.finditer(r'^[A-Za-z_][^\n;]*\(([^;{()]*)\)\s*\{', text, re.M):
        for prm in sig.group(1).split(','):
            mm = re.match(r'\s*(?:const |struct |register |volatile )*([A-Za-z_]\w*)\s*(\**)\s*([A-Za-z_]\w*)\s*$', prm)
            if mm:
                out.setdefault(mm.group(3), set()).add((mm.group(1), len(mm.group(2))))
    return out


def function_text(text, func):
    """FUNC's definition (signature and body) in text, or None: locals of the same name in other functions of the unit
    can have other types."""
    m = re.search(r'^[A-Za-z_][^\n;]*\b' + re.escape(func) + r'\s*\([^;{]*\)\s*\{', text, re.M)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    while i < len(text):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if not depth:
                return text[m.start():i + 1]
        i += 1
    return None


def value_classes(lab, text, cls, func=None):
    """Fill CLASSES: what kind of C value each node is, as far as the source and its instruction tell. With FUNC, the
    locals' types come from that function's definition alone."""
    if text and func:
        text = function_text(text, func) or text
    types = local_types(text) if text else {}
    for n, (kind, name, where, instr) in lab.items():
        c = None
        if cls == 'FPR':
            c = ('float',)
        elif kind in ('local', 'param') and len(types.get(name, ())) == 1:
            base, depth = next(iter(types[name]))
            if depth:
                c = ('ptr', base)
            elif base in INT_TYPES:
                c = ('int',)
            elif base in FLOAT_TYPES:
                c = ('float',)
        elif kind == 'codegen':
            op = OPS.get(n, '')
            if op in ('lis', 'addi') and 'sym' in instr:
                c = ('ptr', '?')
            elif op in INT_OPS:
                c = ('int',)
        CLASSES[n] = c


def compatible(a, b):
    """Whether one C variable could hold values a and b (unknown classes pass)."""
    ca, cb = CLASSES.get(a), CLASSES.get(b)
    if ca is None or cb is None:
        return True
    if ca[0] != cb[0]:
        return False
    if ca[0] == 'ptr':
        loose = {'void', 'u8', 'char', 's8', '?'}
        return ca[1] == cb[1] or ca[1] in loose or cb[1] in loose
    return True


def nameable(n, lab):
    """Whether a codegen value can be given a named local the compiler keeps: not a constant or an
    address (folded back by constant and copy propagation), not a one-use value (the IRO forwards a
    one-time assignment)."""
    instr = lab.get(n, ('', '', '', ''))[3] or ''
    op = OPS.get(n, '')
    if 'sym' in instr or op in ('li', 'lis'):
        return False
    return USES.get(n) != 1


def realizable(a, b, lab):
    """Two values one variable could hold: one a named local or parameter, the other something the source can
    assign to it (a code generation value, another local or parameter, a split web)."""
    ka, kb = lab.get(a, ('?',))[0], lab.get(b, ('?',))[0]
    named = {'local', 'param'}
    assignable = {'local', 'param', 'codegen', 'temporary'}
    return (ka in named and kb in assignable) or (kb in named and ka in assignable)


def wrong(colours, targets, merged):
    """Nodes (and merged-in nodes) whose replayed register is not retail's."""
    bad = []
    for n, c in colours.items():
        for m in [n] + merged.get(n, []):
            if m in targets and targets[m] != c:
                bad.append(m)
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('--class', dest='cls', default='GPR')
    ap.add_argument('--depth', type=int, default=2, help='merges stacked (beam search)')
    ap.add_argument('--beam', type=int, default=10)
    ap.add_argument('--source')
    ap.add_argument('--all', action='store_true', help='also merges no variable can make (two helpers\' objects, a CSE) or that touch no wrong node')
    a = ap.parse_args()
    g, targets, split, info = load(a.func, a.cls, a.source)
    ours = g.colour()
    mism = [n for n in g.nodes if g.phys.get(n) is not None and ours.get(n) != g.phys[n]]
    print(f'== {a.func} {a.cls}: {len(g.nodes)} nodes, K={g.k}; replay vs compiler: '
          f'{"exact" if not mism else f"{len(mism)} differ {mism[:8]}"}')
    if mism:
        sys.exit('the replay does not reproduce the compiler; fix the model first')
    base_wrong = wrong(ours, targets, {})
    print(f'   wrong against retail: {sorted(base_wrong)}')
    if split:
        print(f'   retail splits: ' + ', '.join(f'%{n} -> {v}' for n, v in split.items()))
    # candidate merges: non-adjacent, same retail register, both virtual
    lab = labels(a.func, a.cls, a.source)
    cands = [(x, y) for x, y in itertools.combinations(sorted(g.nodes), 2)
             if x in targets and y in targets and targets[x] == targets[y] and y not in g.nodes[x]
             and (a.all or realizable(x, y, lab))
             and (a.all or x in base_wrong or y in base_wrong)]
    print(f'   {len(cands)} candidate merges')
    beam = [(len(base_wrong), [], g, {})]
    seen = set()
    results = []
    for depth in range(a.depth):
        nxt = []
        for score, path, gg, merged in beam:
            for x, y in cands:
                if x not in gg.nodes or y not in gg.nodes or y in gg.nodes[x]:
                    continue
                for keep, drop in ((x, y), (y, x)):
                    if not a.all and lab.get(drop, ('?',))[0] in ('local', 'param') \
                            and lab.get(keep, ('?',))[0] not in ('local', 'param'):
                        continue  # a variable keeps its own (named) number
                    key = frozenset(path + [(keep, drop)])
                    if key in seen:
                        continue
                    seen.add(key)
                    g2 = gg.copy()
                    g2.merge(keep, drop)
                    m2 = {k: list(v) for k, v in merged.items()}
                    m2.setdefault(keep, []).extend([drop] + m2.pop(drop, []))
                    w = wrong(g2.colour(), targets, m2)
                    nxt.append((len(w), path + [(keep, drop)], g2, m2))
                    if len(w) < len(base_wrong):
                        results.append((len(w), path + [(keep, drop)], w))
        nxt.sort(key=lambda r: r[0])
        beam = nxt[:a.beam]
        if any(r[0] == 0 for r in results):
            break
    results.sort(key=lambda r: (r[0], len(r[1])))
    shown = 0
    def show(n):
        k, name, where, ins = lab.get(n, ('?', '', '', ''))
        return f'%{n} [{k} {name} {where}: {ins[:40]}]'.replace('  ', ' ')
    for w, path, bad in results:
        print(f'   {w} wrong: ' + ' + '.join(f'{show(d)} into {show(k)}' for k, d in path)
              + (f'  (left {sorted(bad)})' if bad else ''))
        shown += 1
        if shown >= 15:
            break
    if not results:
        print('   no merge set lowers the wrong count')


if __name__ == '__main__':
    main()
