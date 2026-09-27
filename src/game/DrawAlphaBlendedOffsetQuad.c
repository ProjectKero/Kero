#include <dolphin/types.h>
#include "game/DrawOffsetQuad.h"
#include "game/SetTevPresetA.h"
#include "game/sweep_data/fn_8006BD1C.h"

extern TexturedRect lbl_8016C148;
extern const f32 lbl_8029DEE8; /* 255.0f - same shared sdata2 constant as game/DrawAttractModeThrowMarkerBoard.c/ResetThrowResultLayoutPhase2.c/ResetThrowResultLayoutPhase1.c */

/**
 * @note Address: 0x8006BC50
 * @note Size: 0xCC
 * @note Match: 100% (fuzzy)
 *
 * If `arg0`'s +0x93C alpha field (as a 0-255 byte) is nonzero, sets the
 * TEV preset then draws a fixed white quad with that alpha, offset by
 * `arg1`'s position (+0/+0x10) plus `arg0`'s +0x888/+0x898 offsets.
 * Real struct/field names unconfirmed; no caller found yet.
 */
void DrawAlphaBlendedOffsetQuad(void *arg0, void *arg1) {
    s32 dx, dy;

    dx = (s32) (*(f32 *) arg1 + *(f32 *) ((u8 *) arg0 + 0x888));
    dy = (s32) (*(f32 *) ((u8 *) arg1 + 0x10) + *(f32 *) ((u8 *) arg0 + 0x898));
    if ((s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) arg0 + 0x93C)) != 0) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_8016C148, 1,
            (u8) (s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) arg0 + 0x93C)) | 0xFFFFFF00,
            dx, dy);
    }
}

/**
 * @note Address: 0x8006BD1C
 * @note Size: 0x7C
 * @note Match: 100.00% (fuzzy)
 *
 * Calls SetTevPresetB(1), then draws `lbl_8016C148` via
 * DrawQuadOffsetXY(&lbl_8016C148, 1, (s32)(b[0]+a->0x8a8),
 * (s32)(b[4]+a->0x8b8)) - a version of game/sweep_data/fn_8006CA88.c's
 * own function that also adds a scroll/camera-style offset (`a`'s own
 * +0x8a8/+0x8b8 floats) to the base position (`b`) before truncating -
 * similar offset family to this file's own DrawAlphaBlendedOffsetQuad
 * (+0x888/+0x898). Was previously unclaimed; the pre-existing header
 * stub's `void(void)` signature was stale/wrong (fixed to its real
 * 2-arg shape here) - only stored as a function-pointer table entry
 * (game/sweep_data/sweep_data_8016A5F8.c's own table), so no other
 * file needed updating.
 */
void fn_8006BD1C(void *a, f32 *b) {
    u8 *aB = (u8 *) a;
    s32 dx = (s32) (b[0] + *(f32 *) (aB + 0x8a8));
    s32 dy = (s32) (b[4] + *(f32 *) (aB + 0x8b8));

    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016C148, 1, dx, dy);
}
