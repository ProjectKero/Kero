# Setting up a second Windows machine to grind searches

This sets up a machine that can build the project and run the unattended
searches (`tools/oracle/construct_survey.py`, `tools/shape_search.py`,
`tools/oracle/sweep_queue.py`). It does not need Claude; everything below is
plain scripts. Budget about an hour, most of it compiling Rust.

Steps 1 to 4 come from this repo's and `mwcc-tools`' own docs and from the
machine that already runs them. Nobody has yet followed them on a clean machine,
so expect to fix a detail or two and write it back here.

## 1. Install the tools

Run in an elevated PowerShell. Restart the shell afterwards so `PATH` updates.

```powershell
winget install --id Git.Git -e
winget install --id Python.Python.3.12 -e
winget install --id Ninja-build.Ninja -e
winget install --id Rustlang.Rustup -e
winget install --id Microsoft.VisualStudio.2022.BuildTools -e --override "--add Microsoft.VisualStudio.Workload.VCTools --includeRecommended --passive"
wsl --install -d Ubuntu          # needs a reboot; then: wsl sudo apt install -y unshield
```

- **Visual Studio Build Tools (C++ workload):** Rust on Windows links with
  MSVC, and `mwcc-tools` also compiles a bundled C decoder. Without it,
  `cargo build` fails at the link step.
- **WSL + `unshield`:** only the oracle build needs it, to unpack the
  CodeWarrior Pro 5.3 updater it downloads.
- **Python:** check `python --version` prints 3.12, then install the one package
  the tools need: `python -m pip install capstone` (used by `elfutil.py` and
  `shape_search.py`). Only `tools/shape_sheet.py` also wants `numpy` and
  `pillow`, and the searches do not use it.
- **Git credentials:** if this machine will push results, sign in to GitHub
  (for example `gh auth login` after `winget install GitHub.cli`).

## 2. Clone and build the project

```powershell
cd C:\Dev
git clone https://github.com/ProjectKero/Kero.git
```

Put the game's files in `C:\Dev\Kero\orig\GKREB2` yourself. They are not in the
repo. Copy them from the first machine so the layout is identical:
`GKRE01.iso`, `sys\` and `files\`.

```powershell
cd C:\Dev\Kero
python configure.py
ninja
```

The first `ninja` downloads the compilers and tools, builds `dtk` from the
pinned fork (`configure.py`, `dtk_git_repo`) with cargo, splits the DOL, builds
everything, and checks the DOL against `config\GKREB2\build.sha1`. It ends with
the progress table. `main.dol: OK` means the machine builds the game
byte-identically. Do not go on until it does.

## 3. Build the oracle (`mwcc-tools`) with the spill-cost patch

```powershell
cd C:\Dev
git clone https://github.com/PrimeDecomp/mwcc-tools
cd mwcc-tools
git apply C:\Dev\Kero\tools\oracle\patches\mwcc-spill-cost.patch   # REQUIRED
git apply C:\Dev\Kero\tools\oracle\patches\mwcc-webs.patch         # only for merge_locals.py
cargo build --release --locked -p mwcc-tools
rustup target add i686-pc-windows-msvc --toolchain 1.96.0
target\release\mwcc-tools.exe configure --version GC_1_3_2 --oracle
ninja build/GC_1_3_2/oracle/mwcceppc.exe
```

- **Patch first, then build.** Without `mwcc-spill-cost.patch` the colouring
  replay reports hundreds of wrong registers and no search can run. The
  scripts now stop with a message if it is missing or the binary predates it.
  If `git apply` says the patch does not apply, `mwcc-tools` has moved on;
  tell the first machine, which has a working checkout, instead of editing it.
- `rustup` installs the toolchain pinned by `rust-toolchain.toml` (1.96.0) on
  first use.
- The `ninja ... oracle/mwcceppc.exe` step downloads the original compiler and
  runtime and needs `unshield` (through WSL). Its work is in
  `C:\Dev\mwcc-tools\build\GC_1_3_2`.

Point the scripts at it, permanently:

```powershell
setx MWCC_ORACLE_ROOT C:/Dev/mwcc-tools
```

Open a new shell afterwards.

## 4. Check that it works

```powershell
cd C:\Dev\Kero
python tools/oracle/construct_search.py DrawLevelPicwickMenu --class GPR --depth 1 --beam 20 --per-set 1
```

Expected: a line `DrawLevelPicwickMenu GPR: 175 nodes; wrong against retail: [...]`
followed by a `depth 1:` line. If it prints `the oracle does not report spill
costs`, the patch is missing or the binary predates it: redo step 3 (apply,
then `cargo build`). If it prints `the replay does not reproduce the compiler`
for a different reason, stop and report it.

The node counts and wrong lists change as the source changes. Both machines must
be on the same commit for results to be comparable.

## 5. Run jobs without duplicating the other machine's

Always `git pull --rebase` first. The two machines must be on the same commit.

- **Colouring searches:** each (function, class) writes one result file and
  existing files are skipped, so list different functions on each machine and
  share the output directory through git.

  ```powershell
  python tools/oracle/construct_survey.py FuncA FuncB FuncC -j 2 --depth 3 --beam 2000 --classes GPR,FPR --out handoffs/construct_search
  python tools/oracle/construct_survey.py --summary --out handoffs/construct_search
  ```

  Commit and push the result files, or copy them back by hand.
- **Lever sweeps:** `sweep_queue.py` commits and pushes each report and has
  `--reverse`, so one machine can take the queue from the end.
- **Shape search:** results live in `tools\shape_work\<Func>\`, which is not
  tracked. Run different functions on each machine, copy the directory back to
  the machine that will apply it, and check it with `tools/oracle/equiv.py`
  before applying.
- **Machine size:** each worker is a compiler process. Keep `--workers` at or
  below 10 per run, and `-j` at 2 or less on a 16 GB machine.

Search results are specifications, not source. Write the source, build it and
run `rawdiff` on the machine that owns the commit; do not commit source from a
worker.

## Common failures

| Symptom | Cause |
|---|---|
| `link.exe not found` during `cargo build` | Build Tools C++ workload missing (step 1) |
| `the oracle does not report spill costs` | Patch not applied, or binary built before it (step 3) |
| `main.dol` fails the hash check | Wrong or incomplete files in `orig\GKREB2`, or a different disc version |
| `set MWCC_ORACLE_ROOT to a built PrimeDecomp/mwcc-tools checkout` | Variable unset in this shell; open a new shell after `setx` |
| oracle `ninja` step cannot unpack the updater | `unshield` not installed in WSL |
