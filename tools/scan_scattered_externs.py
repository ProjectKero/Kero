"""Find "scattered extern" anti-pattern instances: a local `extern RET NAME(...);`
declaration inside some src/**/*.c file (top-level OR function-local scope -
this has shown up inside function bodies too, e.g. exit-handler bodies)
that should instead be a #include of a real shared header under include/.

Standing project rule: every non-static function used across files must be
declared via a real shared header (include/<dir>/<Name>.h), never a local
extern re-declared inside whichever .c file happens to call it. Local
externs drift silently after a rename/re-signature and hide real type/
arg-count bugs (multiple confirmed real bugs caught this way - see the
2026-09-01 sweep and the Nop_80087868 signature fix).

This scanner classifies each local extern found into one of:

  DUPLICATE_OF_HEADER   - a real include/**/*.h already declares this name;
                           the local extern is a pure duplicate that should
                           be deleted in favor of #include-ing the real
                           header (this is where a stale/wrong-signature
                           extern most often hides a real bug, since the
                           header may have since been corrected out from
                           under this one file).
  MULTI_CALLER_NO_HEADER - no header declares this name yet, but 2+ distinct
                           .c files each locally extern it - a duplication
                           that should be consolidated into ONE new header.
  SINGLE_CALLER_NO_HEADER - no header declares this name yet, and only one
                           .c file references it via local extern. Per this
                           project's established convention (see the
                           2026-09-01 precedent's own file list), these
                           still get a proper single-purpose header.

For every group, the scanner also records the *defining* file's real
signature (the top-level, non-static `RET NAME(args) {' definition) when it
can find one in src/**/*.c, and flags any local extern whose declared
signature textually disagrees with either the definition or with sibling
externs of the same name - these disagreements are exactly where real bugs
hide and need ground-truth disasm verification before picking a side.

Usage:
    python tools/scan_scattered_externs.py                # full report
    python tools/scan_scattered_externs.py --name FOO      # just one symbol
    python tools/scan_scattered_externs.py --category DUPLICATE_OF_HEADER
    python tools/scan_scattered_externs.py --json out.json # machine-readable
"""
import argparse
import glob
import json
import os
import re

# Matches `extern <stuff> NAME ( <args> ) ;`. Anchored on the literal
# 'extern' keyword so the engine's search only attempts a match at actual
# extern occurrences (rare), not at every character position - args/ret may
# span multiple lines since negated character classes match '\n' regardless
# of DOTALL, but nested parens (function-pointer args) are not supported to
# keep this from backtracking badly on large files.
EXTERN_RE = re.compile(
    r'extern\s+([^;{}()]+?)\b(\w+)\s*\(([^;{}]*)\)\s*;')

# Matches a top-level (column-0) function *definition*: `RET NAME(args) {`
# not preceded by 'extern' or 'static' or ending in ';'. Anchored at line
# start via MULTILINE so the engine only attempts a match once per line.
# This is a heuristic - good enough to recover the "real" signature for
# cross-checking.
DEFINITION_RE = re.compile(
    r'^(?P<ret>[A-Za-z_][\w \t\*]*?)\b(?P<name>[A-Za-z_]\w*)\s*'
    r'\((?P<args>[^;{}()]*)\)\s*\n?\s*\{',
    re.MULTILINE)

# Matches a header's top-level prototype `RET NAME(args);`. Anchored at
# line start via MULTILINE (like DEFINITION_RE) instead of trying every
# character position - nested parens in args are not supported (rare in
# this codebase's headers; the few function-pointer-typedef cases are
# handled fine since typedefs don't end in a bare ');' at line scope).
HEADER_DECL_RE = re.compile(
    r'^[ \t]*(?P<ret>[A-Za-z_][\w \t\*]*?)\b(?P<name>[A-Za-z_]\w*)\s*'
    r'\((?P<args>[^;{}()]*)\)\s*;',
    re.MULTILINE)


def is_at_address_pseudo_call(name, args):
    """AT_ADDRESS(addr) (include/dolphin/types.h) is a fixed-address
    annotation macro used like `extern TYPE VAR AT_ADDRESS(0x800030C8);` -
    textually indistinguishable from a real extern function declaration
    (NAME immediately followed by parens), but it's a global VARIABLE
    declaration, not a function. Recognize it by name or by its
    characteristic single-bare-hex-literal argument."""
    if name == 'AT_ADDRESS':
        return True
    return bool(re.fullmatch(r'0x[0-9A-Fa-f]+', args.strip()))


def norm_sig(ret, args):
    ret = re.sub(r'^(?:extern|ASM|asm|register|static|inline)\s+', '', ret.strip())
    ret = re.sub(r'^(?:extern|ASM|asm|register|static|inline)\s+', '', ret.strip())
    ret = re.sub(r'\s+', ' ', ret).strip()
    args = re.sub(r'\s+', ' ', args).strip()
    args = re.sub(r'\s*\*\s*', ' *', args)
    args = re.sub(r'\s*,\s*', ', ', args)
    ret = re.sub(r'\s*\*\s*', ' *', ret)
    return f'{ret}({args})'


def _strip_param_name(param):
    """Reduce one already-normalized parameter ('TYPE *name', 'TYPE name',
    or a bare 'TYPE') down to just its type, dropping the trailing
    identifier when one is present, so a cosmetic argument-name difference
    (e.g. `s32 a` vs `s32 x`) is never mistaken for a real type-level
    signature disagreement."""
    param = re.sub(r'\[[^\]]*\]', '', param).strip()
    param = re.sub(r'^register\s+', '', param)
    if param in ('void', '...', ''):
        return param
    parts = param.split(' ')
    if len(parts) < 2:
        return param
    last = parts[-1]
    m = re.match(r'^(\*+)(\w*)$', last)
    if m:
        stars, ident = m.group(1), m.group(2)
        if ident:
            return ' '.join(parts[:-1]) + ' ' + stars
        return param  # bare '*'/'**' with no trailing name - already type-only
    return ' '.join(parts[:-1])


def type_sig(norm_signature):
    """Collapse a norm_sig() string down to a type-only signature (strip
    every parameter's argument name) for real signature comparison."""
    m = re.match(r'^(.*?)\(([^)]*)\)$', norm_signature)
    if not m:
        return norm_signature
    ret, args = m.group(1).strip(), m.group(2).strip()
    if args == '':
        params = []
    else:
        params = [_strip_param_name(p) for p in args.split(', ')]
    return f'{ret}({", ".join(params)})'


def _split_type_sig(sig):
    """('ret', [param, ...]) from a type_sig() string."""
    m = re.match(r'^(.*?)\(([^)]*)\)$', sig)
    if not m:
        return sig, []
    ret, args = m.group(1).strip(), m.group(2).strip()
    params = [] if args in ('', 'void') else [p.strip() for p in args.split(', ')]
    return ret, params


def _param_class(t):
    return 'ptr' if '*' in t else t


def is_safe_trailing_widening(extern_tsig, def_tsig):
    """True when `def_tsig` is a real function whose body simply never reads
    one or more of `extern_tsig`'s TRAILING parameters - a pattern used
    deliberately by dispatch-table caller files (e.g. g_actorEventOpcodeTable's
    own ActorInitValueHandlers.c - see that file's own top comment).

    NOT actually safe/portable C: calling a function through a pointer
    whose type isn't compatible with the function's own defined type is
    undefined behavior per ISO C (C11 6.3.2.3p8), full stop - this is only
    ever "safe" as an empirical, ABI-specific fact about this project's
    real target (PowerPC EABI via this exact MWCC build), where an unread
    trailing register/stack argument costs zero instructions and has never
    been observed to break. It is NOT something to rely on if this project
    is ever retargeted to a different compiler/architecture. This function
    exists only to stop the scanner re-flagging an already-known, already-
    load-bearing (byte-match-verified) instance of that non-portable
    pattern as if it were a fresh bug to fix - it is a NOISE FILTER for
    triage, not an endorsement. Returns True iff def has <= extern's
    param count AND every shared leading parameter is class-compatible
    (both pointers, or the exact same scalar type) AND the return type
    agrees or extern's is void (a dispatch slot's return value is never
    read)."""
    ext_ret, ext_params = _split_type_sig(extern_tsig)
    def_ret, def_params = _split_type_sig(def_tsig)
    if len(def_params) > len(ext_params):
        return False
    for ep, dp in zip(ext_params, def_params):
        if _param_class(ep) != _param_class(dp):
            return False
    if ext_ret != 'void' and ext_ret != def_ret:
        return False
    return True


def is_address_taken_only(name, text):
    """True when `name` never appears as a direct call (`name(...)`)
    anywhere in `text` outside of its own `extern` declaration(s) - i.e.
    every reference to it is address-taken (typically immediately cast to
    a dispatch table's real element function-pointer type, e.g.
    `(GameStateFunc) MaybeUpdateResultsState` or
    `(void (*)(void *))((u8*) fn_80088680)`).

    When true, the extern's own declared signature (often a placeholder
    `void(void)` far narrower than the real definition) is never actually
    exercised as a real call in this file - the real arguments are
    supplied by whatever invokes the table slot later, using the table's
    own (correctly wide) element type, not this extern's. This is a
    different safe pattern than `is_safe_trailing_widening` (which
    handles a real direct call through a WIDER extern than the callee
    needs) - here the extern is NARROWER than the definition, which would
    be a real bug if it were ever actually called through, but isn't."""
    text_no_externs = EXTERN_RE.sub(' ', text)
    return re.search(r'\b' + re.escape(name) + r'\s*\(', text_no_externs) is None


def find_includes(text):
    return set(re.findall(r'#include\s*"([^"]+)"', text))


def scan_headers():
    """Return {func_name: [(header_path, norm_signature), ...]}."""
    decls = {}
    for hpath in glob.glob('include/**/*.h', recursive=True):
        if not os.path.isfile(hpath):
            continue
        hpath_norm = hpath.replace('\\', '/')
        with open(hpath_norm, encoding='utf-8') as f:
            text = f.read()
        # Strip comments to avoid false hits inside documentation.
        text_nc = re.sub(r'/\*.*?\*/', ' ', text, flags=re.DOTALL)
        text_nc = re.sub(r'//[^\n]*', '', text_nc)
        for m in HEADER_DECL_RE.finditer(text_nc):
            ret, name, args = m.group(1), m.group(2), m.group(3)
            if name in ('if', 'for', 'while', 'switch', 'sizeof', 'return'):
                continue
            if is_at_address_pseudo_call(name, args):
                continue
            decls.setdefault(name, []).append(
                (hpath_norm, norm_sig(ret, args)))
    return decls


def scan_definitions():
    """Return {func_name: [(c_path, norm_signature), ...]} for likely
    top-level function definitions (best-effort)."""
    defs = {}
    for cpath in glob.glob('src/**/*.c', recursive=True):
        if not os.path.isfile(cpath):
            continue
        cpath_norm = cpath.replace('\\', '/')
        with open(cpath_norm, encoding='utf-8') as f:
            text = f.read()
        text_nc = re.sub(r'/\*.*?\*/', ' ', text, flags=re.DOTALL)
        text_nc = re.sub(r'//[^\n]*', '', text_nc)
        for m in DEFINITION_RE.finditer(text_nc):
            ret, name, args = m.group('ret'), m.group('name'), m.group('args')
            if 'static' in ret:
                continue
            if name in ('if', 'for', 'while', 'switch', 'return'):
                continue
            defs.setdefault(name, []).append(
                (cpath_norm, norm_sig(ret, args)))
    return defs


def scan_externs():
    """Return ({func_name: [(c_path, norm_signature, raw_ret), ...]},
    {c_path: decommented_text}) - the second dict lets classify() check
    how each caller actually USES a name (direct call vs. address-taken-
    only) without re-reading every file."""
    externs = {}
    file_texts = {}
    for cpath in glob.glob('src/**/*.c', recursive=True):
        if not os.path.isfile(cpath):
            continue
        cpath_norm = cpath.replace('\\', '/')
        with open(cpath_norm, encoding='utf-8') as f:
            text = f.read()
        text_nc = re.sub(r'/\*.*?\*/', ' ', text, flags=re.DOTALL)
        text_nc = re.sub(r'//[^\n]*', '', text_nc)
        file_texts[cpath_norm] = text_nc
        for m in EXTERN_RE.finditer(text_nc):
            ret, name, args = m.group(1), m.group(2), m.group(3)
            if name in ('if', 'for', 'while', 'switch', 'sizeof', 'C'):
                continue
            if '"' in ret:
                # extern "C" { ... } style block - skip.
                continue
            if is_at_address_pseudo_call(name, args):
                continue
            externs.setdefault(name, []).append(
                (cpath_norm, norm_sig(ret, args)))
    return externs, file_texts


def classify(externs, headers, defs, file_texts=None):
    file_texts = file_texts or {}
    results = []
    for name, occurrences in sorted(externs.items()):
        caller_files = sorted(set(c for c, _ in occurrences))
        sigs = sorted(set(s for _, s in occurrences))
        header_hits = headers.get(name)
        def_hits = defs.get(name)
        type_sigs = sorted(set(type_sig(s) for s in sigs))
        disagreement = len(type_sigs) > 1
        if header_hits:
            hsig = type_sig(header_hits[0][1])
            if hsig not in type_sigs:
                disagreement = True
            category = 'DUPLICATE_OF_HEADER'
        elif len(caller_files) >= 2:
            category = 'MULTI_CALLER_NO_HEADER'
        else:
            category = 'SINGLE_CALLER_NO_HEADER'
        safe_widened = False
        dispatch_table_only = False
        if def_hits:
            dsig = type_sig(def_hits[0][1])
            if dsig not in type_sigs:
                disagreement = True
                # A real disagreement can still be one of two documented
                # safe patterns rather than a genuine bug - only ever
                # suppress it when EVERY extern occurrence agrees (a real
                # cross-file signature conflict must still surface).
                safe_widened = len(type_sigs) == 1 and is_safe_trailing_widening(
                    type_sigs[0], dsig)
                # The opposite shape: extern is NARROWER than the real
                # definition (often a bare `void(void)` placeholder), but
                # every caller only takes its ADDRESS (immediately cast to
                # a dispatch table's real element type) and never actually
                # calls it directly through that narrow extern - see
                # is_address_taken_only's docstring.
                dispatch_table_only = (not safe_widened and file_texts and
                    all(is_address_taken_only(name, file_texts.get(c, ''))
                        for c in caller_files))
        results.append({
            'name': name,
            'category': category,
            'callers': caller_files,
            'extern_signatures': sigs,
            'extern_type_signatures': type_sigs,
            'header': header_hits,
            'definition': def_hits,
            'disagreement': disagreement,
            'safe_widened': safe_widened,
            'dispatch_table_only': dispatch_table_only,
        })
    return results


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--name')
    ap.add_argument('--category')
    ap.add_argument('--json')
    ap.add_argument('--disagreements-only', action='store_true')
    ap.add_argument('--include-safe-widened', action='store_true',
                     help='also show disagreements that are one of two '
                          'documented safe dispatch-table patterns - '
                          'hidden by default as triage noise: (1) extern '
                          'WIDER than a real direct-call definition that '
                          'just never reads its trailing args (see '
                          'is_safe_trailing_widening - real UB per C11 '
                          '6.3.2.3p8, empirically harmless on this '
                          "project's PowerPC/MWCC target); (2) extern "
                          'NARROWER than the definition but never actually '
                          'called through it - only address-taken and '
                          'cast to the real element type at a dispatch '
                          'table entry (see is_address_taken_only)')
    args = ap.parse_args()

    headers = scan_headers()
    defs = scan_definitions()
    externs, file_texts = scan_externs()
    results = classify(externs, headers, defs, file_texts)

    if args.name:
        results = [r for r in results if r['name'] == args.name]
    if args.category:
        results = [r for r in results if r['category'] == args.category]
    if args.disagreements_only:
        results = [r for r in results if r['disagreement']]
    if not args.include_safe_widened:
        results = [r for r in results
                    if not r['safe_widened'] and not r['dispatch_table_only']]

    if args.json:
        with open(args.json, 'w', encoding='utf-8') as f:
            json.dump(results, f, indent=2)
        print(f'wrote {len(results)} entries to {args.json}')
        return

    by_cat = {}
    for r in results:
        by_cat.setdefault(r['category'], []).append(r)

    print(f'total distinct extern-declared names: {len(externs)}')
    for cat in ('DUPLICATE_OF_HEADER', 'MULTI_CALLER_NO_HEADER',
                'SINGLE_CALLER_NO_HEADER'):
        print(f'  {cat}: {len(by_cat.get(cat, []))}')
    n_dis = sum(1 for r in results if r['disagreement'])
    print(f'signature disagreements (extern vs header/definition/sibling): {n_dis}')
    if not args.include_safe_widened:
        all_results = classify(externs, headers, defs, file_texts)
        n_suppressed = sum(1 for r in all_results
                            if r['safe_widened'] or r['dispatch_table_only'])
        print(f'  ({n_suppressed} more hidden as one of the 2 known safe '
              f'dispatch-table patterns - pass --include-safe-widened to '
              f'see them)')
    print()

    for r in results:
        flag = ' *** DISAGREEMENT ***' if r['disagreement'] else ''
        print(f"[{r['category']}] {r['name']}{flag}")
        for c in r['callers']:
            print(f'    caller: {c}')
        for s in r['extern_signatures']:
            print(f'    extern sig: {s}')
        if r['header']:
            for hpath, hsig in r['header']:
                print(f'    HEADER {hpath}: {hsig}')
        if r['definition']:
            for dpath, dsig in r['definition']:
                print(f'    DEFINED {dpath}: {dsig}')
        print()


if __name__ == '__main__':
    main()
