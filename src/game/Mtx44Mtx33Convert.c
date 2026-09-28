#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Mtx44ToMtx33.h"
#include "game/Mtx33ToMtx44Alt.h"

__declspec(section ".sdata2")
const f32 lbl_8029DE80 = 0.0f;
__declspec(section ".sdata2")
const f32 lbl_8029DE84 = 1.0f;

/**
 * @note Address: 0x80069B20
 * @note Size: 0x4C
 * @note Match: 66.89% (fuzzy)
 *
 * Extracts the rotation-only 3x3 submatrix from a row-major 4x4 matrix:
 * copies each of the first 3 rows' first 3 columns (`src[row][0..2]`),
 * dropping the 4th (`w`) column of each row and the entire 4th row.
 * The exact inverse of `Mtx33ToMtx44Alt` below (this project's own real
 * neighbor at 0x80069B6C, immediately following in retail). Confirmed
 * via direct disasm (build/GKREB2/asm/auto_01_80069974_text.s): plain
 * `lwz`/`stw` word copies, no float instructions at all - retail
 * treats this purely as a raw 4-byte-word shuffle, not float math,
 * which is why this is written via `M2C_FIELD` u32 casts instead of
 * float array indexing (a real caller can still treat both buffers as
 * Mtx44/Mtx33; the copy itself is type-agnostic).
 *
 * Called from game/ShopMenuGrid.c's mode-6 camera-pan animation to
 * write a freshly-composed Mtx44 (built via `ConcatMtx44` from a
 * `Mtx33ToMtx44`-expanded base plus a `RotYXZToMtx44`-built rotation)
 * back into the per-player ctx's own compact Mtx33 rotation cache
 * (`ctx+0x38`).
 *
 * NonMatching residual: retail schedules each row's first 2 words as a
 * lwz/lwz/stw/stw group (r5=low word, r0=high word) before falling
 * back to single lwz/stw for the 3rd; several different C
 * formulations (direct field-by-field, paired temporaries in both
 * read orders, per-group-unique temporaries) all reproduced the same
 * 3-word grouping shape but consistently picked the opposite
 * low/high->register mapping (r5<->r0 swapped) - a register
 * tie-break MWCC's own scheduler resolves independent of source
 * statement/declaration order here, not yet chased further (real
 * logic and field mapping fully confirmed via raw_bytes_match's
 * per-word diff: only the 3 grouped-pair words differ per row, the
 * ungrouped 3rd word always matches byte-for-byte).
 */
void Mtx44ToMtx33(void *src, void *dst) {
    M2C_FIELD(dst, u32 *, 0x0) = M2C_FIELD(src, u32 *, 0x0);
    M2C_FIELD(dst, u32 *, 0x4) = M2C_FIELD(src, u32 *, 0x4);
    M2C_FIELD(dst, u32 *, 0x8) = M2C_FIELD(src, u32 *, 0x8);
    M2C_FIELD(dst, u32 *, 0xC) = M2C_FIELD(src, u32 *, 0x10);
    M2C_FIELD(dst, u32 *, 0x10) = M2C_FIELD(src, u32 *, 0x14);
    M2C_FIELD(dst, u32 *, 0x14) = M2C_FIELD(src, u32 *, 0x18);
    M2C_FIELD(dst, u32 *, 0x18) = M2C_FIELD(src, u32 *, 0x20);
    M2C_FIELD(dst, u32 *, 0x1C) = M2C_FIELD(src, u32 *, 0x24);
    M2C_FIELD(dst, u32 *, 0x20) = M2C_FIELD(src, u32 *, 0x28);
}


/**
 * @note Address: 0x80069B6C
 * @note Size: 0x70
 * @note Match: 77.25% (fuzzy)
 *
 * Expands a compact rotation-only Mtx33 back into a full row-major
 * Mtx44 homogeneous transform: copies `src`'s 9 words into `dst`'s
 * first 3 columns of rows 0-2, then fills the 4th column of rows 0-2
 * and the whole 4th row with the standard affine identity padding
 * (`[0,0,0,1]` - confirmed byte values 0x00000000/0x3f800000 read
 * directly from retail's .sdata2 at 0.0f/1.0f). Exact
 * inverse of `Mtx44ToMtx33` above; same "plain word copy, not float
 * math" shape confirmed via disasm.
 *
 * Named `Mtx33ToMtx44Alt` (not `Mtx33ToMtx44`) because game/Mtx33ToMtx44.c
 * already owns that name for a DIFFERENT real function at 0x80042724 -
 * same logical operation, different address, different padding
 * constants (kMtxExpandZero/kMtxExpandOne there vs
 * 0.0f/1.0f here) - retail genuinely has 2 separate
 * copies of this expansion.
 *
 * Called from game/ShopMenuGrid.c's mode-6 camera-pan animation to
 * re-expand the per-player ctx's cached Mtx33 rotation (`ctx+0x38`)
 * into a scratch Mtx44 before recomposing it with a new incremental
 * rotation via `ConcatMtx44`.
 *
 * This file now owns and defines `lbl_8029DE80`/`lbl_8029DE84`
 * (0.0f/1.0f, confirmed via tools/elfutil.py dolval) instead of using
 * bare float literals - a `volatile const f32 *` read is required at
 * the use site (not a plain `f32 zero = lbl_8029DE80;`) since MWCC
 * otherwise constant-folds the visible same-TU initializer straight
 * back into an anonymous pool entry, defeating the point. Which of
 * `one`/`zero` gets read first still doesn't reproduce retail's exact
 * f0/f1 register pairing (register scheduling tie, all 4 declaration/
 * read-order combinations tried; picked the best, 14/31 instruction
 * mismatches, same count as the pre-existing literal version) -
 * documented rather than chased further. Only 2 of this pool's 4
 * floats (the ones this file actually uses); the other 2
 * (`lbl_8029DE88`=-250.0f/`lbl_8029DE8C`=106.0f) are NOT referenced
 * anywhere in this project yet and were deliberately left unclaimed.
 */
void Mtx33ToMtx44Alt(void *dst, void *src) {
    /* volatile-through-pointer read defeats MWCC's own compile-time
     * constant-propagation of these scalar consts (confirmed: a plain
     * `f32 one = lbl_8029DE84;` read still folded to an anonymous pool
     * entry since the visible in-TU initializer makes the value
     * compile-time-known) - same established idiom as
     * game/LoadTextureCacheEntry.c's own `volatile const f32 *`/`volatile const
     * f64 *` locals. */
    volatile const f32 *pZero = &lbl_8029DE80;
    volatile const f32 *pOne = &lbl_8029DE84;
    f32 one = *pOne;
    f32 zero = *pZero;

    M2C_FIELD(dst, u32 *, 0x0) = M2C_FIELD(src, u32 *, 0x0);
    M2C_FIELD(dst, u32 *, 0x4) = M2C_FIELD(src, u32 *, 0x4);
    M2C_FIELD(dst, u32 *, 0x8) = M2C_FIELD(src, u32 *, 0x8);
    M2C_FIELD(dst, u32 *, 0x10) = M2C_FIELD(src, u32 *, 0xC);
    M2C_FIELD(dst, u32 *, 0x14) = M2C_FIELD(src, u32 *, 0x10);
    M2C_FIELD(dst, u32 *, 0x18) = M2C_FIELD(src, u32 *, 0x14);
    M2C_FIELD(dst, u32 *, 0x20) = M2C_FIELD(src, u32 *, 0x18);
    M2C_FIELD(dst, u32 *, 0x24) = M2C_FIELD(src, u32 *, 0x1C);
    M2C_FIELD(dst, u32 *, 0x28) = M2C_FIELD(src, u32 *, 0x20);

    M2C_FIELD(dst, f32 *, 0x38) = zero;
    M2C_FIELD(dst, f32 *, 0x34) = zero;
    M2C_FIELD(dst, f32 *, 0x30) = zero;
    M2C_FIELD(dst, f32 *, 0x2C) = zero;
    M2C_FIELD(dst, f32 *, 0x1C) = zero;
    M2C_FIELD(dst, f32 *, 0xC) = zero;
    M2C_FIELD(dst, f32 *, 0x3C) = one;
}
