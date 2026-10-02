#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawMultilineText.h"
#include "game/DrawQuadAtCorners.h"
#include "game/GashaponRects.h"
#include "game/LanguageStringTables.h"
#include "game/Message.h"
#include "game/Mtx44Identity.h"
#include "game/Scene.h"
#include "game/SetChannelMtx.h"
#include "game/SetTevPresetA.h"
#include "game/DrawGashaponPrizePopup.h"

extern const f32 lbl_8029E024;
extern const f32 lbl_8029E034;
extern const f32 lbl_8029E088;
extern const f32 lbl_8029E090;
extern const f32 lbl_8029E094;
extern const f32 lbl_8029E098;
extern const f32 lbl_8029E09C;
extern const f32 lbl_8029E0A0;
extern const f32 lbl_8029E0A4;
extern const f32 lbl_8029E0A8;
extern const f32 lbl_8029E0AC;
extern const f32 lbl_8029E0B0;

/**
 * @note Address: 0x80072974
 * @note Size: 0x39C
 * @note Match: 82.38% (fuzzy)
 *
 * Draws the Gashapon prize popup scaled by the state float at +0x24 and
 * centred on (+0x18, +0x1C): a backdrop quad, a panel quad and the prize
 * picture (the atlas entry for the prize in byte +0x12), then, through a
 * channel matrix carrying the same scale and position, the prize name and
 * its description. The channel matrix goes back to a unit scale at the end.
 *
 * NonMatching: retail keeps the address of lbl_8016C628 in a saved register for
 * the three quads (adding 0x60 and 0x110 for the second, so the second and
 * third come from lbl_8016C688 as one object with the first) and numbers the
 * float registers differently; this compile rebuilds the address each time.
 */
void DrawGashaponPrizePopup(void *state_) {
    u8 *state = (u8 *) state_;
    TexturedRect *rects = lbl_8016C628;
    AlignedMtx44 mtx;
    ShapeRecord *shape;
    f32 scale;
    f32 posX;
    f32 posY;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    scale = *(f32 *) (state + 0x24);
    posY = *(f32 *) (state + 0x1C);
    posX = *(f32 *) (state + 0x18);
    DrawQuadAtCorners(&rects[5], 1, (s32) (lbl_8029E090 * scale + posX), (s32) (lbl_8029E094 * scale + posY),
                      (s32) (lbl_8029E024 * scale + posX), (s32) (lbl_8029E098 * scale + posY));

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    posY = *(f32 *) (state + 0x1C);
    posX = *(f32 *) (state + 0x18);
    scale = *(f32 *) (state + 0x24);
    DrawQuadAtCorners(&rects[0x17], 1, (s32) (lbl_8029E094 * scale + (f32) (s32) posX), (s32) (lbl_8029E09C * scale + (f32) (s32) posY),
                      (s32) (lbl_8029E098 * scale + posX), (s32) (lbl_8029E0A0 * scale + posY));

    shape = g_scene->shapeTable->entries[g_actorTable[7]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    posY = *(f32 *) (state + 0x1C);
    posX = *(f32 *) (state + 0x18);
    scale = *(f32 *) (state + 0x24);
    DrawQuadAtCorners(&rects[0x19 + state[0x12]], 1, (s32) (lbl_8029E0A4 * scale + (f32) (s32) posX),
                      (s32) (lbl_8029E0A8 * scale + (f32) (s32) posY), (s32) (lbl_8029E0AC * scale + posX),
                      (s32) (lbl_8029E0B0 * scale + posY));

    Mtx44Identity(mtx.m);
    mtx.m[0][0] = *(f32 *) (state + 0x24);
    mtx.m[1][1] = mtx.m[0][0];
    mtx.m[3][0] = *(f32 *) (state + 0x18);
    mtx.m[3][1] = *(f32 *) (state + 0x1C);
    SetChannelMtx(0, mtx.m);
    SetFontAtlas(0);
    DrawMultilineText(-0x5B, -0x11, 0x12, 0x18, 0, g_activeStockedItemTable[state[0x12]].name, 0xE758A5FF);
    DrawMultilineText(-0x4A, 0xB, 0x12, 0x18, 2, g_activeStockedItemTable[state[0x12]].desc, 0x7DFCFF);
    mtx.m[1][1] = lbl_8029E088;
    mtx.m[0][0] = lbl_8029E088;
    mtx.m[3][1] = lbl_8029E034;
    mtx.m[3][0] = lbl_8029E034;
    SetChannelMtx(0, mtx.m);
}
