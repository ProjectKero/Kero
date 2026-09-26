"""The "How the build fits together" section shared by every generated
worklist (docs/retype_list.md, docs/struct_list.md, docs/param_type_list.md).
Edit it here; the generators include it verbatim."""

BUILD_PRIMER = '''## How the build fits together

Read this once; everything below depends on it.

- `orig/GKREB2/` is the retail game. Never modify it.
- `config/GKREB2/splits.txt` says which address range of the retail DOL
  each source file owns; `config/GKREB2/symbols.txt` names every symbol and
  gives its address and size. When either changes, run
  `rm build/GKREB2/config.json` so the next `ninja` re-splits.
- The split produces `build/GKREB2/obj/<path>.o`: the **retail** code and
  data for each file, cut out of the DOL. These are the targets we compare
  against. Never edit or delete them.
- `ninja all_source` compiles every `src/<path>.c` to
  `build/GKREB2/src/<path>.o`: **our** object. Compiling does not link.
- `configure.py` marks each file `Matching` or `NonMatching`. The linker
  builds `build/GKREB2/main.elf` (then `main.dol`) from our
  `build/GKREB2/src/<path>.o` for Matching files and from the retail
  `build/GKREB2/obj/<path>.o` for NonMatching ones. So an edit to a
  NonMatching file can never change the DOL; an edit to a Matching file
  changes it unless the compiled bytes are identical.
- `ninja build/GKREB2/ok` links and checks `main.dol` against
  `config/GKREB2/build.sha1`. It passes only when it prints
  `main.dol: OK`. "ninja: no work to do" is **not** a pass: the check did
  not run. So always delete the outputs first to force a fresh link and
  check: `rm -f build/GKREB2/main.elf build/GKREB2/main.dol build/GKREB2/ok`.
- `ninja build/GKREB2/report.json` compares each of our objects with its
  retail object and records per-function match percentages;
  `tools/report_diff.py` compares two reports. These percentages are
  about our objects only. For a NonMatching file they can go up or down
  while `main.dol` stays identical (the link uses the retail object) -
  that is expected, not a contradiction. The report is the only match
  measurement: never compute a match percentage by comparing bytes
  yourself, and never explain differences away as "relocations".
- Nothing under `build/` is committed. Only `src/`, `include/`,
  `config/`, `configure.py`, `tools/` and `docs/` are.
- **Always pass a timeout** on every shell command (your bash tool has no
  default and will wait forever): 900 seconds for `ninja` builds and
  `python tools/build_*_list.py`, 60 seconds for anything else. If a
  command times out, it was the wrong command - narrow it, do not retry
  it with a longer timeout.
- **Never search the whole repo.** `orig/`, `build/`, `.git/` and
  `.claude/` hold gigabytes; a recursive grep over them runs for an hour.
  Search only `src/`, `include/`, `tools/`, `config/` and `configure.py`
  (e.g. `grep -rn NAME src include`). To see how a ninja target is built,
  read `build.ninja` (`grep -n "build/GKREB2/ok" build.ninja` style
  lookups), not the tools' source.

### Compile errors

The compiler stops at the first error. Its output looks like this:

    #     103: BindTextTexture(*(s32 *) (dstRect + 8));
    #   Error:                                      ^
    #   illegal type
    #   Too many errors printed, aborting program

    User break, cancelled...
    ninja: build stopped: subcommand failed.

"User break, cancelled..." does **not** mean the operator stepped in,
and nobody cancelled your command. The compiler prints it every time it
aborts on an error; keep working on the error. The
real problem is the `Error:` line above it (line 103 here). Fix that
error and rebuild. A command that prints `FAILED:` or
`subcommand failed` failed, whatever else it prints. Never commit a file
that does not compile.

### Masks that mean u16

m2c output like `x & 0xFFFF`, `(n * 4) & 0xFFFC` or `(u16) (n * 3)` is a
value being converted to 16 bits: the destination (a parameter, local,
struct field or return value) is a `u16`. Type the destination `u16` and
write plain `n * 4`; never keep the mask. For example `GXBegin`'s vertex
count is a `u16` parameter, so it is `GXBegin(GX_QUADS, GX_VTXFMT0, n * 4)`.
Likewise `& 0xFF` / `(u8)` means a `u8`, and `extsh` / `extsb` in the
disasm mean `s16` / `s8`.

### GX drawing code

Close every `GXBegin(...)` with `GXEnd();` after its last vertex write.
`GXEnd` compiles to nothing in the release build, so it never shows up
in disasm or m2c output: you have to add it yourself.

### Adding a new source file

A new `src/<path>.c` only builds when **both** of these exist:

1. A claim in `config/GKREB2/splits.txt` giving the file's address
   ranges, placed in address order among the other claims.
2. An `Object(NonMatching, "<path>.c"),` line in `configure.py`, in the
   same library block and in the same order as its neighbors in
   splits.txt (the claims just before and after it).

`python configure.py` prints `Missing configuration for <path>.c` when
the second one is missing: that file is never compiled, never measured
and never linked. Treat that message as an error.

Then run `rm build/GKREB2/config.json`, and check each of these:
- `ninja build/GKREB2/src/<path>.o` compiles with no `FAILED:`;
- `ninja build/GKREB2/report.json` lists the file's functions with a
  percentage;
- the forced `ninja build/GKREB2/ok` prints `main.dol: OK`.

Only flip the file to `Matching` when the report shows every function at
100% and the forced `ok` check still passes with it flipped.
'''
