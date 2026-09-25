---
name: kero-elfutil
description: Use before writing any one-off ELF/DOL/PowerPC-disassembly parsing script in the Kero decomp project - tools/elfutil.py already has raw byte/symbol inspection, disassembly, cross-reference scanning, and objdiff-wrapping helpers. Also covers its fuse/rename CLI subcommands and bulk renames.
---

# tools/elfutil.py (Kero decomp)

Shared ELF/DOL helper library and CLI. **Check here before writing a fresh
ELF parser or disasm script**, and extend it rather than adding a one-off.

`python tools/elfutil.py --help` (also: no args, or an unknown mode) prints
the full docstring plus a mode table - the authoritative reference for
argument order. Run from the project root (it uses
`build/tools/objdiff-cli.exe` and `build/compilers/...` relative to cwd).

Requires `pip install "capstone>=6.0.0a"` (v6, not v5). Branch mnemonics
print as LLVM-style aliases (`bt eq,` rather than `beq`).

## CLI modes

```
symbols       <path.o> [filter]                     dump a .o's .symtab
dolbytes      <dol> <text_addr> <text_off> <addr> <size>   raw DOL bytes (hexdump)
dolval        <dol> <addr> [size=4]                 auto-locates segment; typed interpretations
hex           <path> <offset> <size>                hexdump any file region
diff          <target.o> <base.o> <symbol> [--full] objdiff-cli instruction diff + rawdiff cross-check
rawdiff       <target.o> <base.o> <symbol>          ground-truth byte+reloc comparison
disasm        <dol> <text_addr> <text_off> <addr> <size>   capstone PPC disasm of a DOL region
callers       <dol> <text_addr> <text_off> <text_size> <target>   every `bl` to target
refs          <dol> <text_addr> <text_off> <text_size> <target>   r13/r2 D-form loads/stores of a global
sdaaddrtaken  <dol> <text_addr> <text_off> <text_size> <target>   `addi rD,r13/r2,imm` address-takes
addrtaken     <dol> <text_addr> <text_off> <text_size> <target> [...]   lis+addi/ori pairs building an address
compile       <version> <flags...> -- <src.c> <out.o>
fuse          <new_name> <dir_prefix> <file1> <file2> ... [--dry-run]
rename        <old> <new> [--dry-run]
permcheck     [permuter_work_dir]                   score-0 permuter results not yet Matching
```

- DOL-scanning modes take `text_addr`/`text_off` from `dtk dol info`'s
  Sections table. For `build/orig_main.dol` `.text`: `0x800056C0` / `0x26C0`.
- Use `build/orig_main.dol` (verbatim retail) for ground-truth values.
  `build/GKREB2/main.dol` shifts `.sdata`/`.sdata2`/`.bss` addresses as
  unfinished sections change size, so the same address can silently read
  the wrong bytes there.
- Pass Windows-style paths (`C:/...`) to `python.exe`; a git-bash
  `/c/...` path gives a silent `FileNotFoundError`. The same applies to any
  temp file shared between a Bash step and a python step - write it under
  the project directory or resolve it with `cygpath -w`.
- Use `python`, not `python3` - `python3` is the Windows Store no-op alias
  on this machine and can appear to succeed silently.

## Library functions

`sys.path.insert(0, "tools"); from elfutil import ...`

| Function | Purpose |
|---|---|
| `read_elf_sections(data)`, `get_str(...)`, `section_by_name(data, wanted)` | low-level ELF parsing |
| `list_symbols(path, name_filter=None)` | `[(name, value, size, info, shndx, section_name)]`; `info & 0xf` = STT type (2=FUNC, 1=OBJECT) |
| `dump_elf_symbols(path, name_filter=None)` | print symbols |
| `read_dol_bytes(dol, text_addr, text_off, addr, size)` | raw bytes at a vaddr |
| `read_dol_value(dol, addr, size=4)` | auto-locates the segment; `ValueError` for `.bss`/`.sbss`/`.sbss2` |
| `read_dol_cstring(dol, seg_addr, seg_off, addr, max_len=4096)` | NUL-terminated string, latin-1 |
| `hexdump(chunk, base_addr=0, word_size=4)` | print big-endian words |
| `disasm(chunk, base_addr=0)`, `disasm_dol(...)` | word-by-word disasm; **`disasm()` prints and returns `None`** |
| `find_bl_callers(dol, text_addr, text_off, text_size, target)` | who calls this |
| `find_address_taken_refs(..., targets, window=10)` | who takes this function's address (comparators, callback tables) |
| `find_sda_refs(..., target_addr, sda_base=0x802A3C40, sda2_base=0x802A48A0)` | who reads/writes this small-data global |
| `find_sda_addr_taken_refs(..., target_addr, ...)` | who takes a small-data object's address in one `addi` |
| `compile_test(flags, src_path, out_path=None, version="2.6")` | compile one file |
| `raw_symbol_bytes(path, symbol)` → `(bytes, shndx, value)` | one symbol's compiled bytes |
| `read_relocations(path, target_shndx)` → `{r_offset: (sym, type, addend)}` | a section's relocations |
| `diff_symbol(target, base, symbol, full=False)` → `(mismatches, total)` | objdiff-cli wrapper; auto-notes when rawdiff disagrees (trust the note on branch-only mismatches) |
| `raw_bytes_match(target, base, symbol)` → `(bool, diffs)` | ground-truth comparison - **unpack the tuple** (see `kero-verification-discipline`) |
| `fuse_files(...)`, `rename_symbol(...)` | library forms of `fuse`/`rename` |
| `find_unclaimed_perfect_permutes(work_root=..., configure_path=...)` | library form of `permcheck` |

Don't cross r13 (`sda_base`, `0x802A3C40`) and r2 (`sda2_base`,
`0x802A48A0`) - they're different bases.

**`raw_symbol_bytes`/`raw_bytes_match`/`rawdiff` need relocatable `.o`
files** (they treat `st_value` as section-relative). Never pass
`main.elf`/`main.dol` - `st_value` is absolute there, producing garbage
slices, zero sizes, or plausible-looking but wrong size/address shifts.
When the two sides' symbol names differ, call `raw_symbol_bytes` on each
side from Python and compare. Which `.o` pairs are valid:
`kero-verification-discipline`.

## `fuse`

Merges address-contiguous `src/<dir_prefix>/<file>.c` files (named without
`.c`) into one and collapses their `splits.txt`/`configure.py` entries.
It refuses a non-contiguous range, a multi-section `splits.txt` entry (e.g.
files that also own `.data` - fuse those by hand), or a naming collision.
The result is always `NonMatching`; doc comments and any Matching flip are
manual. It can detach a doc comment from its function, so hand-review the
merged file. Full procedure: `kero-file-fusion`.

## `rename` and bulk renames

`rename <old> <new> [--dry-run]` rewrites the identifier everywhere under
`src/` and `include/`, `git mv`s `<old>.c`/`<old>.h`, and updates
`splits.txt`/`configure.py`/`symbols.txt` (functions and data symbols). It
refuses a collision with an existing identifier.

- **It is word-boundary text replacement, not scope-aware - it also
  rewrites comment prose.** For a name that is also an ordinary English
  word (`English`, `error`, `count`, ...), run `--dry-run` first and compare
  its hit count with a grep of real usage sites (`extern.*<name>`,
  `= <name>`, `(<name>)`). If they differ, rename by hand with scoped edits.
- For hundreds of symbols at once, use
  `python tools/rename_symbols.py OLD=NEW [OLD=NEW ...]` (one regex pass
  over `symbols.txt`, `src/`, `include/`; skips `#include` lines and
  MusyX; refuses duplicate names in `symbols.txt`).
- After any rename - and especially after a manual `symbols.txt` edit that
  bypasses the collision check - force a re-split and full link:
  `rm -f build/GKREB2/config.json; python configure.py; ninja build/GKREB2/main.dol`.
  dtk needs every retail symbol name globally unique; a collision with an
  unrelated `static` elsewhere surfaces only at link, as
  `undefined: 'name_ADDRESS'`.
