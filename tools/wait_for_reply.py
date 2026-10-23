"""Print the replies in a handoff file that you have not seen yet, waiting for one if there are none.

    python tools/wait_for_reply.py [handoffs/permuter-bot.md]

Run it with the Bash tool and let it finish. It reads the file from
origin/main (git fetch; the working tree is not touched) and remembers, in
.git/, the highest `## N.` reply number it has already shown this checkout,
so a file trimmed down to its current replies still works. Replies you have
not seen are printed at once. If there are none, it checks every 30
seconds and prints the next one as soon as it appears. After 9 minutes
without one it prints "no reply yet": run it again.
"""
import os
import re
import subprocess
import sys
import time

path = sys.argv[1] if len(sys.argv) > 1 else 'handoffs/permuter-bot.md'
git_dir = subprocess.run(['git', 'rev-parse', '--git-dir'], capture_output=True, text=True).stdout.strip()
seen_file = os.path.join(git_dir, 'wait_for_reply.' + re.sub(r'\W', '_', path))


def sections():
    """(number, text) of each `## N.` reply."""
    subprocess.run(['git', 'fetch', '-q', 'origin', 'main'], capture_output=True)
    text = subprocess.run(['git', 'show', f'origin/main:{path}'], capture_output=True, text=True).stdout
    return [(int(re.match(r'## (\d+)\.', p).group(1)), p) for p in re.split(r'(?m)^(?=## \d+\.)', text)[1:]]


try:
    seen = int(open(seen_file).read())
except (OSError, ValueError):
    seen = 0
deadline = time.time() + 540
while True:
    new = [(n, p) for n, p in sections() if n > seen]
    if new:
        print(''.join(p for _, p in new).strip())
        open(seen_file, 'w').write(str(max(n for n, _ in new)))
        sys.exit(0)
    if time.time() > deadline:
        break
    time.sleep(30)
print(f'no reply yet in {path}; run this command again: python tools/wait_for_reply.py {path}')
