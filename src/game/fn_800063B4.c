#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_80006360.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/Color4f.h"

extern ScreenFadeOverlay g_screenFadeOverlay;
extern Color4f lbl_80164850;
extern Color4f lbl_80164860;
extern f32 lbl_8029C8C0;
extern f32 lbl_8029C8C4;

/**
 * @note Address: 0x80006360
 * @note Size: 0x54
 * @note Match: 71.43% (fuzzy)
 *
 * NonMatching: independent-instruction scheduling tie (the lis/lfs
 * argument-setup loads land in a different order than retail) - 6/24-
 * instruction residual, accepted as an honest tiebreak.
 *
 * Fades `g_screenFadeOverlay` from `lbl_80164850` to `lbl_80164860`
 * (Champion mode's fade colors, same pair game/StrokePlayLevelState.c's
 * own MaybeDismissLevelMessageOnStart uses), kind 2, over a duration/
 * depth pair of pooled constants, then sets its easing type to 2. Was
 * previously unclaimed, address-contiguous right before this file's
 * own fn_800063B4; no real caller found via static analysis.
 */
void fn_80006360(void) {
    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860, lbl_8029C8C0, lbl_8029C8C4);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
}

/**
 * @note Address: 0x800063B4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Reads `g_levelData`'s own byte at +0x85f0. Returns 0 if it's exactly 0x1d,
 * 4 if it's exactly 0x1c, otherwise `(byte - 8) / 4` (signed division). Real
 * field name/purpose unconfirmed.
 *
 * The final `if (byte || g_levelData) goto calc; else goto calc;` is a
 * deliberate semantically-empty tautology (both arms reach the same label)
 * needed to defeat MWCC's branch-fusion peephole and reproduce retail's
 * separate `bge`+`b` instruction pair - do not simplify it.
 */
s32 fn_800063B4(void) {
    s32 byte = *((u8 *) g_levelData + 0x85f0);

    if (byte == 0x1d) {
        goto ret0;
    }
    if (byte >= 0x1d) {
        goto calc;
    }
    if (byte >= 0x1c) {
        goto ret4;
    }
    if (byte || g_levelData) {
        goto calc;
    } else {
        goto calc;
    }
ret4:
    return 4;
ret0:
    return 0;
calc:
    return (byte - 8) / 4;
}
