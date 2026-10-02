#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawQuadAtCorners.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/ScorecardContext.h"
#include "game/ScorecardRects.h"
#include "game/SetTevPresetA.h"
#include "game/DrawScorecardHeadToHead.h"

extern const f32 lbl_8029E14C;
extern const f32 lbl_8029E150;
extern const f32 lbl_8029E154;
extern const f32 lbl_8029E188;
extern const f32 lbl_8029E18C;
extern const f32 lbl_8029E190;
extern const f32 lbl_8029E194;
extern const f32 lbl_8029E198;
extern const f32 lbl_8029E19C;
extern const f32 lbl_8029E1A0;
extern const f32 lbl_8029E1A4;
extern const f32 lbl_8029E1A8;
extern const f32 lbl_8029E1AC;
extern const f32 lbl_8029E1B0;
extern const f32 lbl_8029E1B4;
extern const f32 lbl_8029E1B8;
extern const f32 lbl_8029E1BC;
extern const f32 lbl_8029E1C0;
extern const f32 lbl_8029E1C4;
extern const f32 lbl_8029E1C8;
extern const f32 lbl_8029E1CC;
extern const f32 lbl_8029E1D0;
extern const f32 lbl_8029E1D4;

/**
 * @note Address: 0x80075208
 * @note Size: 0x630
 * @note Match: 92.08% (fuzzy)
 *
 * Draws the head to head scorecard (the view modes other than 0): the
 * panel, the pointer for the card being shown (a different one in mode 2),
 * the two player markers, the row of per-hole results for each player
 * and the two portraits.
 *
 * NonMatching: retail keeps the address of the quad table in a saved register
 * for every quad; this compile rebuilds it for the first.
 */
void DrawScorecardHeadToHead(ScorecardContext *ctx) {
    TexturedRect *rects = lbl_8016C9B0;
    ShapeRecord *shape;
    f32 offset;
    s32 i;
    u8 holes;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadAtCorners(&rects[0x16], 1, (s32) ctx->sprites[7].x.current,
                      (s32) (((lbl_8029E188 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C),
                      (s32) (lbl_8029E190 + ctx->sprites[7].x.current),
                      (s32) (((lbl_8029E194 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C));

    shape = g_scene->shapeTable->entries[g_actorTable[6]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    holes = ctx->holeCount;
    if (ctx->viewMode == 2) {
        DrawQuadAtCorners(&rects[0x18], 1, (s32) (ctx->sprites[4].x.current - (lbl_8029E19C * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current - (lbl_8029E198 * ctx->sprites[4].size.current)) - lbl_8029E18C),
                          (s32) (ctx->sprites[4].x.current + (lbl_8029E19C * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current + (lbl_8029E198 * ctx->sprites[4].size.current)) - lbl_8029E18C));
    } else {
        DrawQuadAtCorners(&rects[0x17], 1, (s32) (ctx->sprites[4].x.current - (lbl_8029E150 * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current - (lbl_8029E14C * ctx->sprites[4].size.current)) - lbl_8029E18C),
                          (s32) (ctx->sprites[4].x.current + (lbl_8029E150 * ctx->sprites[4].size.current)),
                          (s32) ((ctx->sprites[4].y.current + (lbl_8029E14C * ctx->sprites[4].size.current)) - lbl_8029E18C));
    }
    DrawQuadAtCorners(&rects[0x19], 1, (s32) (ctx->sprites[5].x.current - (lbl_8029E154 * ctx->sprites[5].size.current)),
                      (s32) ((ctx->sprites[5].y.current - (lbl_8029E154 * ctx->sprites[5].size.current)) - lbl_8029E18C),
                      (s32) (ctx->sprites[5].x.current + (lbl_8029E154 * ctx->sprites[5].size.current)),
                      (s32) ((ctx->sprites[5].y.current + (lbl_8029E154 * ctx->sprites[5].size.current)) - lbl_8029E18C));
    DrawQuadAtCorners(&rects[0x19], 1, (s32) (ctx->sprites[6].x.current - (lbl_8029E154 * ctx->sprites[6].size.current)),
                      (s32) ((ctx->sprites[6].y.current - (lbl_8029E154 * ctx->sprites[6].size.current)) - lbl_8029E18C),
                      (s32) (ctx->sprites[6].x.current + (lbl_8029E154 * ctx->sprites[6].size.current)),
                      (s32) ((ctx->sprites[6].y.current + (lbl_8029E154 * ctx->sprites[6].size.current)) - lbl_8029E18C));
    DrawQuadAtCorners(&rects[0x1A], 1, (s32) ctx->sprites[7].x.current,
                      (s32) ((ctx->sprites[7].y.current - (lbl_8029E1A0 * ctx->sprites[7].size.current)) - lbl_8029E18C),
                      (s32) (lbl_8029E1A4 + ctx->sprites[7].x.current),
                      (s32) ((ctx->sprites[7].y.current + (lbl_8029E1A0 * ctx->sprites[7].size.current)) - lbl_8029E18C));

    offset = lbl_8029E1A0;
    for (i = 0; i < holes; i++) {
        DrawQuadAtCorners(&rects[0x1B + ctx->holeIcons[0][i]], 1, (s32) (ctx->sprites[7].x.current + offset),
                          (s32) (((lbl_8029E1A8 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C),
                          (s32) (lbl_8029E1AC + (ctx->sprites[7].x.current + offset)),
                          (s32) (((lbl_8029E1B0 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C));
        DrawQuadAtCorners(&rects[0x1B + ctx->holeIcons[1][i]], 1, (s32) (ctx->sprites[7].x.current + offset),
                          (s32) (((lbl_8029E1B4 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C),
                          (s32) (lbl_8029E1AC + (ctx->sprites[7].x.current + offset)),
                          (s32) (((lbl_8029E1B8 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C));
        offset += lbl_8029E1BC;
    }

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadAtCorners(&rects[2 + ctx->playerId[0]], 1, (s32) (lbl_8029E1C0 + ctx->sprites[7].x.current),
                      (s32) (((lbl_8029E1C4 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C),
                      (s32) (lbl_8029E1C8 + ctx->sprites[7].x.current),
                      (s32) (((lbl_8029E1CC * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C));
    DrawQuadAtCorners(&rects[2 + ctx->playerId[1]], 1, (s32) (lbl_8029E1C0 + ctx->sprites[7].x.current),
                      (s32) (((lbl_8029E1D0 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C),
                      (s32) (lbl_8029E1C8 + ctx->sprites[7].x.current),
                      (s32) (((lbl_8029E1D4 * ctx->sprites[7].size.current) + ctx->sprites[7].y.current) - lbl_8029E18C));
}
