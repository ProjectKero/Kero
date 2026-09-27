"""Usage: python tools/apply_edits.py SPEC [SPEC ...] [--dry-run]

Applies exact-text replacements listed in a spec file, so multi-line edits
never have to pass through shell quoting (heredocs mangle backslashes and
quotes). Write the spec with an editor or the Write tool, then run this.

Spec format - one or more blocks:

    @@@ path/to/file.c
    <<<
    old text (exact, may span lines)
    ===
    new text
    >>>

Each block's old text must occur exactly once in the file unless the header
line ends with `all` (`@@@ path/to/file.c all`), which replaces every
occurrence. An empty old text with header `@@@ path create` writes the new
text as the whole file. Files are read and written as latin-1 with their
line endings untouched. Nothing is written unless every block applies.
A block with nothing between `===` and `>>>` deletes the old text together
with the line break that ends it, so whole lines vanish without leaving a
blank one.
"""
import sys


def parse(spec_text):
    blocks = []
    lines = spec_text.split('\n')
    i = 0
    while i < len(lines):
        line = lines[i]
        if not line.startswith('@@@ '):
            i += 1
            continue
        path, mode = line[4:].strip(), ''
        head, _, last = path.rpartition(' ')
        if head and last in ('all', 'create'):
            path, mode = head, last
        i += 1
        if i >= len(lines) or lines[i] != '<<<':
            sys.exit('expected <<< after header for %s' % path)
        i += 1
        old = []
        while i < len(lines) and lines[i] != '===':
            old.append(lines[i])
            i += 1
        i += 1
        new = []
        while i < len(lines) and lines[i] != '>>>':
            new.append(lines[i])
            i += 1
        if i >= len(lines):
            sys.exit('unterminated block for %s' % path)
        i += 1
        blocks.append((path, mode, '\n'.join(old), '\n'.join(new) if new else None))
    return blocks


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry-run' in sys.argv
    if not args:
        sys.exit(__doc__)
    blocks = []
    for spec in args:
        blocks += parse(open(spec, encoding='utf-8').read())
    files = {}
    for path, mode, old, new in blocks:
        if mode == 'create':
            files[path] = (new or '') + '\n'
            continue
        if path not in files:
            files[path] = open(path, encoding='latin-1', newline='').read()
        text = files[path]
        if new is None:
            new = ''
            for eol in ('\r\n', '\n'):
                if old + eol in text:
                    old += eol
                    break
        n = text.count(old)
        if mode == 'all':
            if n == 0:
                sys.exit('%s: old text not found:\n%s' % (path, old[:200]))
            files[path] = text.replace(old, new)
        else:
            if n != 1:
                sys.exit('%s: old text found %d times (need exactly 1):\n%s' % (path, n, old[:200]))
            files[path] = text.replace(old, new, 1)
    for path, text in files.items():
        print(('would update ' if dry else 'updated ') + path)
        if not dry:
            open(path, 'w', encoding='latin-1', newline='').write(text)


if __name__ == '__main__':
    main()
