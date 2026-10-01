#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DolphinRuntimeState.h"
#include "game/Message.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/fn_80072690.h"

extern TexturedRect lbl_8016C628[5];  /* .data, the shop panel quads (the Gashapon panel in the first texture) */
extern TexturedRect lbl_8016C688[0x27]; /* .data, the Gashapon atlas: the same panel, then the digits from index 5 */

/**
 * @note Address: 0x80072690
 * @note Size: 0x2E4
 * @note Match: 100% (TRUE)
 *
 * Draws the Gashapon panel twice, once with the texture of the actor in
 * g_actorTable[5] and once with the one in [4]; the second pass skips the
 * lever quad when the purchase result (`state` byte 0x10) is 3 and draws it
 * tinted instead. Then the player coin total, capped at 999999, goes in one
 * digit at a time from the right.
 */
void fn_80072690(void *state_) {
    ShapeRecord *shape;
    s32 i;
    s32 coins;
    s32 x;
    s32 digits;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016C628[0], 1, 0x176, 0x1F);
    if (((u8 *) state_)[0x10] != 3) {
        DrawQuadOffsetXY(&lbl_8016C628[1], 1, 0x1B7, 0xEA);
    }
    DrawQuadOffsetXY(&lbl_8016C628[2], 1, 0x1E1, 0x114);
    DrawQuadOffsetXY(&lbl_8016C628[3], 1, 0x1B7, 0x13A);
    DrawQuadOffsetXY(&lbl_8016C628[4], 1, 0x198, 0x16E);

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadOffsetXY(&lbl_8016C688[0], 1, 0x176, 0x1F);
    if (((u8 *) state_)[0x10] != 3) {
        DrawQuadOffsetXY(&lbl_8016C688[1], 1, 0x1B9, 0xEC);
    }
    DrawQuadOffsetXY(&lbl_8016C688[2], 1, 0x1E1, 0x114);
    DrawQuadOffsetXY(&lbl_8016C688[3], 1, 0x1B9, 0x13C);
    DrawQuadOffsetXY(&lbl_8016C688[4], 1, 0x197, 0x16E);
    if (((u8 *) state_)[0x10] == 3) {
        SetTevPresetA(1);
        DrawColoredQuadOffset(&lbl_8016C688[1], 1, 0xFFFFFF7F, 0x1B9, 0xEC);
    }
    SetTevPresetB(1);

    coins = g_currentSaveSlot->money;
    if (coins > 1000000) {
        coins = 999999;
    }
    if (coins < 10) {
        digits = 1;
    } else if (coins < 100) {
        digits = 2;
    } else if (coins < 1000) {
        digits = 3;
    } else if (coins < 10000) {
        digits = 4;
    } else if (coins < 100000) {
        digits = 5;
    } else {
        digits = 6;
    }
    x = 0x228;
    for (i = 0; i < digits; i++) {
        DrawQuadOffsetXY(&lbl_8016C688[coins % 10 + 5], 1, x, 0x181);
        coins /= 10;
        x -= 12;
    }
}
