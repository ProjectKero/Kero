"""Auto-update the `@note Match: ...` line in a function's doc comment
directly from build/GKREB2/report.json's own per-function
fuzzy_match_percent - removes the manual "compute the percentage, find
the comment, hand-edit the string" burden.

Run `ninja build/GKREB2/report.json` first so the report is fresh.

Usage:
    python tools/update_match_note.py <FunctionName> [<FunctionName> ...]
    python tools/update_match_note.py < names.txt

For each function name: looks up its real fuzzy_match_percent, measures
its byte differences from the unit's retail and source objects, greps src/ for a
doc comment block containing `@note Match:` immediately followed
(within a few lines) by a function definition line naming that
symbol, and rewrites that one line in place - or, for a freshly landed
function whose doc comment has no Match line yet, inserts one after its
`@note Address:`/`@note Size:` lines. Never hand-write a placeholder
Match line; run this instead. Does nothing (reports a
warning) if it can't find exactly one confident match - never guesses
at a file to avoid silently editing the wrong doc comment.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import elfutil  # noqa: E402
import sync_match_percentages as sync  # noqa: E402


def load_fn_table(report_path='build/GKREB2/report.json'):
    d = json.load(open(report_path, encoding='utf-8'))
    fn_pct = {}
    for u in d['units']:
        for f in u.get('functions', []):
            # objdiff omits zero-valued fields, so a 0% function has no key.
            fn_pct[f['name']] = (f.get('fuzzy_match_percent', 0.0), u['name'], f.get('size'))
    return fn_pct


def format_note(pct, path, name):
    """The same `@note Match:` format sync_match_percentages.py writes:
    `100%`, or `N% (fuzzy) X (objcmp) Y (rawdiff)` measured from the unit's
    retail and source objects, with a trailing `equivalent` when
    asm_equiv.py proves the function behaves like retail."""
    if pct is None:
        return None
    obj_o, src_o = sync.unit_o_paths(path)
    if not (Path(obj_o).exists() and Path(src_o).exists()):
        return f'{pct:.2f}% (fuzzy)'
    _identical, diffs = elfutil.raw_bytes_match(obj_o, src_o, name)
    code = [d for d in diffs if not d[1].startswith('relocation differs')]
    verdict = sync.asm_equiv.verdict(obj_o, src_o, name) if diffs else 'IDENTICAL'
    if not code and verdict == 'IDENTICAL':
        # only relocation names differ, proven to name the same targets
        return sync.format_match(pct, 0, 0)
    equivalent = bool(diffs) and verdict in ('EQUIVALENT', 'IDENTICAL')
    return sync.format_match(pct, len(diffs) if code else 0, len(diffs), equivalent)


def find_doc_comment_files(name):
    """grep src/ for files defining this symbol (a real function definition
    line with a body, not just a forward declaration used for a dispatch
    table), return candidate file paths. Filters out files where the
    match is immediately followed by a `;` (a bare prototype) rather
    than a `{` (a real body) - resolves the common ambiguity where a
    dispatch-table file also declares the symbol without defining it."""
    out = subprocess.run(
        ['grep', '-rlE', '--exclude=.*', rf'^[A-Za-z_][A-Za-z0-9_ *]*\b{re.escape(name)}\s*\(', 'src'],
        capture_output=True, text=True)
    candidates = [line for line in out.stdout.splitlines() if line]
    if len(candidates) <= 1:
        return candidates
    def_re = re.compile(rf'^[A-Za-z_][A-Za-z0-9_ *]*\b{re.escape(name)}\s*\([^;]*?\)\s*\{{', re.M | re.S)
    with_body = [c for c in candidates if def_re.search(Path(c).read_text(encoding='utf-8'))]
    return with_body if with_body else candidates


def update_file(path, name, note):
    text = Path(path).read_text(encoding='utf-8')
    # Find the function definition line
    def_re = re.compile(rf'^[A-Za-z_][A-Za-z0-9_ *]*\b{re.escape(name)}\s*\(', re.M)
    m = def_re.search(text)
    if not m:
        return False, 'definition line not found'
    # Walk backwards to find the nearest preceding doc comment block's
    # own @note Match: line (must be in the SAME /** ... */ block, i.e.
    # no closing */ in between other than the one right before def line)
    before = text[:m.start()]
    close_idx = before.rfind('*/')
    if close_idx == -1:
        return False, 'no preceding doc comment found'
    open_idx = before.rfind('/**', 0, close_idx)
    if open_idx == -1:
        return False, 'no preceding /** found'
    block = text[open_idx:close_idx + 2]
    # A note may wrap onto indented continuation lines (` *   ...`); they are
    # part of the note and are replaced along with it.
    note_re = re.compile(r'( \* @note Match: )(.*)((?:\n \*  +\S.*)*)')
    nm = note_re.search(block)
    if not nm:
        # No Match line yet (freshly landed function): insert one right
        # after the block's last @note Address:/@note Size: line - but only
        # when this doc comment sits directly on the definition, so a new
        # line is never written into some unrelated earlier comment.
        if before[close_idx + 2:].strip():
            return False, 'no @note Match: line, and nearest doc comment is not directly above the definition'
        anchors = list(re.finditer(r'^ \* @note (?:Address|Size):.*$', block, re.M))
        if not anchors:
            return False, 'no @note Match:/Address:/Size: line to anchor an insert in the doc comment'
        at = anchors[-1].end()
        new_block = block[:at] + f'\n * @note Match: {note}' + block[at:]
        Path(path).write_text(text[:open_idx] + new_block + text[close_idx + 2:], encoding='utf-8')
        return True, f'inserted: {"@note Match: " + note!r}'
    old_line = nm.group(0)
    new_line = f'{nm.group(1)}{note}'
    if old_line.rstrip() == new_line.rstrip():
        return True, 'already up to date'
    new_block = block[:nm.start()] + new_line + block[nm.end():]
    new_text = text[:open_idx] + new_block + text[close_idx + 2:]
    Path(path).write_text(new_text, encoding='utf-8')
    return True, f'updated: {old_line.strip()!r} -> {new_line.strip()!r}'


def main():
    if len(sys.argv) > 1:
        names = sys.argv[1:]
    else:
        names = [line.strip() for line in sys.stdin if line.strip()]

    fn_pct = load_fn_table()
    for name in names:
        entry = fn_pct.get(name)
        if entry is None:
            print(f'{name}: NOT FOUND in report.json')
            continue
        pct, unit, size = entry
        files = find_doc_comment_files(name)
        if len(files) != 1:
            print(f'{name}: {pct:.2f}% - ambiguous/ no single defining file found ({files}), not editing')
            continue
        note = format_note(pct, files[0], name)
        ok, msg = update_file(files[0], name, note)
        status = 'OK' if ok else 'SKIP'
        print(f'{name}: {pct:.2f}% [{status}] {files[0]}: {msg}')


if __name__ == '__main__':
    main()
