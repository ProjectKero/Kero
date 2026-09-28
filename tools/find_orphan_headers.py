"""List include/game headers that nothing #includes.

An orphan is usually a stale declaration: a function that was renamed, or
a guessed prototype for library code (MusyX, the SDK) that now has real
headers. Review each one; the OSInternalStateGap*.h #error tripwires and
generated headers are expected.

usage: python tools/find_orphan_headers.py
"""
import glob
import os
import re

KEEP = {"ActorEventOpcode.h"}


def main():
    sources = glob.glob("src/**/*.[ch]", recursive=True) + glob.glob("include/**/*.h", recursive=True)
    included = set()
    for path in sources:
        if not os.path.isfile(path):
            continue
        try:
            text = open(path, encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        included.update(re.findall(r'#include\s*[<"]game/([^">]+)[">]', text))
    for path in sorted(glob.glob("include/game/*.h")):
        name = os.path.basename(path)
        if name in included or name in KEEP:
            continue
        text = open(path, encoding="utf-8", errors="replace").read()
        if "#error" in text:
            continue
        print(path)


if __name__ == "__main__":
    main()
