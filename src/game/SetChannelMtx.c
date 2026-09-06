#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/SetChannelMtx.h"
#include "game/RenderPipelineState.h"

extern u8 lbl_8029A810[0x1420];

/**
 * @note Address: 0x80132290
 * @note Size: 0x1FC
 *
 * The real setter behind `dirtyChannelMask` (`lbl_8029A810+0x1C8`, see
 * game/DrawEngineFlush.c's own MaybeFlushChannelState comment for the
 * consumer side) - despite its established `colorPtr` parameter name,
 * `mtx` is genuinely a full 16-float `Mtx44` (0x40 bytes), not a
 * color; this function compares it word-by-word against the current
 * value at a per-channel slot and, only if different, copies it in
 * and marks the channel dirty. `chan` selects the destination slot:
 * 0 = the position matrix (`&lbl_8029A810+0x0`, also clears `unk1A7`,
 * now named RenderState.mirrorReflection (include/game/RenderPipelineState.h)
 * - the mirror-reflection flag MaybeFlushChannelState's own position-
 * matrix reload path checks), 1 = the normal matrix (+0x40), 2 = a
 * special slot (+0xC0) that ALSO caches `mtx[2][2]` into `unk1C4`
 * (later combined with `unk6BB` into `unkE8` if that byte is
 * nonzero - real purpose of `unk1C4`/`unk6BB`/`unkE8` not
 * independently confirmed), 3 = a shared slot (+0x100) - channels 4
 * and 5 are real gaps (confirmed via the bounds checks themselves,
 * not a guess: they fall through every range and leave the
 * destination NULL, matching retail exactly), 6-15 = a
 * 0x40-stride array at +0x1190 (matches MaybeFlushChannelState's own
 * `GXLoadTexMtxImm` per-texture-matrix loop, 10 entries), 16-35 =
 * a SECOND 0x40-stride array at +0xB40 (matches
 * MaybeFlushChannelState's own separate 20-texture-matrix loop,
 * ALSO OR-ing a bit into `unkB34`'s per-slot bitmask as it goes -
 * confirming `unkB34` tracks which of those 20 slots are populated).
 * Channels outside 0-35 (or the intentionally-unhandled 24-31 gap
 * inferred from the real bounds checks) leave the destination pointer
 * NULL and read/write through it, matching retail's own real
 * behavior verbatim (not a guess - retail's disasm has no bounds
 * check failure path either). Returns 1 if the slot changed (and was
 * updated), 0 if unchanged. Confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_80131B40_text.s). Called from
 * game/RenderPipelineState.c (6 call sites) and game/DrawItemListSetup.c
 * (2 call sites, passing a reflection-computed Mtx44). First pass:
 * raw_bytes_match 124/140 (~11% match) - the dispatch logic and field
 * offsets are confirmed correct via m2c; the gap is mostly this
 * function's own comparison loop, written here as a plain `for`
 * over 16 floats plus one `memcpy`, versus retail's real unrolled
 * word-by-word compare-and-copy sequence (508 bytes real vs 404 ours -
 * a real structural/scheduling difference, not chased further this
 * pass). UPDATED 2026-09-06 (decomp-permuter): caching `wordSrc[7]`
 * into a local ahead of the unrolled copy is a pure register-
 * allocation nudge (no aliasing between `wordDst`/`wordSrc`, so the
 * reorder is safe) - fuzzy_match 72.35% -> 77.43%. Rejected a lower-
 * scoring (3310) candidate first: it moved the `mtx[2][2] -> unk1C4`
 * store from the `chan==2` branch to the `chan==3` (`chan<4`) branch,
 * which target.o's real disasm confirms is genuinely wrong (retail
 * stores it at 0x60, inside the `chan==2` arm only) - a scorer-fooling
 * logic bug, not landed.
 */
/**
 * @note Address: 0x80132090
 * @note Size: 0x200
 *
 * `SetChannelMtx`'s own dispatch/compare/copy logic, verbatim, with one
 * addition: for `chan==0` (the position matrix), the caller now controls
 * `unk1A7` (the mirror-reflection flag) directly via `mirrored` instead
 * of it always being cleared to 0. Every one of its 15 real call sites
 * (across 6 files) passes `chan=0` literally and extracts `mirrored` as
 * a single bit (`flags & 0x10000000`) from a per-object flags word at
 * `obj+0x10` - i.e. this is the position-matrix setter for objects that
 * can render mirrored, and the chan!=0 dispatch paths exist only because
 * they're the same shared logic as `SetChannelMtx`, never actually hit
 * by a real caller in this binary. Confirmed via ground-truth disasm
 * (direct DOL disasm at 0x80132090, byte-identical dispatch structure to
 * SetChannelMtx above). raw_bytes_match 80/140 (~43%) - real logic/field-
 * offsets 100% confirmed; the gap is the same register-scheduling
 * plateau as SetChannelMtx just above (see that function's own comment
 * and kero_setchannelmtx memory), not independently chased further here.
 * UPDATED 2026-09-06 (decomp-permuter): same `wordSrc[8]`-caching
 * register-allocation nudge as SetChannelMtx's own win, transplanted
 * separately since the identical fix at a higher score (14840, and its
 * neighbors up to 15325) did NOT reproduce here - those all landed a
 * genuine REGRESSION (73.85% -> as low as 61.35%) once translated into
 * this file's real RenderState-struct-cast style, despite scoring
 * better in the permuter's raw-offset-cast scaffold; 14840 itself was
 * separately rejected outright as a logic bug regardless (it moved the
 * `unk1C4 + depthBiasRaw -> unkE8` store to fire unconditionally before
 * `return 0`, which target.o's real disasm confirms retail never does -
 * that store only exists inside the `chan==2 && depthBiasRaw != 0`
 * block before `return 1`). Only the smaller, verified-safe 15490
 * candidate (a single cached word, no branch restructuring) actually
 * transferred: fuzzy_match 73.85% -> 75.41%.
 */
s32 SetChannelMtxMirrored(s32 chan, Mtx44 mtx, s32 mirrored) {
    u32 word8;
    f32 *dst = NULL;
    s32 i;

    ((RenderState *) lbl_8029A810)->mirrorReflection = 0;

    if (chan == 2) {
        ((RenderState *) lbl_8029A810)->unk1C4 = mtx[2][2];
        dst = (f32 *) (lbl_8029A810 + 0xC0);
    } else if (chan < 2) {
        if (chan == 0) {
            if (mirrored != 0) {
                ((RenderState *) lbl_8029A810)->mirrorReflection = 1;
            }
            dst = (f32 *) lbl_8029A810;
        } else if (chan >= 0) {
            dst = (f32 *) (lbl_8029A810 + 0x40);
        }
    } else if (chan < 4) {
        dst = (f32 *) (lbl_8029A810 + 0x100);
    } else if (chan >= 6 && chan <= 0xF) {
        dst = (f32 *) (lbl_8029A810 + ((chan - 6) << 6) + 0x1190);
    } else if (chan >= 0x10 && chan <= 0x23) {
        s32 bit = chan - 0x10;
        *(u32 *) (lbl_8029A810 + 0xB34) |= 1 << bit;
        dst = (f32 *) (lbl_8029A810 + (bit << 6) + 0xB40);
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            u32 *wordDst = (u32 *) dst;
            u32 *wordSrc = (u32 *) mtx;

            wordDst[0] = wordSrc[0];
            wordDst[1] = wordSrc[1];
            word8 = wordSrc[8];
            wordDst[2] = wordSrc[2];
            wordDst[3] = wordSrc[3];
            wordDst[4] = wordSrc[4];
            wordDst[5] = wordSrc[5];
            wordDst[6] = wordSrc[6];
            wordDst[7] = wordSrc[7];
            wordDst[8] = word8;
            wordDst[9] = wordSrc[9];
            wordDst[10] = wordSrc[10];
            wordDst[11] = wordSrc[11];
            wordDst[12] = wordSrc[12];
            wordDst[13] = wordSrc[13];
            wordDst[14] = wordSrc[14];
            wordDst[15] = wordSrc[15];
            ((RenderState *) lbl_8029A810)->dirtyChannelMask |= 1 << chan;
            if (chan == 2 && ((RenderState *) lbl_8029A810)->depthBiasRaw != 0) {
                *(f32 *) (lbl_8029A810 + 0xE8) = ((RenderState *) lbl_8029A810)->unk1C4 + ((RenderState *) lbl_8029A810)->depthBiasRaw;
            }
            return 1;
        }
    }
    return 0;
}

s32 SetChannelMtx(s32 chan, Mtx44 mtx) {
    volatile u32 word7;
    f32 *dst = NULL;
    s32 i;

    if (chan == 2) {
        ((RenderState *) lbl_8029A810)->unk1C4 = mtx[2][2];
        dst = (f32 *) (lbl_8029A810 + 0xC0);
    } else if (chan < 2) {
        if (chan == 0) {
            dst = (f32 *) lbl_8029A810;
            ((RenderState *) lbl_8029A810)->mirrorReflection = 0;
        } else if (chan >= 0) {
            dst = (f32 *) (lbl_8029A810 + 0x40);
        }
    } else if (chan < 4) {
        dst = (f32 *) (lbl_8029A810 + 0x100);
    } else if (chan >= 6 && chan <= 0xF) {
        dst = (f32 *) (lbl_8029A810 + ((chan - 6) << 6) + 0x1190);
    } else if (chan >= 0x10 && chan <= 0x23) {
        s32 bit = chan - 0x10;
        *(u32 *) (lbl_8029A810 + 0xB34) |= 1 << bit;
        dst = (f32 *) (lbl_8029A810 + (bit << 6) + 0xB40);
    }

    for (i = 0; i < 16; i++) {
        if (dst[i] != ((f32 *) mtx)[i]) {
            u32 *wordDst = (u32 *) dst;
            u32 *wordSrc = (u32 *) mtx;

            wordDst[0] = wordSrc[0];
            wordDst[1] = wordSrc[1];
            word7 = wordSrc[7];
            wordDst[2] = wordSrc[2];
            wordDst[3] = wordSrc[3];
            wordDst[4] = wordSrc[4];
            wordDst[5] = wordSrc[5];
            wordDst[6] = wordSrc[6];
            wordDst[7] = word7;
            wordDst[8] = wordSrc[8];
            wordDst[9] = wordSrc[9];
            wordDst[10] = wordSrc[10];
            wordDst[11] = wordSrc[11];
            wordDst[12] = wordSrc[12];
            wordDst[13] = wordSrc[13];
            wordDst[14] = wordSrc[14];
            wordDst[15] = wordSrc[15];
            ((RenderState *) lbl_8029A810)->dirtyChannelMask |= 1 << chan;
            if (chan == 2 && ((RenderState *) lbl_8029A810)->depthBiasRaw != 0) {
                *(f32 *) (lbl_8029A810 + 0xE8) = ((RenderState *) lbl_8029A810)->unk1C4 + ((RenderState *) lbl_8029A810)->depthBiasRaw;
            }
            return 1;
        }
    }
    return 0;
}
