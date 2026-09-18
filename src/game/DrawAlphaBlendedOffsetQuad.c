#include <dolphin/types.h>
#include "game/DrawOffsetQuad.h"
#include "game/SetTevPresetA.h"

extern TexturedRect lbl_8016C148;
extern f32 lbl_8029DEE8; /* 255.0f - same shared sdata2 constant as game/DrawAttractModeThrowMarkerBoard.c/ResetThrowResultLayoutPhase2.c/ResetThrowResultLayoutPhase1.c */

/**
 * @note Address: 0x8006BC50
 * @note Size: 0xCC
 * @note Match: 87.63% (fuzzy)
 *
 * If `arg0`'s own +0x93C alpha field (converted to a 0-255 byte via
 * `(u8)(255.0f*alpha)`) is nonzero, sets the TEV preset then draws a
 * fixed white quad (color = 0xFFFFFF00 | alpha byte) offset by
 * `arg1`'s own position (+0/+0x10) plus `arg0`'s own +0x888/+0x898
 * offset fields. Real struct/field names and function name unconfirmed;
 * no caller found yet.
 *
 * NonMatching - real logic/args confirmed via disasm cross-check
 * (fuzzy_match_percent high); m2c's own first-cut guess had wrongly
 * added a bogus 6th `255.0f` argument to the DrawColoredQuadOffset call
 * (the real header only takes 5 args - confirmed no float register is
 * ever loaded for that call site in the disasm). Residual: retail's
 * `byte | 0xFFFF0000 | 0xFF00` color merge compiles to 3 instructions
 * (`clrlwi`+`oris`+`ori`) but every source-level variation tried here
 * (single combined expression, split sequential ORs) gets optimized by
 * MWCC into a shorter 2-instruction `rlwimi` merge instead - an accepted
 * codegen-optimization tiebreak, not resolved further.
 */
void DrawAlphaBlendedOffsetQuad(void *arg0, void *arg1) {
    s32 dx, dy;

    dx = (s32) (*(f32 *) arg1 + *(f32 *) ((u8 *) arg0 + 0x888));
    dy = (s32) (*(f32 *) ((u8 *) arg1 + 0x10) + *(f32 *) ((u8 *) arg0 + 0x898));
    if ((s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) arg0 + 0x93C)) != 0) {
        MaybeSetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_8016C148, 1,
            (u8) (s32) (lbl_8029DEE8 * *(f32 *) ((u8 *) arg0 + 0x93C)) | 0xFFFF0000 | 0xFF00,
            dx, dy);
    }
}
