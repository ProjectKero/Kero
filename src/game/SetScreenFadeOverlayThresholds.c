#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/SetScreenFadeOverlayThresholds.h"

extern f32 kScreenFadeOverlayZero;
extern f32 kScreenFadeOverlayPointZeroZeroOneEpsilon;

typedef struct {
    s32 a, b, c, d;
} Quad;

/**
 * @note Address: 0x801400A0
 * @note Size: 0x80
 * @note Match: 93.75% (fuzzy)
 *
 * Real body behind the overlay setup call documented on this function's
 * own header (game/SetScreenFadeOverlayThresholds.h) - only 6 of its confirmed 10
 * parameters are actually read here: `kind` (stored as the overlay's own
 * mode byte at +0x0, alongside a hardcoded +0x2=2/+0x1=0/+0x3=0 reset),
 * `colorStart`/`colorEnd` (each a 4-word/16-byte block, raw-copied
 * into the overlay at +0x10../+0x1C and +0x20../+0x2C respectively -
 * REAL RGBA color endpoints, not thresholds/rects, see
 * kero_lbl_80262520_grow_widget_mechanism memory; matches the s32[4]
 * `colorStart`/`colorEnd` arrays MaybeInitPicwickState builds for its own
 * call, game/PicwickState.c), and `e`/`f` (2 floats: `e`
 * stored as-is at +0x8 alongside the shared constant kScreenFadeOverlayZero at
 * +0x4, `f` clamped up to kScreenFadeOverlayPointZeroZeroOneEpsilon whenever it's <= kScreenFadeOverlayZero
 * before being stored at +0x90). `a`/`b`/`c`/`d` are genuinely unused by
 * this code path, consistent with the header's own note that one real
 * call site (game/LevelStateUpdate.c) never even sets them up.
 *
 * Confirmed via m2c + ground-truth disasm
 * (build/GKREB2/asm/auto_01_801400A0_text.s): m2c couldn't translate
 * the real clamp condition's `cror eq, lt, eq` (a combined "less than or
 * equal" flag merge) and mistranslated it as `==`; real condition is
 * `f <= kScreenFadeOverlayZero`, confirmed by the surrounding `fcmpo`/`bne` pair.
 * Caching the repeated `kScreenFadeOverlayZero` read into a local (`minVal`) and
 * writing each 4-word threshold block as one real struct assignment
 * (`Quad`, matching this project's established RawButtonPair-style
 * struct-copy trick - see game/GameSystem_2.c's own UpdatePadSlot) took
 * this from 42/53 to 4/34 real instruction differences.
 *
 * IMPROVED 2026-09-10 (was 4 real word diffs, now 2): reordering the
 * local C statements to match retail's real store order (`kind` store
 * literally first, before `minVal` is even loaded, letting r4 get
 * reused for the literal 2 right after) closed 2 of the 4 diffs and
 * reproduced retail's real `stb r4,0(r3); li r4,2` opening pair exactly.
 * Remaining 2-word gap: `lfs f0,minVal` and `li r0,0` (the `+1=0` store's
 * value) are scheduled in the opposite order from retail (retail loads
 * the float first) despite matching source order - a genuine
 * independent-instruction scheduling tie, not a logic gap. Tried
 * reordering the `+1=0` store earlier/later relative to `minVal`/`+2`
 * - every variant tried either kept this same 2-diff residual or
 * regressed further (confirmed via rawdiff each time, not guessed).
 * Every other store, the struct copies, and the clamp are byte-identical.
 */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, s32 *colorStart, s32 *colorEnd, s32 a, s32 b, s32 c, void *d, f32 e, f32 f) {
    f32 minVal;
    f32 clamped;

    M2C_FIELD(overlay, s8 *, 0) = (s8) kind;

    minVal = kScreenFadeOverlayZero;
    M2C_FIELD(overlay, u8 *, 2) = 2;
    clamped = f;

    M2C_FIELD(overlay, u8 *, 1) = 0;
    M2C_FIELD(overlay, f32 *, 8) = e;
    M2C_FIELD(overlay, f32 *, 4) = minVal;

    M2C_FIELD(overlay, Quad *, 0x10) = *(Quad *) colorStart;
    M2C_FIELD(overlay, Quad *, 0x20) = *(Quad *) colorEnd;

    if (clamped <= minVal) {
        clamped = kScreenFadeOverlayPointZeroZeroOneEpsilon;
    }
    M2C_FIELD(overlay, f32 *, 0x90) = clamped;
    M2C_FIELD(overlay, u8 *, 3) = 0;
}
