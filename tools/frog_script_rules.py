#!/usr/bin/env python3
"""What the course scripts do to each frog's energy, worked out from the decompiled dumps (docs/event_scripts_c).

For every SetFrogEnergy(E) call it follows the if / else-if / switch structure around it, evaluating the conditions on
the frog's kind (`local_N == FROG_KIND_X`, where local_N came from ActiveFrogKind()) once for each of the 15 kinds, and
keeps every other condition as text. The result is, per call site: which kinds get which energy under which other
conditions.

    python tools/frog_script_rules.py            # prints a summary
"""
import glob
import os
import re
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))


def frog_kinds():
    s = open(os.path.join(ROOT, 'include/game/FrogKind.h'), encoding='latin-1').read()
    return {m.group(1): int(m.group(2)) for m in re.finditer(r'(FROG_KIND_[A-Z_]+) = (\d+)', s) if 'COUNT' not in m.group(1)}


KINDS = frog_kinds()
NAME_OF = {v: k[len('FROG_KIND_'):] for k, v in KINDS.items()}
ENERGY = {}


def energy_names():
    s = open(os.path.join(ROOT, 'include/game/GameState.h'), encoding='latin-1').read()
    return {m.group(1): int(m.group(2)) for m in re.finditer(r'(FROG_ENERGY_[A-Z_]+) = (\d+)', s)}


ENERGY = energy_names()

# ---------------------------------------------------------------- parsing into a tree


def split_functions(text):
    """(name, [lines]) for each top-level function of a dump."""
    out = []
    cur = None
    for ln in text.split('\n'):
        m = re.match(r'^([A-Za-z_]\w*)\(([^)]*)\) \{$', ln)
        if m:
            cur = (m.group(1), [])
            out.append(cur)
        elif cur is not None:
            if ln == '}':
                cur = None
            else:
                cur[1].append(ln)
    return out


class Node:
    def __init__(self, kind, text='', children=None):
        self.kind, self.text, self.children = kind, text, children or []


def parse_block(lines, i, indent):
    """Parse statements at `indent` (a count of 4-space units) until a line that closes the block."""
    out = []
    while i < len(lines):
        ln = lines[i]
        pad = (len(ln) - len(ln.lstrip(' '))) // 4
        s = ln.strip()
        if not s:
            i += 1
            continue
        if pad < indent:
            return out, i
        if s.startswith('} else if (') or s.startswith('} else {') or s == '}':
            return out, i
        m = re.match(r'^if \((.*)\) \{$', s)
        if m:
            branches = []
            cond = m.group(1)
            body, i = parse_block(lines, i + 1, indent + 1)
            branches.append((cond, body))
            while i < len(lines):
                t = lines[i].strip()
                m2 = re.match(r'^\} else if \((.*)\) \{$', t)
                if m2:
                    body, i = parse_block(lines, i + 1, indent + 1)
                    branches.append((m2.group(1), body))
                elif t == '} else {':
                    body, i = parse_block(lines, i + 1, indent + 1)
                    branches.append((None, body))
                elif t == '}':
                    i += 1
                    break
                else:
                    break
            out.append(Node('if', children=branches))
            continue
        m = re.match(r'^switch \((.*)\) \{$', s)
        if m:
            cases = []
            i += 1
            while i < len(lines):
                t = lines[i].strip()
                if t == '}':
                    i += 1
                    break
                cm = re.match(r'^(case (.*)|default):$', t)
                if cm:
                    body, i = parse_block(lines, i + 1, indent + 2)
                    cases.append((cm.group(2) if cm.group(2) is not None else 'default', body))
                else:
                    i += 1
            out.append(Node('switch', text=m.group(1), children=cases))
            continue
        out.append(Node('stmt', text=s))
        i += 1
    return out, i


# ---------------------------------------------------------------- evaluating conditions per frog kind


def tokenize(cond):
    return re.findall(r'\(|\)|\|\||&&|!=|==|!|[^\s()|&!=]+', cond)


class Cond:
    """A condition parsed to a small tree; evaluate with a frog kind bound."""

    def __init__(self, text, kindvars):
        self.text = text
        self.kindvars = kindvars

    def eval(self, k):
        toks = tokenize(self.text)
        self.i = 0
        self.toks = toks
        v = self.parse_or(k)
        return v

    def parse_or(self, k):
        v = self.parse_and(k)
        while self.i < len(self.toks) and self.toks[self.i] == '||':
            self.i += 1
            w = self.parse_and(k)
            v = tri_or(v, w)
        return v

    def parse_and(self, k):
        v = self.parse_not(k)
        while self.i < len(self.toks) and self.toks[self.i] == '&&':
            self.i += 1
            w = self.parse_not(k)
            v = tri_and(v, w)
        return v

    def parse_not(self, k):
        if self.i < len(self.toks) and self.toks[self.i] == '!':
            self.i += 1
            return tri_not(self.parse_not(k))
        return self.parse_atom(k)

    def parse_atom(self, k):
        t = self.toks[self.i]
        if t == '(':
            self.i += 1
            v = self.parse_or(k)
            if self.i < len(self.toks) and self.toks[self.i] == ')':
                self.i += 1
            return v
        # a comparison or an opaque term: gather until || && ) at depth 0
        start = self.i
        depth = 0
        while self.i < len(self.toks):
            u = self.toks[self.i]
            if u == '(':
                depth += 1
            elif u == ')':
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and u in ('||', '&&'):
                break
            self.i += 1
        term = ' '.join(self.toks[start:self.i])
        m = re.fullmatch(r'(\S+) (==|!=) (FROG_KIND_\w+)', term)
        if m and (m.group(1) in self.kindvars or m.group(1) == 'ActiveFrogKind()'):
            eq = (KINDS[m.group(3)] == k)
            return eq if m.group(2) == '==' else (not eq)
        return ('?', term)


def tri_not(v):
    if isinstance(v, bool):
        return not v
    return ('?', '!(%s)' % v[1])


def tri_and(a, b):
    if a is False or b is False:
        return False
    if a is True:
        return b
    if b is True:
        return a
    return ('?', '%s && %s' % (a[1], b[1]))


def tri_or(a, b):
    if a is True or b is True:
        return True
    if a is False:
        return b
    if b is False:
        return a
    return ('?', '%s || %s' % (a[1], b[1]))


# ---------------------------------------------------------------- walking


def walk(nodes, k, kindvars, residual, ctx, out, name):
    """Walk statements for frog kind k, recording SetFrogEnergy calls under their residual conditions."""
    for n in nodes:
        if n.kind == 'stmt':
            m = re.match(r'^(local_\d+) = ActiveFrogKind\(\);$', n.text)
            if m:
                kindvars.add(m.group(1))
            m = re.match(r'^SetFrogEnergy\((FROG_ENERGY_\w+|\d+)\);$', n.text)
            if m:
                e = m.group(1)
                if e.isdigit():
                    e = [x for x, v in ENERGY.items() if v == int(e)][0]
                out.append((name, tuple(ctx), k, e, tuple(residual)))
        elif n.kind == 'if':
            previous = []
            for cond, body in n.children:
                if cond is None:
                    v = True
                    for p in previous:
                        v = tri_and(v, tri_not(p))
                else:
                    c = Cond(cond, kindvars).eval(k)
                    v = c
                    for p in previous:
                        v = tri_and(tri_not(p), v)
                    previous.append(c)
                if v is False:
                    continue
                res = list(residual)
                if v is not True:
                    res.append(v[1])
                walk(body, k, kindvars, res, ctx, out, name)
        elif n.kind == 'switch':
            for label, body in n.children:
                walk(body, k, kindvars, residual, ctx + [('%s=%s' % (n.text, label))], out, name)


def analyse(path):
    text = open(path, encoding='utf-8', errors='replace').read().replace('\r\n', '\n')
    results = []
    for name, lines in split_functions(text):
        if 'SetFrogEnergy' not in '\n'.join(lines):
            continue
        tree, _ = parse_block(lines, 0, 1)
        kindvars = set(re.findall(r'(local_\d+) = ActiveFrogKind\(\);', chr(10).join(lines)))
        for k in range(15):
            walk(tree, k, set(kindvars), [], [], results, name)
    return results


def sites(path):
    """{(function, context): {(residual): {energy: [kinds]}}} for one dump."""
    res = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))
    for name, ctx, k, e, residual in analyse(path):
        res[(name, ctx)][residual][e].append(k)
    return res


def all_sites():
    out = {}
    for f in sorted(glob.glob(os.path.join(ROOT, 'docs/event_scripts_c/*.c'))):
        s = sites(f)
        if s:
            out[os.path.basename(f)[:-2]] = s
    return out


def signature(site):
    """A hashable form of one site: for each residual condition, which kinds get which energy."""
    items = []
    for residual, by_e in sorted(site.items()):
        items.append((residual, tuple(sorted((e, tuple(sorted(ks))) for e, ks in by_e.items()))))
    return tuple(items)


def main():
    data = all_sites()
    groups = defaultdict(list)
    for course, s in data.items():
        for key, site in s.items():
            groups[signature(site)].append((course, key))
    print('%d courses, %d sites, %d distinct rules' % (len(data), sum(len(v) for v in data.values()), len(groups)))
    for sig, where in sorted(groups.items(), key=lambda kv: -len(kv[1]))[:8]:
        print('---', len(where), 'sites, e.g.', where[0])
        for residual, items in sig:
            print('  if', ' && '.join(residual) or '(always)')
            for e, ks in items:
                print('     ', e, [NAME_OF[k] for k in ks])


if __name__ == '__main__':
    main()
