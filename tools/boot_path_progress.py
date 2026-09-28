"""Progress toward the boot-to-title goal: how much of the code that runs
between power-on and the title screen's first frame matches retail.

usage: python tools/boot_path_progress.py [report.json ...] [--list] [--stage=title|menus|hub|level] [--tables]

The function set is everything reachable by direct calls (`bl`) in
retail's disassembly (build/GKREB2/asm) from main, the front end's init
and update, its phase handlers up to the title screen, and the callbacks
and threads started during boot. That over-approximates what actually
runs, but it is fixed, so scores from different commits compare. Each
report is scored by function address, so renames don't matter:
  matched  - bytes in functions at 100%
  fuzzy    - size-weighted fuzzy match

--stage widens the seed set step by step (each includes the previous):
  title - boot to the title screen (the default)
  menus - plus the rest of the front end (main menu, options, language,
          save-slot select, logo)
  hub   - plus the save screen and the world hub
  level - plus the Champion level state

--tables also follows symbol references into data objects and the
function pointers they hold (state tables, the actor-opcode table,
callbacks), which is closer to "everything that can run" at that stage.
"""
import collections
import glob
import json
import re
import sys

SEEDS = [
    'main', 'InitFrontEndState', 'UpdateFrontEndState', 'FrontEndEntry', 'FrontEndFirstBoot',
    'RunFrontEndLoadSequence', 'UpdateTitleScreenState', 'PollForResetOrDiscError',
    'DvdDriveStatusThreadMain', 'CardWorkerThreadMain',
]

# Tables of whole game states: the stage's seeds pick which states count,
# so --tables doesn't follow these.
STATE_TABLES = {'g_gameStates'}

# Each state's own phase-handler table, dispatched by index rather than
# `bl`: its entries are part of the stage even without --tables.
PHASE_TABLES = [
    ('title', ['g_frontEndPhaseHandlers']),
    ('menus', ['g_saveSlotSelectPhaseHandlers']),
    ('hub', ['g_saveScreenStateHandlers', 'sWorldHubSubsteps']),
    ('level', []),
]

STAGES = [
    ('title', []),
    ('menus', ['UpdateMainMenuState', 'UpdateSoundOptionsMenu', 'FrontEndAwaitSaveSlotSelectLoad',
               'UpdateLanguageSettingScreen', 'FrontEndIdle', 'ExitFrontEndState',
               'InitSaveSlotSelectState', 'UpdateSaveSlotSelectState', 'ExitSaveSlotSelectState',
               'InitLogoState', 'UpdateLogoState', 'ExitLogoState']),
    ('hub', ['InitSaveScreenState', 'UpdateSaveScreenState', 'ExitSaveScreenState',
             'InitWorldHubState', 'UpdateWorldHubState', 'ExitWorldHubState']),
    ('level', ['InitLevelState', 'UpdateLevelState', 'ExitLevelState']),
]


def stage_phase_tables(stage):
    tables = []
    for name, extra in PHASE_TABLES:
        tables += extra
        if name == stage:
            return tables
    return tables


def stage_seeds(stage):
    seeds = []
    for name, extra in STAGES:
        seeds += extra
        if name == stage:
            return seeds + stage_phase_tables(stage)
    sys.exit('unknown stage %r (choose from %s)' % (stage, ', '.join(n for n, _ in STAGES)))


def boot_path_addresses(extra_seeds=(), tables=False, phase_tables=()):
    """Addresses of every function reachable from the seeds by `bl`. With
    `tables`, also follow symbol references (@ha/@l/@sda21 and tail-call
    `b`) into data objects and on through the functions and objects those
    list (`.4byte Name`): function-pointer tables such as the game-state
    and actor-opcode tables."""
    calls = collections.defaultdict(set)
    addr = {}
    cur = None
    cur_obj = None
    for path in glob.glob('build/GKREB2/asm/**/*.s', recursive=True):
        for line in open(path, errors='replace'):
            m = re.match(r'\.fn (\S+),', line)
            if m:
                cur = m.group(1)
                continue
            m = re.match(r'\.obj (\S+),', line)
            if m:
                cur_obj = m.group(1)
                continue
            if line.startswith('.endfn'):
                cur = None
                continue
            if line.startswith('.endobj'):
                cur_obj = None
                continue
            if cur_obj is not None:
                if (tables and cur_obj not in STATE_TABLES) or cur_obj in phase_tables:
                    m = re.search(r'\.4byte\s+([A-Za-z_@$][\w@$.]*)', line)
                    if m:
                        calls[cur_obj].add(m.group(1))
                continue
            if cur is None:
                continue
            if cur not in addr:
                m = re.match(r'/\* ([0-9A-F]{8}) ', line.strip())
                if m:
                    addr[cur] = int(m.group(1), 16)
            m = re.search(r'\bbl\s+(\w+)', line)
            if m:
                calls[cur].add(m.group(1))
            elif tables:
                for m in re.finditer(r'([A-Za-z_][\w$]*)@(?:ha|l|sda21)', line):
                    calls[cur].add(m.group(1))
                m = re.search(r'\bb\s+([A-Za-z_]\w*)\s*$', line)
                if m and not m.group(1).startswith('.L'):
                    calls[cur].add(m.group(1))
    seen = set()
    stack = list(SEEDS) + list(extra_seeds)
    while stack:
        f = stack.pop()
        if f in seen:
            continue
        seen.add(f)
        stack.extend(calls.get(f, ()))
    return {addr[f]: f for f in seen if f in addr}


def score(report_path, addresses):
    rep = json.load(open(report_path))
    by_addr = {}
    for unit in rep['units']:
        for fn in unit.get('functions', []):
            va = int(fn.get('metadata', {}).get('virtual_address', 0))
            by_addr[va] = (fn['name'], int(fn.get('size', 0)), fn.get('fuzzy_match_percent', 0.0))
    total = matched = fuzzy = n100 = 0
    rows = []
    for va in addresses:
        if va not in by_addr:
            continue
        name, size, pct = by_addr[va]
        total += size
        fuzzy += size * pct / 100
        if pct >= 100:
            matched += size
            n100 += 1
        rows.append((pct, size, name))
    return total, matched, fuzzy, n100, len(rows), rows


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    reports = args or ['build/GKREB2/report.json']
    stage = next((a.split('=', 1)[1] for a in sys.argv[1:] if a.startswith('--stage=')), 'title')
    tables = '--tables' in sys.argv
    addresses = boot_path_addresses(stage_seeds(stage), tables, set(stage_phase_tables(stage)))
    print('stage: %s%s' % (stage, ' (following function-pointer tables)' if tables else ''))
    first = None
    for path in reports:
        total, matched, fuzzy, n100, n, rows = score(path, addresses)
        print('%s: %d functions, %d bytes' % (path, n, total))
        print('  matched %6.2f%%  (%d/%d functions at 100%%)' % (100 * matched / total, n100, n))
        print('  fuzzy   %6.2f%%' % (100 * fuzzy / total))
        if first is None:
            first = (matched, n100)
        elif first != (matched, n100):
            # How much of what the first (baseline) report left unmatched is now done.
            base_matched, base_n100 = first
            print('  gap closed since %s: %.1f%% of bytes, %d of %d functions (%.1f%%)' % (
                reports[0], 100 * (matched - base_matched) / (total - base_matched),
                n100 - base_n100, n - base_n100, 100 * (n100 - base_n100) / (n - base_n100)))
        if '--list' in sys.argv:
            for pct, size, name in sorted(rows):
                if pct < 100:
                    print('  %6.2f %6d %s' % (pct, size, name))


if __name__ == '__main__':
    main()
