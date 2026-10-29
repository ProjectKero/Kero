"""Find locals that may be read uninitialized, using the host gcc's flow
analysis. MWCC's own `-w all` warning is narrower; tools/scan_warnings.py
runs it and clang's checks.

python tools/scan_uninitialized.py

Compiles every src/game file (sweep_data skipped) with gcc -O2
-Wuninitialized -Wmaybe-uninitialized and prints the warnings from game
code. MWCC-only code (asm blocks, FastSqrt's register helpers) shows up as
false positives, and some reads really are uninitialized in retail
(documented where they occur). A real hit looks like ComputeVibrationWaveformEntry3:
retail's result shared the register of a constant loaded at entry, so the
variable was initialized."""
import concurrent.futures as cf
import glob
import subprocess

files = [p for p in glob.glob('src/game/**/*.c', recursive=True) if 'sweep_data' not in p]


def run(p):
    r = subprocess.run(['gcc', '-O2', '-c', '-Wuninitialized', '-Wmaybe-uninitialized', '-Iinclude',
                        '-Ibuild/GKREB2/include', '-DNDEBUG=1', '-std=gnu89', '-o', 'NUL', p],
                       capture_output=True, text=True)
    return p, [l for l in r.stderr.splitlines() if 'uninitialized' in l and 'FastSqrt.h' not in l], r.returncode != 0


results = list(cf.ThreadPoolExecutor(16).map(run, files))
for line in sorted(set(l for _, ws, _ in results for l in ws)):
    print(line)
print('%d files, %d did not compile under gcc' % (len(files), sum(1 for *_, e in results if e)))
