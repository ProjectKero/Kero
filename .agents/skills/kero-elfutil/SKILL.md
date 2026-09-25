---
name: kero-elfutil
description: Use before writing any one-off ELF/DOL/PowerPC-disassembly parsing script in the Kero decomp project - tools/elfutil.py already has raw byte/symbol inspection, disassembly, cross-reference scanning, and objdiff-wrapping helpers. Also covers its fuse/rename CLI subcommands.
---

# tools/elfutil.py (Kero decomp)

Shared ELF/DOL bit-banging helper library. **Always check here before
writing a fresh one-off ELF parser or disasm script.**

Import: `sys.path.insert(0, "tools"); from elfutil import ...`

Requires `pip install "capstone>=6.0.0a"` (e.g. `6.0.0a10`). Branch
mnemonics print in LLVM-style aliases (`bt eq,` rather than `beq`) - same
instructions, just that alias family.

## Functions

- `read_elf_sections(data)` — parse section headers from raw ELF bytes
- `get_str(data, name_off, strtab_off)` — resolve a string table entry
- `section_by_name(data, wanted)` — find a section by name
- `list_symbols(path, name_filter=None)` — `[(name, value, size, info,
  shndx, section_name), ...]` for every symbol in a `.o`'s `.symtab`.
  `info & 0xf` is the ELF STT_* type (2=FUNC, 1=OBJECT).
- `dump_elf_symbols(path, name_filter=None)` — print every symbol's
  name/addr/size/shndx
- `read_dol_bytes(dol_path, text_addr, text_off, addr, size)` — extract raw
  bytes from a DOL at a virtual address (`text_addr`/`text_off` come from
  `dtk dol info <path>`'s Sections: table)
- `read_dol_value(dol_path, addr, size=4)` — like `read_dol_bytes` but
  auto-locates which of the DOL's 7 text + 11 data segments contains `addr`,
  so there's no `(text_addr, text_off)` pair to look up first. **Always pass
  `build/orig_main.dol`** (the verbatim retail DOL) for ground-truth values -
  this project's own `build/GKREB2/main.dol` shifts `.sdata`/`.sdata2`/`.bss`
  segment addresses as still-unfinished sections change size, so the same
  symbolic address can silently resolve to the wrong (garbage-looking, no
  error) location there. Raises `ValueError` for an address that falls in
  `.bss`/`.sbss`/`.sbss2` (no file bytes to read).
- `read_dol_cstring(dol_path, seg_addr, seg_off, addr, max_len=4096)` — read
  one NUL-terminated C string from a DOL, decoded latin-1 so every byte
  round-trips
- `hexdump(chunk, base_addr=0, word_size=4)` — print big-endian words
- `disasm(chunk, base_addr=0)` / `disasm_dol(dol_path, text_addr, text_off,
  addr, size)` — word-by-word PPC disassembly via capstone v6; always
  advances exactly 4 bytes, unrecognized words print as `.long 0xXXXXXXXX`.
  **`disasm()` prints directly and returns `None`** - don't iterate its
  return value; iterate `md.disasm()` yourself if you need the list.
- `find_bl_callers(dol_path, text_addr, text_off, text_size, target)` —
  scan a `.text` region for every `bl` whose PC-relative target equals
  `target`. "Who calls this function."
- `find_address_taken_refs(dol_path, text_addr, text_off, text_size,
  targets, window=10)` — scan for `lis rX,addr@ha ... {addi,ori}
  rY,rX,addr@l` pairs (not necessarily adjacent) whose combined value
  matches a target. "Who takes this function's address instead of calling
  it" - catches comparator/callback/function-pointer-table uses
  `find_bl_callers` is blind to.
- `find_sda_refs(dol_path, text_addr, text_off, text_size, target_addr,
  sda_base=0x802A3C40, sda2_base=0x802A48A0)` — scan for every D-form
  load/store referencing `target_addr` via r13/r2 small-data addressing.
  "Who reads/writes this global." Returns `(addr, mnemonic, reg, is_store,
  base_reg)` tuples. **Don't cross r13 (sda_base) and r2 (sda2_base)** -
  they're different real base addresses.
- `compile_test(flags, src_path, out_path=None, version="2.6")` — compile a
  single file with `build/compilers/GC/<version>/mwcceppc.exe`
- `raw_symbol_bytes(path, symbol)` → `(bytes, sec_shndx, sym_value)` — the
  real ground-truth per-symbol byte extractor. Use this (not a hand-rolled
  ELF parser) whenever you need one function's raw compiled bytes.
- `read_relocations(path, target_shndx)` → `{r_offset: (sym_name, r_type,
  r_addend)}` for a section's `.rela*` entries
- `diff_symbol(target_path, base_path, symbol, full=False)` — objdiff-cli
  wrapper, prints a side-by-side instruction diff, returns `(mismatch_count,
  total_count)`. Can show a false mismatch on an intra-function branch
  whose encoded bytes are actually identical (a linking-resolution quirk,
  not a real diff) - cross-check with `raw_bytes_match` when only branch
  instructions are flagged.
- `raw_bytes_match(target_path, base_path, symbol)` → **`(bool, diffs)`
  tuple** — ground-truth byte+relocation-aware comparison, bypassing
  objdiff-cli. **Unpack the tuple; `if raw_bytes_match(...)` is always
  truthy since a tuple is truthy regardless of its contents** - see
  `kero-verification-discipline` skill for the false-positive classes and
  the tautology traps around calling this correctly.

## CLI usage

`python tools/elfutil.py --help` (or no args, or any unknown command
name) prints the full module docstring plus a concise mode table - use it
when unsure of a mode's exact argument order; it also reminds you of the
dtk-Sections `text_addr`/`text_off` values and the Windows-path gotcha.

```
python tools/elfutil.py symbols <path.o> [substring_filter]
python tools/elfutil.py dolbytes <path.dol> <text_addr> <text_off> <addr> <size>
python tools/elfutil.py dolval <path.dol> <addr> [size=4]
  # one-shot lookup, no (text_addr, text_off) needed - use build/orig_main.dol
  # for ground truth, prints raw hex plus u32/s32/f32/u16x2/u8x4 (or
  # f32x2/u32x2 for size=8)
python tools/elfutil.py hex <path> <offset> <size>
python tools/elfutil.py disasm <path.dol> <text_addr> <text_off> <addr> <size>
python tools/elfutil.py callers <path.dol> <text_addr> <text_off> <text_size> <target_addr>
python tools/elfutil.py refs <path.dol> <text_addr> <text_off> <text_size> <target_addr>
python tools/elfutil.py diff <target.o> <base.o> <symbol> [--full]
python tools/elfutil.py rawdiff <target.o> <base.o> <symbol>
python tools/elfutil.py compile <version> <flags...> -- <src.c> <out.o>
python tools/elfutil.py fuse <new_name> <dir_prefix> <file1> <file2>...
python tools/elfutil.py rename <old> <new> [--dry-run]
```

**Critical path gotcha**: native Windows `python.exe` (launched from
git-bash) needs Windows-style paths (`C:/...`), not git-bash-style
(`/c/...`) - passing the latter causes a silent `FileNotFoundError`. This
also applies to any file both a git-bash `Bash` step and a `python.exe`
step need to share (e.g. `/tmp/foo.pkl` written from one may not be
readable from the other) - when in doubt, resolve the real Windows path
first (`cygpath -w /tmp/foo` or just write under a path you know both sides
resolve, like the project directory itself).

## `fuse`/`rename` subcommands

`fuse <new_name> <dir_prefix> <file1> <file2>...` merges address-contiguous
files - always writes `NonMatching`; doc-comment cleanup and any
Matching-flip are manual. **Known bug**: the fuse tool can separate a doc
comment from its own function during the merge - always hand-review the
merged file before committing, don't trust the mechanical merge alone.

`rename <old> <new> [--dry-run]` renames a symbol everywhere under
`src/`+`include/`, its own `.c`/`.h` file if named exactly `<old>.c`/
`<old>.h`, and `splits.txt`/`configure.py`/`symbols.txt` - including
DATA-object symbols (pooled float literals, plain globals), not just
functions.

**Renaming a data symbol directly in `symbols.txt` (bypassing the `rename`
subcommand's own collision check) can break the link** if `<new>` matches
a name already used elsewhere in the project for a genuinely different
symbol - dtk needs every retail-side symbol name to be globally unique
across the whole binary, not just unique within one file, so picking a
name that collides with an unrelated `static` of the same name (even in a
completely different subsystem) produces an `undefined: 'name_ADDRESS'`
link error, not a compile error, when a generic gap-filler file elsewhere
happens to reference the exact same address under dtk's own old
auto-generated name. Always do a full clean rebuild
(`rm -f build/GKREB2/config.json; python configure.py; ninja
build/GKREB2/main.dol`) after any manual `symbols.txt` rename, not just a
recompile of the one object you touched - a real regression here shows up
only at the final link step.
