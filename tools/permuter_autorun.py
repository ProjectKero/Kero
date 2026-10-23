# Start with handoffs/autorun/README.md (how to run this) and the
# kero-permuter-workflow skill (the rules). Do not re-derive them from the code.
"""Run the permuter over a queue of functions, unattended, and land what is safe.

    python tools/permuter_autorun.py prepare --out handoffs/autorun/<machine>.txt [Func ...]
    python tools/permuter_autorun.py run --queue handoffs/autorun/<machine>.txt [-j 7]
    python tools/permuter_autorun.py scavenge [Func ...]
    python tools/permuter_autorun.py set-aside <Func>
    python tools/permuter_autorun.py status
    python tools/permuter_autorun.py list-review
    python tools/permuter_autorun.py accept <Func> | reject <Func>

The queue file lists one function per line (blank lines and `#` comments are
ignored). For each function, in order:

 1. Pull main. Skip the function if it already matches.
 2. Build the scaffold (permuter_new, permuter_reduce, permuter.py --debug)
    and check it with permuter_ties. A scaffold that does not reproduce the
    real build is skipped ("unfaithful").
 3. Run the permuter (permuter_run.py) until it stalls or reaches
    --iterations.
 4. Splice each output that scores at or below the base into the real
    source and rebuild the unit. The best one that lowers rawdiff, with every
    other function in the unit unchanged, wins. For a function that is not
    equivalent to retail yet, any output that makes it equivalent
    (tools/asm_equiv.py) beats every output that does not, at any rawdiff.
 5. Minimize the winner (tools/source_minimize.py): every hunk the code does
    not need goes back to the old text, and lines the change leaves dead are
    deleted when the function's bytes stay identical. A new compiler warning
    (an uninitialized variable) blocks any step.
 6. Decide, with no judgment involved:
      - The change lands when it is proven safe: a function that was
        equivalent to retail is still equivalent (tools/asm_equiv.py), and a
        function that was not is now equivalent to retail or is equivalent
        to our own previous compile, i.e. only register allocation changed.
        It must also leave no permuter names (new_var, inline_fn), new
        helpers, empty blocks, `if (1)`, self-assignments or comma
        expressions behind.
      - Anything else that lowers rawdiff is written to
        handoffs/autorun/review/<Func>.patch for a reviewer, and the source
        is left alone.
 7. Landing updates the match note, checks main.dol, commits and pushes.

Work dirs: this tool builds and runs in tools/permuter_autorun_work/<Func>,
never in tools/permuter_work (hand-built scaffolds). When a function's work
dir still holds outputs from a run that was killed (no live permuter_run.py
lock), `run` judges those first and only starts over when they hold nothing.
`scavenge` does the same for every work dir in both places, whoever left it
there, and lands or queues for
review what it finds. A dir is deleted only once its outputs
have been judged and the outcome recorded (never after an error); dirs
without outputs, loose files and a dir a live run holds are left alone.

Before `run` or `scavenge` starts, a preflight check makes sure this
machine's compiler output matches everyone else's: main.dol must build
byte-identical and every @note Match line must hold. Otherwise it stops.

Progress is kept in build/permuter_autorun/state.json, so a restarted run
picks up at the next unfinished function. Machines can share one queue with
--shard K/N (machine K of N takes every Nth entry). Results are appended to
handoffs/autorun/<queue name>.log.md and pushed with the next commit.

Review: `list-review` shows the waiting patches with the reason each needs a
look; `accept <Func>` applies one, re-measures, updates the note, commits and
pushes; `reject <Func>` deletes it.
"""
import argparse
import datetime
import difflib
import glob
import json
import os
import re
import shutil
import socket
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import source_minimize  # noqa: E402
from source_minimize import open  # noqa: E402,A004  (UTF-8 text files)
import screen_permuter_candidates as screen  # noqa: E402

STATE = os.path.join(ROOT, 'build', 'permuter_autorun', 'state.json')
# This tool's own work dirs, apart from tools/permuter_work (hand-built
# scaffolds), so neither can trip over the other. scavenge looks in both.
AUTO_WORK = os.path.join(ROOT, 'tools', 'permuter_autorun_work')
WORK_ROOTS = (AUTO_WORK, os.path.join(ROOT, 'tools', 'permuter_work'))
REVIEW_DIR = os.path.join(ROOT, 'handoffs', 'autorun', 'review')
MAX_CANDIDATES = 12
DONE = ('landed', 'no-win', 'review', 'unfaithful', 'matched', 'not-found')
# 'busy' (another run holds the work dir) and 'error' are retried next time.


def run(cmd, **kw):
    kw.setdefault('cwd', ROOT)
    kw.setdefault('capture_output', True)
    kw.setdefault('text', True)
    if kw['text']:
        kw.setdefault('encoding', 'utf-8')
        kw.setdefault('errors', 'surrogateescape')
    return subprocess.run(cmd, **kw)


def git(*args, check=True):
    r = run(['git', *args])
    if check and r.returncode:
        raise RuntimeError(f'git {" ".join(args)} failed: {r.stderr.strip()}')
    return r.stdout


def load_state():
    try:
        return json.load(open(STATE))
    except (OSError, ValueError):
        return {}


def save_state(state):
    os.makedirs(os.path.dirname(STATE), exist_ok=True)
    tmp = STATE + '.tmp'
    json.dump(state, open(tmp, 'w'), indent=1, sort_keys=True)
    os.replace(tmp, STATE)


def unit_of(func):
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json')))
    for u in rep['units']:
        for f in u.get('functions', []):
            if f['name'] == func:
                return u['name'][len('main/'):]
    return None


def rawdiff(unit, func, obj=None):
    obj = obj or f'build/GKREB2/src/{unit}.o'
    out = run([sys.executable, 'tools/elfutil.py', 'rawdiff', f'build/GKREB2/obj/{unit}.o', obj, func]).stdout
    first = out.splitlines()[0] if out else ''
    if 'IDENTICAL' in first:
        return 0
    m = re.search(r'(\d+) real', first)
    return int(m.group(1)) if m else None


def proven(a, b, func):
    """True when asm_equiv proves `func` in object b behaves like in object a."""
    out = run([sys.executable, 'tools/asm_equiv.py', a, b, func]).stdout
    first = out.split('\n', 1)[0]
    return ': EQUIVALENT' in first or ': IDENTICAL' in first


def build_scaffold(func, unit, work):
    shutil.rmtree(work, ignore_errors=True)
    src = f'src/{unit}.c'
    r = run([sys.executable, 'tools/permuter_new.py', func, f'build/GKREB2/asm/{unit}.s', work,
             '--base', src, '--src-path', src])
    if r.returncode:
        return None, 'permuter_new failed: ' + (r.stderr or r.stdout).strip()[-300:]
    r = run([sys.executable, 'tools/permuter_reduce.py', work])
    if r.returncode:
        return None, 'permuter_reduce failed: ' + (r.stderr or r.stdout).strip()[-300:]
    helpers = inline_helpers(open(os.path.join(ROOT, src)).read(), func)
    if helpers:
        with open(os.path.join(work, 'settings.toml'), 'a') as f:
            f.write('also_randomize = [' + ', '.join(f'"{h}"' for h in helpers) + ']\n')
    for name in ('debug_compiled_object.o', 'debug_source.c'):
        if os.path.exists(os.path.join(ROOT, name)):
            os.remove(os.path.join(ROOT, name))
    r = run([sys.executable, 'tools/permuter/permuter.py', work, '--debug'], timeout=1200)
    m = re.search(r'base score = (\d+)', r.stdout + r.stderr)
    for name in ('debug_compiled_object.o', 'debug_source.c'):
        if os.path.exists(os.path.join(ROOT, name)):
            shutil.move(os.path.join(ROOT, name), os.path.join(work, name))
    if not m:
        # Say why: the last lines the permuter printed, joined so they fit the log row.
        tail = [l.strip() for l in (r.stdout + r.stderr).strip().splitlines() if l.strip()][-4:]
        open(os.path.join(work, 'debug_output.txt'), 'w', encoding='utf-8').write(r.stdout + r.stderr)
        return None, 'permuter --debug gave no base score: ' + (' / '.join(tail) or 'no output')[:300]
    r = run([sys.executable, 'tools/permuter_ties.py', 'check', func, '--work', work])
    first = (r.stdout.strip().splitlines() or [''])[0]
    if not first.startswith('FAITHFUL'):
        # permuter_ties prints nothing when it fails outright; show why.
        why = first or (r.stderr.strip().splitlines() or ['no output'])[-1]
        return None, 'scaffold not faithful: ' + why[:200]
    return int(m.group(1)), None


def candidate_function(text, func):
    """(signature line, body lines) of `func` in a permuter output."""
    lines = text.splitlines()
    starts = [i for i, l in enumerate(lines)
              if re.match(r'^[A-Za-z_][\w\s\*]*?\b' + re.escape(func) + r'\s*\(', l) and not l.rstrip().endswith(';')]
    if not starts:
        return None
    i = starts[-1]
    j = i  # the line that opens the body: the signature itself or a later `{`
    while not lines[j].rstrip().endswith('{'):
        j += 1
    k = j + 1
    while lines[k] != '}':
        k += 1
    return lines[i], lines[j + 1:k]


def house_style(body):
    """Permuter output (Allman braces, 2-space indent) in this project's style."""
    out = []
    for line in body:
        stripped = line.strip()
        indent = len(line) - len(line.lstrip(' '))
        text = ' ' * (indent * 2) + stripped if stripped else ''
        if stripped == '{' and out and out[-1].strip():
            out[-1] = out[-1].rstrip() + ' {'
            continue
        if stripped.startswith('else') and out and out[-1].strip() == '}':
            out[-1] = out[-1].rstrip() + ' ' + stripped
            continue
        text = re.sub(r'\((\w[\w\s]*?\*+)\)(?=[\w(&*])', r'(\1) ', text)
        text = text.replace('((void *) 0)', 'NULL')
        out.append(text)
    return out


def new_helpers(text, base_words):
    """Definitions in a permuter output that base.c does not have, as source text."""
    out = []
    lines = text.splitlines()
    for name in screen.definitions(text):
        if name in base_words:
            continue
        i = next(n for n, l in enumerate(lines) if screen.DEF_RE.match(l) and re.search(r'\b' + name + r'\s*\(', l))
        k = i + 1
        while lines[k] != '}':
            k += 1
        sig = lines[i].strip()
        body = house_style(lines[i + 2:k] if lines[i + 1].strip() == '{' else lines[i + 1:k])
        out.append((name, sig + ' {\n' + '\n'.join(body) + '\n}\n\n'))
    return out


def splice(path, func, sig_body, helpers):
    """Put a candidate's body for `func` (and its new helpers) into `path`."""
    text = open(path).read()
    span = source_minimize.function_span(text, func)
    head = text[span[0]:text.index('\n', span[0]) + 1]
    body = '\n'.join(house_style(sig_body[1])) + '\n'
    text = text[:span[0]] + head + body + '}\n' + text[span[1]:]
    if helpers:
        # Before the function's doc comment, if it has one.
        at = span[0]
        before = text[:at]
        doc = before.rfind('/**')
        if doc != -1 and before[doc:].count('*/') == 1 and before.rstrip().endswith('*/'):
            at = doc
        text = text[:at] + ''.join(h for _, h in helpers) + text[at:]
    open(path, 'w').write(text)


def drop_unused_helpers(path, func, helpers):
    text = open(path).read()
    kept = []
    for name, src in helpers:
        span = source_minimize.function_span(text, func)
        body = text[span[0]:span[1]]
        if re.search(r'\b' + re.escape(name) + r'\s*\(', body):
            kept.append(name)
        else:
            text = text.replace(src, '', 1)
    open(path, 'w').write(text)
    return kept


SUSPECT = [
    (r'\bnew_var\w*|\binline_fn\w*|\barg\d+\b', 'permuter name'),
    (r'\{\s*\}', 'empty block'),
    (r'\bif\s*\(\s*1\s*\)', 'if (1)'),
    (r'(?<![\w.>])([A-Za-z_][\w.\->\[\]]*)\s*=\s*\1\s*;', 'self-assignment'),
    (r'&\s*0x[Ff]{8}(?:[Ff]{8})?[uUlL]*\b', 'no-op mask'),
    (r'\(f32\)\s*-?\d+\.\d*f\b', 'cast float literal'),
    (r'(?<![\w.>&*])(!?[A-Za-z_][\w.\->\[\]]*)\)*\s*(?:&&|\|\|)\s*\(*\1\)*\s*(?:\)|&&|\|\|)', 'repeated condition'),
    # The same statement twice in a row (blank lines aside), e.g. a call repeated.
    (r'(?m)^[ \t]*(\S[^\n]*;)[ \t]*\n(?:[ \t]*\n)*[ \t]*\1[ \t]*$', 'repeated statement'),
]


def has_comma_expression(line):
    """A comma operator: a comma inside brackets, an if/while/switch condition
    or plain parentheses. Commas between call arguments and in a for header
    are not comma operators."""
    stack = []
    for i, ch in enumerate(line):
        if ch in '([':
            before = line[:i].rstrip()
            word = re.search(r'(\w+)$', before)
            if ch == '[':
                stack.append('index')
            elif word and word.group(1) == 'for':
                stack.append('for')
            elif word and word.group(1) not in ('if', 'while', 'switch', 'return', 'sizeof'):
                stack.append('call')
            elif before.endswith((')', ']')) and not word:
                stack.append('call')
            else:
                stack.append('group')
        elif ch in ')]':
            if stack:
                stack.pop()
        elif ch == ',' and stack and stack[-1] in ('index', 'group'):
            return True
        elif ch == ',' and not stack and not DECL_RE.match(line):
            return True
    return False


# `T name...`, `T *name...`: a declaration, whose commas separate declarators.
DECL_RE = re.compile(r'^\s*(?:(?:static|const|volatile|register|unsigned|signed|struct|union|enum)\s+)*'
                     r'[A-Za-z_]\w*[\s\*]+[A-Za-z_]\w*\s*(?:\[[^\]]*\]\s*)*(?:=|,|;)')


def suspects(old_text, new_text, helpers):
    """What a person should look at in the final change. A pattern counts
    when the new text has more matches of it than the old one (patterns may
    span lines: an empty block is often `{` and `}` on two lines); comma
    operators are looked for on the added lines."""
    found = ['new helper ' + h for h in helpers]
    for pat, what in SUSPECT:
        if len(re.findall(pat, new_text)) > len(re.findall(pat, old_text)) and what not in found:
            found.append(what)
    # The permuter's preprocessing drops `#ifdef`/`#endif` lines, and a splice
    # can carry that loss into the source (asm blocks lose their guards).
    directive = r'(?m)^[ \t]*#'
    if len(re.findall(directive, new_text)) < len(re.findall(directive, old_text)):
        found.append('preprocessor line removed')
    added = [l[2:] for l in difflib.ndiff(old_text.splitlines(), new_text.splitlines()) if l.startswith('+ ')]
    if any(has_comma_expression(line) for line in added):
        found.append('comma expression')
    return found


def log_path(queue):
    return os.path.join(ROOT, 'handoffs', 'autorun', os.path.splitext(os.path.basename(queue))[0] + '.log.md')


def logged_functions(queue):
    """Functions with a real outcome in the queue's log, from this machine or
    another one running the same queue (each pulls before every function).
    A failure that says nothing about the function (unfaithful, error) does
    not count: the other machine may well manage it."""
    path = log_path(queue)
    if not os.path.exists(path):
        return set()
    rows = re.findall(r'^\|[^|]*\|\s*(\w+)\s*\|\s*([\w-]+)', open(path, encoding='utf-8').read(), re.M)
    return {func for func, status in rows if status in ('landed', 'review', 'no-win', 'matched')}


def log(queue, line):
    path = log_path(queue)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    new = not os.path.exists(path)
    with open(path, 'a') as f:
        if new:
            f.write('| Date | Function | Result |\n|---|---|---|\n')
        f.write(f'| {datetime.date.today()} | {line[0]} | {line[1]} |\n')
    print(f'{line[0]}: {line[1]}', flush=True)
    return os.path.relpath(path, ROOT)


def commit_and_push(paths, message, push):
    git('add', '--', *paths)
    if not git('diff', '--cached', '--name-only').strip():
        return
    git('commit', '-q', '-m', message)
    if not push:
        return
    for _ in range(4):
        if run(['git', 'pull', '-q', '--rebase', '--autostash', 'origin', 'main']).returncode:
            run(['git', 'rebase', '--abort'])
            raise RuntimeError('rebase onto origin/main failed; resolve by hand')
        if run(['git', 'push', '-q', 'origin', 'HEAD:main']).returncode == 0:
            return
    raise RuntimeError('push failed four times')


def process(func, args, state):
    unit = unit_of(func)
    if unit is None:
        return 'not-found', 'not in report.json'
    path = os.path.join(ROOT, 'src', unit + '.c')
    rel = os.path.relpath(path, ROOT)
    run(['ninja', f'build/GKREB2/src/{unit}.o'])
    before = rawdiff(unit, func)
    if before == 0:
        return 'matched', 'already matches'
    if before is None:
        return 'not-found', 'rawdiff failed'
    work = os.path.join(AUTO_WORK, func)
    if is_live(work):
        return 'busy', 'a live permuter run holds this directory'
    # Outputs left by a run that was killed: judge them before starting over.
    if outputs_of(work):
        status, detail = judge(func, unit, work, before)
        if status in ('landed', 'review') or args.reuse_outputs:
            return status, detail + ' (from the outputs of an earlier run)'
    if os.path.isdir(work) and not os.path.exists(os.path.join(work, 'base_score.txt')) and not outputs_of(work):
        # Someone else's scaffold (perhaps hand-fixed), not yet run: leave it.
        return 'busy', f'{os.path.relpath(work, ROOT)} holds a scaffold this tool did not make; left alone'
    base_score, err = build_scaffold(func, unit, work)
    if err:
        return 'unfaithful', err
    open(os.path.join(work, 'base_score.txt'), 'w').write(str(base_score))
    run([sys.executable, 'tools/permuter_run.py', work, '-j', str(args.j), '--best-only',
         '--stall-timeout', str(args.stall), '--max-iterations', str(args.iterations)], capture_output=False,
        stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    return judge(func, unit, work, before)


def is_live(work):
    """Whether a live permuter_run.py holds `work` (its .permuter.lock)."""
    from permuter_run import _pid_alive, LOCK_NAME
    lock = os.path.join(work, LOCK_NAME)
    try:
        pid = int(open(lock).read().strip())
    except (OSError, ValueError):
        return False
    return _pid_alive(pid)


def outputs_of(work):
    """(score, dir) of every output in `work`, best first; at or below the base
    score when the scaffold recorded one."""
    limit = None
    try:
        limit = int(open(os.path.join(work, 'base_score.txt')).read())
    except (OSError, ValueError):
        pass
    outputs = []
    for d in glob.glob(os.path.join(work, 'output-*')):
        m = re.match(r'output-(\d+)-\d+$', os.path.basename(d))
        if m and os.path.exists(os.path.join(d, 'source.c')) and (limit is None or int(m.group(1)) <= limit):
            outputs.append((int(m.group(1)), d))
    return sorted(outputs)


def inline_helpers(text, func):
    """The static inline functions defined in `text` that `func` calls,
    directly or through each other. Patch 0007 lets the permuter mutate them,
    since their bodies are compiled into `func`. Helpers from headers are left
    out: changing one would change other units too."""
    defs = {}
    for m in re.finditer(r'^static\s+inline\b[^\n;{]*?\b(\w+)\s*\([^;{]*\)\s*\{\n', text, re.M):
        span = source_minimize.function_span(text, m.group(1))
        if span:
            defs[m.group(1)] = text[span[0]:span[1]]
    span = source_minimize.function_span(text, func)
    todo, found = [text[span[0]:span[1]]], []
    while todo:
        body = todo.pop()
        for name, src in defs.items():
            if name != func and name not in found and re.search(r'\b' + re.escape(name) + r'\s*\(', body):
                found.append(name)
                todo.append(src)
    return found


def settings_helpers(work):
    try:
        text = open(os.path.join(work, 'settings.toml')).read()
    except OSError:
        return []
    m = re.search(r'^also_randomize\s*=\s*\[(.*?)\]', text, re.M | re.S)
    return re.findall(r'"([^"]+)"', m.group(1)) if m else []


def unit_functions(rest):
    return list(source_minimize.counts(rest)[0])


def changed_functions(before_obj, obj, names):
    """The functions among `names` whose bytes differ between two objects."""
    out = []
    for name in names:
        r = run([sys.executable, 'tools/elfutil.py', 'rawdiff', before_obj, obj, name]).stdout
        if 'IDENTICAL' not in (r.splitlines() or [''])[0]:
            out.append(name)
    return out


def judge(func, unit, work, before):
    """Splice, minimize and classify the outputs in `work`."""
    path = os.path.join(ROOT, 'src', unit + '.c')
    rel = os.path.relpath(path, ROOT)
    outputs = outputs_of(work)
    if not outputs:
        return 'no-win', f'rawdiff {before}; no output at or below the base score'
    flags = dict(screen.screen(work, func)) if os.path.exists(os.path.join(work, 'base.c')) else {}
    base_text = open(path).read()
    obj = f'build/GKREB2/src/{unit}.o'
    retail = f'build/GKREB2/obj/{unit}.o'
    os.makedirs(os.path.join(ROOT, 'build', 'permuter_autorun'), exist_ok=True)
    shutil.copy(os.path.join(ROOT, obj), os.path.join(ROOT, 'build', 'permuter_autorun', 'before.o'))
    before_obj = os.path.join(ROOT, 'build', 'permuter_autorun', 'before.o')
    rest0 = source_minimize.measure(path, func)[1]
    names = [func] + unit_functions(rest0)
    equiv_cache = {}

    def was_equiv(name):
        if name not in equiv_cache:
            equiv_cache[name] = proven(retail, before_obj, name)
        return equiv_cache[name]

    def loses_equivalence(changed):
        return [n for n in changed if was_equiv(n) and not proven(retail, obj, n)]

    # Names the scaffold already had; anything else a candidate defines is a
    # new helper. Without the scaffold's sources (a wreck), names every
    # output defines are taken as the scaffold's.
    refs = [os.path.join(work, n) for n in ('debug_source.c', 'base.c') if os.path.exists(os.path.join(work, n))]
    ref_text = open(refs[0], errors='replace').read() if refs else ''
    if refs:
        base_words = set(re.findall(r'[A-Za-z_]\w*', ref_text))
    else:
        common = None
        for _, d in outputs:
            defs = set(screen.definitions(open(os.path.join(d, 'source.c'), errors='replace').read()))
            common = defs if common is None else common & defs
        base_words = (common or set()) | set(re.findall(r'[A-Za-z_]\w*', base_text))
    inlined = [h for h in settings_helpers(work) if source_minimize.function_span(base_text, h)]

    def body_of(text, name):
        got = candidate_function(text, name)
        return re.sub(r'\s+', '', '\n'.join(got[1])) if got else None

    best = None
    for score, d in outputs[:MAX_CANDIDATES]:
        name = os.path.relpath(os.path.join(d, 'source.c'), work)
        bad = [f for f in flags.get(name, []) if not f.startswith(screen.NOTES)]
        if bad:
            continue
        text = open(os.path.join(d, 'source.c')).read()
        cand = candidate_function(text, func)
        if not cand:
            continue
        helpers = new_helpers(text, base_words)
        open(path, 'w').write(base_text)
        splice(path, func, cand, helpers)
        # Helpers the permuter changed (patch 0007) go in too.
        touched = [h for h in inlined
                   if candidate_function(text, h) and (not ref_text or body_of(text, h) != body_of(ref_text, h))]
        for h in touched:
            splice(path, h, candidate_function(text, h), [])
        res = source_minimize.measure(path, func)
        if not res:
            continue
        # Equivalence to retail is worth more than any rawdiff gain: for a
        # function that is not equivalent yet, a candidate that makes it
        # equivalent wins over every one that does not, at any rawdiff.
        reaches = not was_equiv(func) and proven(retail, obj, func)
        if not (reaches or res[0] < before):
            continue
        if best is not None and (not reaches, res[0]) >= (not best[5], best[0]):
            continue
        if not (source_minimize.not_worse(res[1], rest0) if touched else res[1] == rest0):
            continue
        if loses_equivalence(changed_functions(before_obj, obj, names)):
            continue
        best = (res[0], os.path.basename(d), open(path).read(), helpers, touched, reaches)
    open(path, 'w').write(base_text)
    if best is None:
        source_minimize.measure(path, func)
        return 'no-win', (f'rawdiff {before}; {len(outputs)} output(s) at or below base, none lowers rawdiff'
                          + (' and keeps equivalence' if was_equiv(func) else ' or makes it equivalent'))

    count, out_name, spliced, helpers, touched, reaches = best
    open(path, 'w').write(spliced)
    kept = []
    for h in touched + [func]:
        result = source_minimize.minimize(path, func, base_text, edit_func=h, relaxed=bool(touched))
        if result is None:
            open(path, 'w').write(base_text)
            source_minimize.measure(path, func)
            return 'no-win', f'{out_name} stopped building during minimization'
        after, k = result
        kept += k
    remaining = drop_unused_helpers(path, func, helpers)
    words = set()
    for olds, news in kept:
        for line in olds + news:
            words |= set(re.findall(r'[A-Za-z_]\w*', line))
    # Dead stores and unused declarations the candidate leaves behind, in the
    # function and in every helper it changed (a declaration and its only
    # store must go together, which the hunk-by-hunk minimizer cannot do).
    for h in [func] + [t for t in touched if t != func]:
        span = source_minimize.function_span(open(path).read(), h)
        if not span:
            continue
        body_text = open(path).read()[span[0]:span[1]]
        local_names = [n for n in words if re.search(r'^\s+[\w\s\*]+\b' + re.escape(n) + r'\s*[;=\[]', body_text, re.M)]
        source_minimize.drop_dead_lines(path, func, local_names, edit_func=h)
    res = source_minimize.measure(path, func)
    if not res or res[0] != after or not (source_minimize.not_worse(res[1], rest0) if touched else res[1] == rest0):
        open(path, 'w').write(base_text)
        source_minimize.measure(path, func)
        return 'no-win', f'{out_name}: the result changed during cleanup'
    if reaches and not proven(retail, obj, func):
        # Minimizing scores rawdiff only and undid something equivalence
        # needs: keep the whole candidate instead.
        open(path, 'w').write(spliced)
        res = source_minimize.measure(path, func)
        after = res[0]
        remaining = helpers

    # Safe when every function whose bytes changed is proven: still
    # equivalent to retail if it was, otherwise equivalent to our previous
    # compile (only register allocation moved).
    changed = changed_functions(before_obj, obj, names)
    problems = []
    now_equiv = []
    for n in changed:
        if was_equiv(n):
            if not proven(retail, obj, n):
                problems.append(f'{n} loses equivalence to retail')
        elif proven(retail, obj, n):
            now_equiv.append(n)  # proven to behave like retail: safe
        elif not proven(before_obj, obj, n):
            problems.append(f'{n} changes its instruction stream')
    safe = not problems
    others = [n for n in changed if n != func]
    if func in now_equiv:
        why = 'now matches retail' if after == 0 else 'now equivalent to retail'
    else:
        why = 'still equivalent to retail' if was_equiv(func) else 'register allocation only'
    if not safe:
        why = '; '.join(problems)
    if [n for n in now_equiv if n != func]:
        why += f'; {", ".join(n for n in now_equiv if n != func)} now equivalent to retail'
    if others:
        why += f'; also changes {", ".join(others)} (none gets worse)'
    issues = suspects(base_text, open(path).read(), remaining)
    summary = f'{before} -> {after} ({out_name}' + (f', via {", ".join(touched)}' if touched else '') + f'; {why})'

    if safe and not issues:
        # The report must be rebuilt from the landed source first: judging
        # compiled other candidates, and update_match_note reads its fuzzy
        # percent from report.json (the raw diffs it measures itself).
        run(['ninja', 'build/GKREB2/report.json'])
        for n in [func] + others:
            run([sys.executable, 'tools/update_match_note.py', n])
        if run(['ninja']).returncode or run(['ninja', 'build/GKREB2/ok']).returncode:
            open(path, 'w').write(base_text)
            source_minimize.measure(path, func)
            return 'no-win', summary + '; the full build or the main.dol check failed'
        run([sys.executable, 'tools/sync_match_percentages.py', '--apply'])
        return 'landed', summary
    os.makedirs(REVIEW_DIR, exist_ok=True)
    patch = run(['git', 'diff', '--', rel]).stdout
    if not patch:
        # The candidate is the committed source: someone landed the same
        # change while the run was going.
        open(path, 'w').write(base_text)
        source_minimize.measure(path, func)
        return 'no-win', summary + '; already in the committed source'
    reasons = problems + issues
    header = (f'# {func} ({unit}): rawdiff {before} -> {after}, from {out_name}'
              + (' (NOW EQUIVALENT TO RETAIL)' if func in now_equiv else '') + '\n'
              f'# Needs review: {"; ".join(reasons)}\n'
              f'# Apply with: git apply handoffs/autorun/review/{func}.patch\n')
    open(os.path.join(REVIEW_DIR, func + '.patch'), 'w').write(header + patch)
    open(path, 'w').write(base_text)
    source_minimize.measure(path, func)
    return 'review', summary + '; needs review: ' + '; '.join(reasons)


def preflight():
    """Refuse to run on a machine whose compiler output differs from the
    others: every measurement would be wrong. main.dol must build
    byte-identical, and every function must compile to what its @note Match
    line records."""
    # The local permuter patches (--max-iterations, also_randomize, ...) must
    # be in this machine's tools/permuter; applying them is idempotent.
    r = run([sys.executable, 'tools/apply_permuter_patches.py'])
    if r.returncode:
        sys.exit('preflight: tools/apply_permuter_patches.py failed:\n' + (r.stdout + r.stderr)[-1500:])
    if run(['ninja']).returncode or run(['ninja', 'build/GKREB2/ok']).returncode:
        sys.exit('preflight: the build or the main.dol check fails on this machine; not running')
    out = run([sys.executable, 'tools/sync_match_percentages.py']).stdout
    if 'No stale or missing @note Match claims found' not in out:
        sys.exit('preflight: this machine compiles some functions differently from what their '
                 '@note Match lines record, so its measurements cannot be trusted; not running.\n'
                 + '\n'.join(out.strip().splitlines()[-15:]))


def cmd_run(args):
    if not args.dry_run:
        preflight()
    state = load_state()
    queue = [l.split('#')[0].strip() for l in open(args.queue)]
    queue = [q for q in queue if q]
    if args.shard:
        k, n = map(int, args.shard.split('/'))
        queue = queue[k - 1::n]
    if args.reverse:
        queue.reverse()
    qname = os.path.basename(args.queue)
    for func in queue:
        # Finished on this machine for this queue. A function another queue
        # finished (an older entry without a queue name included) runs again.
        if state.get(func, {}).get('status') in DONE and state[func].get('queue') == qname:
            continue
        if git('status', '--porcelain', '--untracked-files=no', '--', 'src', 'include').strip():
            sys.exit('src/ or include/ has uncommitted changes; commit or stash them first')
        if args.push and not args.dry_run and run(['git', 'pull', '-q', '--rebase', '--autostash', 'origin', 'main']).returncode:
            run(['git', 'rebase', '--abort'])
            sys.exit('git pull failed')
        if func in logged_functions(args.queue):
            # Another machine on the same queue (one runs it bottom to top
            # with --reverse) got here first.
            continue
        run(['ninja', 'build/GKREB2/report.json'])
        print(f'== {func} {datetime.datetime.now():%H:%M}', flush=True)
        try:
            status, detail = process(func, args, state)
        except Exception as e:  # keep the queue moving; the log says what broke
            git('checkout', '--', 'src', check=False)
            status, detail = 'error', f'{type(e).__name__}: {e}'
        if status == 'busy':
            print(f'{func}: {detail}; skipped', flush=True)
            continue
        if not args.dry_run:
            state[func] = {'status': status, 'detail': detail, 'queue': qname,
                           'at': datetime.datetime.now().isoformat(timespec='seconds'), 'host': socket.gethostname()}
            save_state(state)
        record(func, status, detail, args, args.queue, os.path.join(AUTO_WORK, func))
    print('queue finished', flush=True)


UNJUDGED = 'tools/permuter_wreckage_unjudged'


def error_help(func, work):
    work = os.path.relpath(work, ROOT)
    return (f'\n!! {func}: judging its outputs failed, so they are kept in {work}.\n'
            f'!! Fix the cause (the message above says what broke) and rerun\n'
            f'!!     python tools/permuter_autorun.py scavenge {func}\n'
            f'!! If it cannot be fixed, move the directory out of the way so it stops failing:\n'
            f'!!     python tools/permuter_autorun.py set-aside {func}\n'
            f'!! That moves it to {UNJUDGED}/, which this tool never judges or deletes.\n')


def cmd_set_aside(args):
    found = [os.path.join(r, args.func) for r in WORK_ROOTS if os.path.isdir(os.path.join(r, args.func))]
    if not found:
        sys.exit(f'{args.func} has no work dir in {" or ".join(os.path.relpath(r, ROOT) for r in WORK_ROOTS)}')
    src = found[0]
    if is_live(src):
        sys.exit(f'a live permuter run holds {src}')
    dest_root = os.path.join(ROOT, UNJUDGED)
    os.makedirs(dest_root, exist_ok=True)
    dest = os.path.join(dest_root, args.func)
    n = 1
    while os.path.exists(dest):
        n += 1
        dest = os.path.join(dest_root, f'{args.func}.{n}')
    shutil.move(src, dest)
    print(f'moved {os.path.relpath(src, ROOT)} to {os.path.relpath(dest, ROOT)}')


def record(func, status, detail, args, logname, work):
    """Log an outcome, commit and push it, and clear the judged work dir."""
    if args.dry_run:
        print(f'{func}: {status}: {detail}', flush=True)
        if status == 'error':
            print(error_help(func, work), flush=True)
        print(run(['git', 'diff', '--', 'src', 'include']).stdout)
        git('checkout', '--', 'src', 'include', check=False)
        return
    logfile = log(logname, (func, f'{status}: {detail}'))
    paths = [logfile]
    if status == 'landed':
        paths += ['src', 'include']
    if status == 'review':
        paths.append(os.path.relpath(os.path.join(REVIEW_DIR, func + '.patch'), ROOT))
    # judge() puts the function's own '; now equivalent to retail' right
    # after the output name (other functions' come as '; F now ...').
    equiv = ', now equivalent' if '; now equivalent to retail' in detail else ''
    title = {'landed': f'Autorun: {func} rawdiff {detail.split(" (")[0]}{equiv}',
             'review': f'Autorun: {func} needs review{equiv}'}.get(status, f'Autorun: {func} {status}')
    try:
        commit_and_push(paths, f'{title}\n\n{detail}\n', args.push)
    except RuntimeError as e:
        sys.exit(str(e))
    # An error means the outputs were not judged: keep them for the next try.
    # An error before there were any (while building the scaffold) leaves
    # nothing worth keeping, and a half-built scaffold would block the retry.
    if status == 'error' and outputs_of(work):
        print(error_help(func, work), flush=True)
    elif not args.keep:
        shutil.rmtree(work, ignore_errors=True)


def cmd_scavenge(args):
    """Judge the outputs that killed or abandoned runs left in
    tools/permuter_work, and land or queue for review what they found."""
    if not args.dry_run:
        preflight()
    dirs = sorted(d for r in WORK_ROOTS for d in glob.glob(os.path.join(r, '*', '')))
    if args.functions:
        dirs = [d for d in dirs if os.path.basename(os.path.dirname(d)) in args.functions]
    run(['ninja', 'build/GKREB2/report.json'])
    for d in dirs:
        func = os.path.basename(os.path.dirname(d))
        if not outputs_of(d):
            continue
        if is_live(d):
            print(f'{func}: a live permuter run holds it; skipped', flush=True)
            continue
        if git('status', '--porcelain', '--untracked-files=no', '--', 'src', 'include').strip():
            sys.exit('src/ or include/ has uncommitted changes; commit or stash them first')
        if args.push and not args.dry_run and run(['git', 'pull', '-q', '--rebase', '--autostash', 'origin', 'main']).returncode:
            run(['git', 'rebase', '--abort'])
            sys.exit('git pull failed')
        unit = unit_of(func)
        if unit is None:
            print(f'{func}: not in report.json; skipped', flush=True)
            continue
        run(['ninja', f'build/GKREB2/src/{unit}.o'])
        before = rawdiff(unit, func)
        print(f'== {func} {datetime.datetime.now():%H:%M} ({len(outputs_of(d))} outputs)', flush=True)
        if before == 0:
            status, detail = 'matched', 'already matches'
        else:
            try:
                status, detail = judge(func, unit, d, before)
            except Exception as e:
                git('checkout', '--', 'src', check=False)
                status, detail = 'error', f'{type(e).__name__}: {e}'
        if status == 'matched':
            print(f'{func}: already matches; nothing to scavenge', flush=True)
            if not args.keep and not args.dry_run:
                shutil.rmtree(d, ignore_errors=True)
            continue
        record(func, status, detail + ' (scavenged)', args, 'scavenge', d)
    print('scavenge finished', flush=True)


def cmd_prepare(args):
    """Check which functions scaffold faithfully and write them to a queue,
    most bytes first. A weak model then only has to run the queue."""
    rep = json.load(open(os.path.join(ROOT, 'build/GKREB2/report.json')))
    funcs = []
    for u in rep['units']:
        name = u['name'][len('main/'):]
        if not name.startswith(args.prefix):
            continue
        for f in u.get('functions', []):
            if f.get('fuzzy_match_percent', 0) < 100:
                funcs.append((int(f.get('size', 0)), f['name'], name))
    if args.functions:
        wanted = set(args.functions)
        funcs = [f for f in funcs if f[1] in wanted]
    funcs.sort(reverse=True)
    good, bad = [], []
    for size, func, unit in funcs:
        # A scratch dir of its own: tools/permuter_work may hold a killed
        # run's outputs, which only `scavenge` or `run` may judge and clear.
        work = os.path.join(ROOT, 'build', 'permuter_autorun', 'prepare', func)
        base_score, err = build_scaffold(func, unit, work)
        shutil.rmtree(work, ignore_errors=True)
        before = rawdiff(unit, func)
        if err:
            bad.append(f'# {func} ({unit}): {err}')
            print(f'{func}: {err}', flush=True)
        else:
            good.append(f'{func}  # {unit}, {size} bytes, rawdiff {before}, base score {base_score}')
            print(f'{func}: faithful (base {base_score}, rawdiff {before})', flush=True)
    with open(args.out, 'w') as f:
        f.write('# Written by `permuter_autorun.py prepare`. One function per line; the\n'
                '# runner takes them in order. Unfaithful scaffolds are listed at the end,\n'
                '# commented out, with the reason.\n')
        f.write('\n'.join(good) + '\n\n' + '\n'.join(bad) + '\n')
    print(f'{len(good)} faithful, {len(bad)} not; wrote {args.out}')


def cmd_accept(args):
    """Land a review patch after a reviewer has read it."""
    patch = os.path.join(REVIEW_DIR, args.func + '.patch')
    if not os.path.exists(patch):
        sys.exit(f'no review patch for {args.func}')
    run(['git', 'pull', '-q', '--rebase', '--autostash', 'origin', 'main'])
    unit = unit_of(args.func)
    before = rawdiff(unit, args.func)
    r = run(['git', 'apply', patch])
    if r.returncode:
        sys.exit(f'the patch no longer applies (the source changed since): {r.stderr.strip()}')
    run(['ninja', f'build/GKREB2/src/{unit}.o'])
    after = rawdiff(unit, args.func)
    if after is None or before is None or after >= before:
        git('checkout', '--', 'src', 'include', check=False)
        sys.exit(f'rawdiff {before} -> {after}: no longer an improvement; nothing landed')
    run(['ninja', 'build/GKREB2/report.json'])
    run([sys.executable, 'tools/update_match_note.py', args.func])
    if run(['ninja']).returncode or run(['ninja', 'build/GKREB2/ok']).returncode:
        git('checkout', '--', 'src', 'include', check=False)
        sys.exit('the full build or the main.dol check failed; nothing landed')
    run([sys.executable, 'tools/sync_match_percentages.py', '--apply'])
    os.remove(patch)
    commit_and_push(['src', 'include', os.path.relpath(patch, ROOT)],
                    f'{args.func}: rawdiff {before} -> {after} (reviewed autorun patch)\n', True)
    print(f'landed {args.func}: rawdiff {before} -> {after}')


def cmd_reject(args):
    patch = os.path.join(REVIEW_DIR, args.func + '.patch')
    os.remove(patch)
    commit_and_push([os.path.relpath(patch, ROOT)], f'Autorun: reject the {args.func} review patch\n', True)


def cmd_status(args):
    state = load_state()
    for func, s in sorted(state.items(), key=lambda kv: kv[1].get('at', '')):
        print(f'{s.get("at", "?")}  {s["status"]:<10} {func}: {s.get("detail", "")}')


def cmd_list_review(args):
    for p in sorted(glob.glob(os.path.join(REVIEW_DIR, '*.patch'))):
        print(open(p).readline().strip('# \n'))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--queue', required=True)
    r.add_argument('-j', type=int, default=max(1, (os.cpu_count() or 2) - 1))
    r.add_argument('--iterations', type=int, default=20000)
    r.add_argument('--stall', type=int, default=1800, help='seconds without a new output before a run stops')
    r.add_argument('--no-push', dest='push', action='store_false', help='commit locally only')
    r.add_argument('--shard', help='K/N: take every Nth queue entry starting at the Kth, to split one queue '
                   'between N machines')
    r.add_argument('--reverse', action='store_true',
                   help='take the queue bottom to top, for a second machine on the same queue; each machine '
                   'skips functions the other has already logged')
    r.add_argument('--reuse-outputs', action='store_true',
                   help='judge the outputs already in tools/permuter_work/<Func> instead of running again')
    r.add_argument('--keep', action='store_true', help='keep each work dir after judging it')
    r.add_argument('--dry-run', action='store_true',
                   help='do everything but commit: print the landing diff and restore the source')
    p = sub.add_parser('prepare')
    p.add_argument('--out', required=True)
    p.add_argument('--prefix', default='game/', help='only units whose name starts with this')
    p.add_argument('functions', nargs='*', help='only these functions (default: every non-matching one)')
    sc = sub.add_parser('scavenge', help='judge the outputs of killed or abandoned runs (tools/permuter_autorun_work and tools/permuter_work)')
    sc.add_argument('functions', nargs='*', help='only these work dirs (default: all)')
    sc.add_argument('--no-push', dest='push', action='store_false')
    sc.add_argument('--dry-run', action='store_true')
    sc.add_argument('--keep', action='store_true', help='keep each work dir after judging it')
    a = sub.add_parser('set-aside', help=f'move a work dir whose judging keeps failing to {UNJUDGED}')
    a.add_argument('func')
    a = sub.add_parser('accept', help='land a review patch')
    a.add_argument('func')
    a = sub.add_parser('reject', help='delete a review patch')
    a.add_argument('func')
    sub.add_parser('status')
    sub.add_parser('list-review')
    args = ap.parse_args()
    {'run': cmd_run, 'prepare': cmd_prepare, 'scavenge': cmd_scavenge, 'set-aside': cmd_set_aside, 'accept': cmd_accept, 'reject': cmd_reject, 'status': cmd_status,
     'list-review': cmd_list_review}[args.cmd](args)


if __name__ == '__main__':
    main()
