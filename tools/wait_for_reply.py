"""Block until a handoff file on origin/main gets a new numbered reply, then print it.

    python tools/wait_for_reply.py [handoffs/permuter-bot.md]

Run it with the Bash tool and wait for it to finish. It fetches origin/main
every 30 seconds without touching the working tree. It first prints the
newest reply already there, then exits as soon as the file has more `## N.`
sections than when it started, printing the new ones.
After 9 minutes it prints "no reply yet" and exits: run it again.
"""
import re
import subprocess
import sys
import time

path = sys.argv[1] if len(sys.argv) > 1 else 'handoffs/permuter-bot.md'


def sections():
    subprocess.run(['git', 'fetch', '-q', 'origin', 'main'], capture_output=True)
    text = subprocess.run(['git', 'show', f'origin/main:{path}'], capture_output=True, text=True).stdout
    return re.split(r'(?m)^(?=## \d+\.)', text)[1:]


first = sections()
start = len(first)
if first:
    # The newest reply may already be the answer: show it before waiting.
    print('Latest reply so far:\n\n' + first[-1].strip() + '\n\n'
          + 'If that answers your last message, act on it now and stop this command. '
          + 'Waiting for a newer reply...', flush=True)
deadline = time.time() + 540
while time.time() < deadline:
    time.sleep(30)
    now = sections()
    if len(now) > start:
        print(''.join(now[start:]).strip())
        sys.exit(0)
print(f'no reply yet in {path}; run this command again: python tools/wait_for_reply.py {path}')
