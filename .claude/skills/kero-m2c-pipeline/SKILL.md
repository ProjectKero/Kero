---
name: kero-m2c-pipeline
description: Use to run m2c (matt-kempster/m2c) against Kero's dtk-based PowerPC/MWCC build to get a first-pass decompiled-C reading of any undecompiled function, or when hunting for the next cluster of unclaimed real OS/SDK functions to port.
---

# m2c pipeline (Kero decomp)

`tools/m2c` is a real clone of github.com/matt-kempster/m2c (PPC/MWCC-capable
automatic asm-to-C decompiler). It's a **reading aid for a cold function**,
not a finished port - always cross-check its output against a reference
decomp (see `kero_reference_decomps` memory: `C:\Dev\tww`, `C:\Dev\ac-decomp`,
`C:\Dev\pikmin2`) and always still verify via the real compile +
`kero-verification-discipline` rawdiff like every other function.

## Working pipeline (PowerPC/MWCC needs 2 extra steps DKR/MIPS setups don't)

1. Concatenate headers into one context file (project's own script):
   ```
   python tools/decompctx.py -I include -I build/GKREB2/include <some.c> -o ctx.c
   ```
2. **m2c's `--context` flag requires an ALREADY-PREPROCESSED file** (no
   `#ifndef`/macros left) - `decompctx.py`'s output isn't preprocessed yet.
   Run it through the real compiler:
   ```
   build/compilers/GC/1.2.5n/mwcceppc.exe -EP -nodefaults -proc gekko \
     -i include -i build/GKREB2/include -DBUILD_VERSION=0 \
     -DVERSION_GKREB2 -DNDEBUG=1 ctx.c -o ctx_pp.c
   ```
3. **m2c's context parser can't handle MWCC inline `asm { ... }` blocks**
   (used for register-intrinsic functions like `OSInitFastCast` in os.h) -
   it throws `Syntax error ... before: { ... asm {`. Strip them from the
   preprocessed context with a brace-matching regex pass before handing it
   to m2c.
4. Run m2c directly against dtk's whole-object `.s` dumps
   (`build/GKREB2/asm/auto_*.s`) - **no need to slice into per-function
   files**; m2c's `-f FUNCTIONNAME` picks one function out of a
   multi-function file on its own:
   ```
   python tools/m2c/m2c.py -t ppc-mwcc-c --context ctx_pp2.c -f <symbol> \
     build/GKREB2/asm/auto_XX_..._text.s
   ```

Quality observed: genuinely useful, not just noise - m2c's raw output has
been enough to cold-identify a function purely from its reconstructed
control flow/struct-offset shape before ever opening a reference source.
Types show as `unkNN` field-offset guesses when the context lacks a real
struct definition - still enough to hand-map against a reference decomp's
real struct.

**How to apply**: for any undecompiled function, run m2c first, use its
shape (args, control flow, struct-offset patterns) to identify what the
function really is, then cross-check name/body against the reference
decomps before hand-porting.

## Finding the next cluster to mine

Real Dolphin OS/SDK functions cluster geographically in the retail binary -
same pattern already confirmed for VI, OS core, and others. To find an
unmined region: survey `symbols.txt` for a run of functions with real
confirmed names (from the retail symbol map) but no owning `.c` file yet,
between two already-landed files' address ranges. m2c is the right first
tool once you've found such a cluster - run it cold on the unnamed `fn_`
placeholders in the gap rather than assuming their purpose from geographic
proximity to a named neighbor (a cold m2c read of a free-list/coalesce
shape was enough to identify a heap allocator cluster before ever opening
a reference source, for example).

## Gotchas found while landing OS/SDK ports this way

- **Renaming a `fn_XXXXXXXX` placeholder to its real name in `symbols.txt`
  is not optional** once you give it a real implementation with that name -
  every OTHER already-compiled object still referencing the old placeholder
  name at that address will fail to link with `undefined: 'fn_XXXXXXXX'`.
  Always grep-rename the `symbols.txt` entry in the SAME edit as writing
  the new `.c` file.
- **A real single reference-decomp translation unit doesn't always map to
  one contiguous Kero split.** If an unidentified/unverifiable function
  sits in the middle of the address range a reference file would otherwise
  cover, you must split into multiple small Kero `.c` files around the gap.
  Real consequence: a function that was `static` in the original single-TU
  source must become non-`static` across the split files if a DIFFERENT
  split's function calls it - this produces byte-identical code (a `bl`
  doesn't encode linkage scope, only the symbol table's local/global flag),
  a safe compromise. **Once the gap eventually gets filled and the splits
  get fused back into one file (see `kero-file-fusion` skill), always
  re-check whether that non-static promotion is still needed post-fusion -
  test reverting to `static` and re-verify with real `rawdiff`, don't
  assume it's safe** (this can genuinely change codegen even when linkage
  "shouldn't" matter - see the register-tiebreak skill's linkage-as-lever
  note and the `kero_mwcc_retains_dead_inlined_statics` memory for why: CW
  aggressively inlines a static function only when it's used from exactly
  ONE call site; merging two single-use call sites into one shared TU can
  turn a "always fully inlined, no out-of-line copy" static into a real
  out-of-line symbol, or vice versa).
- **An artificial split from an unresolved gap isn't just an inconvenience -
  it can silently cap match quality on functions far from the gap itself.**
  Recombining several split files back into one (once their blocking gaps
  are solved) has directly improved OTHER already-landed functions in the
  same file purely from register-pressure/scheduling context changing -
  always try to close the gap and recombine rather than accepting a
  permanent multi-file split.
- **MWCC's `entry LABEL` pseudo-op isn't supported by this project's older
  GC/1.2.5n-era compiler build** - if a reference source marks a restartable
  atomic sequence with `entry NAME_begin`/`_end`, compute the two marked PC
  addresses directly from your own confirmed disassembly instead and pin via
  an `AT_ADDRESS(addr)` macro (`TYPE var AT_ADDRESS(addr)` → MWCC's own
  `TYPE var : (addr)` extension) rather than the unsupported `entry` syntax.
- Removing a duplicate/conflicting prototype: adding a newly-confirmed
  prototype to a dedicated header can collide with an old, less-precise
  placeholder prototype already sitting in a broad header (`os.h`) -
  search for and remove every stale duplicate before wiring in the new file.
