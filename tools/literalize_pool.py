"""Usage: python tools/literalize_pool.py <unit> [--dry-run]
   e.g. python tools/literalize_pool.py game/fn_80012E04

Turns a unit's `extern f32/f64` .sdata2 pool constants (lbl_ or named) into
plain literals and gives the unit that .sdata2 range in splits.txt, so
MWCC emits the pool itself the way retail's TU did. A unit that already
writes literals just gets its pool range claimed. Only acts when the
constants form one contiguous, 8-aligned, unowned range that no other src
file references. Values are read from orig/GKREB2/sys/main.dol.

Confirm with `ninja build/GKREB2/ok` (delete build/GKREB2/config.json
first) and revert the unit if the checksum fails.
"""
import os, re, struct, sys


def load_symbols():
    out = {}
    seen = set()
    for line in open('config/GKREB2/symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // .*?size:0x([0-9A-Fa-f]+)', line)
        if m:
            if m.group(1) in seen:
                # local names (@27) repeat across units: a name can't say
                # which one a relocation means, so it resolves to nothing
                out.pop(m.group(1), None)
                continue
            seen.add(m.group(1))
            out[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(4), 16))
    return out


def load_splits():
    out, unit = [], None
    for line in open('config/GKREB2/splits.txt', encoding='utf-8'):
        m = re.match(r'^(\S.*):\s*$', line)
        if m:
            unit = m.group(1)
            continue
        m = re.match(r'\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', line)
        if m and unit and unit != 'Sections':
            out.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16), unit))
    return out


def owner(splits, sec, addr):
    for s, a, b, u in splits:
        if s == sec and a <= addr < b:
            return u
    return None


def dol_reader():
    d = open('orig/GKREB2/sys/main.dol', 'rb').read()
    offs = struct.unpack('>18I', d[0:72])
    addrs = struct.unpack('>18I', d[0x48:0x90])
    sizes = struct.unpack('>18I', d[0x90:0xD8])

    def read(a, n):
        for o, s, z in zip(offs, addrs, sizes):
            if s <= a < s + z:
                return d[o + a - s:o + a - s + n]
        raise ValueError(hex(a))
    return read


def float_literal(v):
    for p in range(1, 18):
        s = '%.*g' % (p, v)
        try:
            if struct.unpack('>f', struct.pack('>f', float(s)))[0] == v:
                break
        except OverflowError:  # rounded past FLT_MAX at this precision
            continue
    # everyday magnitudes read better in plain decimals (500.0f, not 5e+02f)
    if 'e' in s and 1e-4 <= abs(v) < 1e9:
        for d in range(0, 12):
            t = '%.*f' % (d, v)
            if struct.unpack('>f', struct.pack('>f', float(t)))[0] == v:
                s = t
                break
    if 'e' not in s and '.' not in s and 'inf' not in s and 'nan' not in s:
        s += '.0'
    return s + 'f'


def double_literal(v):
    s = repr(v)
    if 'e' not in s and '.' not in s:
        s += '.0'
    return s


def main():
    unit = sys.argv[1]
    dry = '--dry-run' in sys.argv
    path = 'src/%s.c' % unit
    text = open(path, encoding='latin-1', newline='').read()
    nl = '\r\n' if '\r\n' in text else '\n'
    syms = load_symbols()
    splits = load_splits()
    read = dol_reader()

    # top-level or block-scope, one name or several (`extern f32 a, b;`),
    # with any trailing comment (even one that wraps onto further lines)
    decl_re = re.compile(r'^([ \t]*)extern\s+(?:const\s+)?(f32|f64|float|double)\s+(\w+(?:\s*,\s*\w+)*)\s*;'
                         r'[ \t]*(?:/\*.*?\*/)?[^\r\n]*\r?\n', re.M | re.S)
    decls = [(m.group(2), n.strip()) for m in decl_re.finditer(text) for n in m.group(3).split(',')]
    # a fused file can repeat one extern; dtk may size a unit's last pool
    # constant to include the section's 8-byte alignment padding
    decls = list(dict.fromkeys((t, n) for t, n in decls if n in syms and syms[n][0] == '.sdata2'))
    # with no externs left the unit already writes literals; it may still
    # need its pool range claimed, which the steps below do

    # other src files referencing these names
    names = {n for _, n in decls}
    for root, _, files in os.walk('src'):
        for f in files:
            p = os.path.join(root, f).replace('\\', '/')
            if p == path or not f.endswith(('.c', '.h')):
                continue
            t = open(p, encoding='latin-1').read()
            t = re.sub(r'/\*.*?\*/|//[^\n]*', '', t, flags=re.S)  # a mention in a comment isn't a use
            shared = [n for n in names if re.search(r'\b%s\b' % n, t)]
            if shared:
                sys.exit('%s: %s also referenced by %s' % (unit, shared, p))

    # retail asm still linked from obj/ (auto splits, NonMatching units) can reference them too
    matching = set(re.findall(r'Object\(Matching, "([^"]+)\.c"', open('configure.py', encoding='utf-8').read()))
    # asm dumps of units that no longer exist (fused or renamed since the
    # last full asm regeneration) are stale; auto_ splits have no .c entry
    current = {u[:-2] for _, _, _, u in splits if u.endswith('.c')}
    asm_texts = {}
    for root, _, files in os.walk('build/GKREB2/asm'):
        for f in files:
            asm_unit = os.path.relpath(os.path.join(root, f), 'build/GKREB2/asm').replace('\\', '/')[:-2]
            if not f.endswith('.s') or asm_unit == unit or asm_unit in matching:
                continue
            if not asm_unit.startswith('auto_') and asm_unit not in current:
                continue
            asm_texts[asm_unit] = open(os.path.join(root, f), encoding='latin-1').read()

    def asm_users(n):
        return [u for u, t in asm_texts.items() if re.search(r'\b%s@' % n, t)]

    for n in names:
        users = asm_users(n)
        if users:
            sys.exit('%s: %s also referenced by asm %s' % (unit, n, users[0]))

    # A constant used by address/index or as an inline asm operand
    # (`lfs f1, NAME(r0)`) can't be a literal. --keep-address-taken leaves it
    # declared (the unit then can't link its own pool, so only for
    # NonMatching units) and converts the rest.
    keep = set()
    for _, n in decls:
        why = None
        # `&name` (not the second `&` of a `&& name` condition) or `name[`
        if re.search(r'(?<!&)&\s*%s\b|\b%s\s*\[' % (n, n), text):
            why = 'is used by address or index'
        elif re.search(r'\b%s\s*\(\s*r\d+\s*\)|\b%s@' % (n, n), text):
            why = 'is used as an asm operand'
        if why and ('--keep-address-taken' in sys.argv or '--local-address-taken' in sys.argv):
            keep.add(n)
        elif why:
            sys.exit('%s: %s %s' % (unit, n, why))

    # the pool also holds constants this unit already writes as literals:
    # size the range from everything retail's object for the unit references
    sys.path.insert(0, 'tools')
    import elfutil
    retail_obj = 'build/GKREB2/obj/%s.o' % unit
    referenced = set(n for _, n in decls)
    if os.path.exists(retail_obj):
        for name, value, size, info, shndx, secname in elfutil.list_symbols(retail_obj):
            if secname.startswith('.text'):
                for sym, _, _ in elfutil.read_relocations(retail_obj, shndx).values():
                    if sym in syms and syms[sym][0] == '.sdata2':
                        referenced.add(sym)
                break
    if not referenced:
        sys.exit('%s: no .sdata2 constants' % unit)
    for n in referenced - names:
        users = asm_users(n)
        if users:
            sys.exit('%s: %s also referenced by asm %s' % (unit, n, users[0]))
    addrs = sorted((syms[n][1], syms[n][2], n) for n in referenced)
    start = addrs[0][0]
    end = max(a + s for a, s, _ in addrs)
    end = (end + 7) & ~7
    if start % 8:
        sys.exit('%s: pool starts at %#x, not 8-aligned (mid-TU)' % (unit, start))
    # every symbol inside [start, end) must be one of ours
    inside = [n for n, (sec, a, s) in syms.items() if sec == '.sdata2' and start <= a < end]
    # MWCC emits the int-to-float conversion bias doubles into the pool itself
    conversion_bias = (b'\x43\x30\x00\x00\x80\x00\x00\x00', b'\x43\x30\x00\x00\x00\x00\x00\x00')
    # a constant only this unit's functions use is already a literal here
    extra = sorted(n for n in set(inside) - names
                   if read(syms[n][1], 8) not in conversion_bias and asm_users(n))
    if extra:
        sys.exit('%s: range %#x-%#x also holds %s' % (unit, start, end, extra))
    for a in range(start, end, 4):
        o = owner(splits, '.sdata2', a)
        if o and o != unit + '.c':
            sys.exit('%s: %#x already owned by %s' % (unit, a, o))

    local = '--local-address-taken' in sys.argv

    def strip_decl(m):
        all_names = [n.strip() for n in m.group(3).split(',')]
        rest = [n for n in all_names if n not in (names if local else names - keep)]
        if not rest:
            return ''
        if rest == all_names:
            return m.group(0)
        const = 'const ' if re.match(r'[ \t]*extern\s+const\b', m.group(0)) else ''
        return '%sextern %s%s %s;%s' % (m.group(1), const, m.group(2), ', '.join(rest), nl)
    text = decl_re.sub(strip_decl, text)

    for t, n in decls:
        if n in keep and local:
            # defined in the unit instead: a static const array as long as
            # dtk's object (the rsqrt Newton pair is loaded with one psq_l),
            # placed where the extern was; `&n` decays, a value use reads [0]
            _, a, size = syms[n]
            count = max(1, size // 4)
            vals = [float_literal(struct.unpack('>f', read(a + 4 * i, 4))[0]) for i in range(count)]
            text = re.sub(r'&\s*%s\b' % n, n, text)
            text = re.sub(r'(?<![\w&])%s\b(?!\s*\[)' % n, '%s[0]' % n, text)
            definition = 'static const f32 %s[%d] = { %s };%s' % (n, count, ', '.join(vals), nl)
            first = re.search(r'^\w[^;\n]*\)\s*\{', text, re.M)
            text = text[:first.start()] + definition + nl + text[first.start():]
            print('  %s defined in the unit: {%s}' % (n, ', '.join(vals)))
            continue
        if n in keep:
            print('  %s kept as an extern' % n)
            continue
        _, a, size = syms[n]
        raw = read(a, 4 if t in ('f32', 'float') else 8)
        if t in ('f32', 'float'):
            lit = float_literal(struct.unpack('>f', raw)[0])
        else:
            lit = double_literal(struct.unpack('>d', raw)[0])
        text = re.sub(r'\b%s\b' % n, lit, text)
        print('  %s = %s' % (n, lit))

    sp = open('config/GKREB2/splits.txt', encoding='utf-8', newline='').read()
    snl = '\r\n' if '\r\n' in sp else '\n'
    m = re.search(r'^%s:[^\n]*\n((?:\t[^\n]*\n)*)' % re.escape(unit + '.c'), sp, re.M)
    if not m:
        sys.exit('%s: no splits.txt entry' % unit)
    block = m.group(0)
    old = re.search(r'\t\.sdata2\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', block)
    if old and int(old.group(1), 16) == end:
        new_block = block.replace(old.group(0), '\t.sdata2     start:0x%08X end:0x%s' % (start, old.group(2)))
    elif old and int(old.group(2), 16) == start:
        new_block = block.replace(old.group(0), '\t.sdata2     start:0x%s end:0x%08X' % (old.group(1), end))
    elif old and start <= int(old.group(1), 16) and int(old.group(2), 16) <= end:
        # the unit already owns part of its pool; widen to the whole of it
        new_block = block.replace(old.group(0), '\t.sdata2     start:0x%08X end:0x%08X' % (start, end))
    elif old:
        sys.exit('%s: already owns .sdata2 %s-%s, not adjacent' % (unit, old.group(1), old.group(2)))
    else:
        new_block = block + '\t.sdata2     start:0x%08X end:0x%08X%s' % (start, end, snl)
    sp = sp[:m.start()] + new_block + sp[m.end():]
    print('%s: .sdata2 0x%08X-0x%08X' % (unit, start, end))
    if not dry:
        open(path, 'w', encoding='latin-1', newline='').write(text)
        open('config/GKREB2/splits.txt', 'w', encoding='utf-8', newline='').write(sp)


if __name__ == '__main__':
    main()
