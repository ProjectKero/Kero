#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawQuadAtCorners.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/ScorecardContext.h"
#include "game/ScorecardRects.h"
#include "game/SetTevPresetA.h"
#include "game/DrawScorecardRanking.h"

extern const f32 lbl_8029E140;
extern const f32 lbl_8029E144;
extern const f32 lbl_8029E148;
extern const f32 lbl_8029E14C;
extern const f32 lbl_8029E150;
extern const f32 lbl_8029E154;
extern const f32 lbl_8029E158;
extern const f32 lbl_8029E15C;
extern const f32 lbl_8029E160;
extern const f32 lbl_8029E164;
extern const f32 lbl_8029E168;
extern const f32 lbl_8029E16C;
extern const f32 lbl_8029E170;
extern const f32 lbl_8029E174;
extern const f32 lbl_8029E178;
extern const f32 lbl_8029E17C;

/**
 * @note Address: 0x80074C78
 * @note Size: 0x590
 * @note Match: 91.46% (fuzzy)
 *
 * Draws the ranking scorecard (view mode 0): a row for each player with the
 * place, the score's digits and the portrait, and the pointer and markers
 * the head to head card also has.
 *
 * NonMatching: retail keeps the address of the quad past the pointers in a
 * saved register for the loop and hoists the float constants differently, so
 * the saved registers are numbered differently.
 */
void DrawScorecardRanking(ScorecardContext *ctx) {
    TexturedRect *rects = lbl_8016C9B0;
    TexturedRect *marks = &lbl_8016C9B0[0x1F];
    ShapeRecord *shape;
    ScorecardSprite *sprite;
    s32 i;
    s32 j;

    shape = g_scene->shapeTable->entries[g_actorTable[5]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    if (ctx->playerCount != 0) {
        for (i = 0, sprite = ctx->sprites; i < ctx->playerCount; i++, sprite++) {
            DrawQuadAtCorners(&rects[0x1E], 1, (s32) sprite->x.current,
                              (s32) ((lbl_8029E140 * sprite->size.current) + sprite->y.current),
                              (s32) (lbl_8029E144 + sprite->x.current),
                              (s32) ((lbl_8029E148 * sprite->size.current) + sprite->y.current));
        }
    }

    shape = g_scene->shapeTable->entries[g_actorTable[6]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);
    DrawQuadAtCorners(&marks[1], 1, (s32) (ctx->sprites[4].x.current - (lbl_8029E150 * ctx->sprites[4].size.current)),
                      (s32) (ctx->sprites[4].y.current - (lbl_8029E14C * ctx->sprites[4].size.current)),
                      (s32) (ctx->sprites[4].x.current + (lbl_8029E150 * ctx->sprites[4].size.current)),
                      (s32) (ctx->sprites[4].y.current + (lbl_8029E14C * ctx->sprites[4].size.current)));
    DrawQuadAtCorners(&marks[2], 1, (s32) (ctx->sprites[5].x.current - (lbl_8029E154 * ctx->sprites[5].size.current)),
                      (s32) (ctx->sprites[5].y.current - (lbl_8029E154 * ctx->sprites[5].size.current)),
                      (s32) (ctx->sprites[5].x.current + (lbl_8029E154 * ctx->sprites[5].size.current)),
                      (s32) (ctx->sprites[5].y.current + (lbl_8029E154 * ctx->sprites[5].size.current)));
    DrawQuadAtCorners(&marks[2], 1, (s32) (ctx->sprites[6].x.current - (lbl_8029E154 * ctx->sprites[6].size.current)),
                      (s32) (ctx->sprites[6].y.current - (lbl_8029E154 * ctx->sprites[6].size.current)),
                      (s32) (ctx->sprites[6].x.current + (lbl_8029E154 * ctx->sprites[6].size.current)),
                      (s32) (ctx->sprites[6].y.current + (lbl_8029E154 * ctx->sprites[6].size.current)));
    for (i = 0, sprite = ctx->sprites; i < ctx->playerCount; i++, sprite++) {
        DrawQuadAtCorners(&marks[3], 1, (s32) sprite->x.current,
                          (s32) ((lbl_8029E140 * sprite->size.current) + sprite->y.current),
                          (s32) (lbl_8029E158 + sprite->x.current),
                          (s32) ((lbl_8029E154 * sprite->size.current) + sprite->y.current));
        DrawQuadAtCorners(&marks[4 + ctx->rank[i]], 1, (s32) (lbl_8029E15C + sprite->x.current),
                          (s32) ((lbl_8029E160 * sprite->size.current) + sprite->y.current),
                          (s32) (lbl_8029E154 + (lbl_8029E15C + sprite->x.current)),
                          (s32) ((lbl_8029E164 * sprite->size.current) + sprite->y.current));
        for (j = 0; j < ctx->digitCount[i]; j++) {
            DrawQuadAtCorners(&marks[8 + ctx->digits[i][j]], 1,
                              (s32) ((lbl_8029E168 + sprite->x.current) - (f32) (j * 0x26)),
                              (s32) ((lbl_8029E16C * sprite->size.current) + sprite->y.current),
                              (s32) (lbl_8029E154 + ((lbl_8029E168 + sprite->x.current) - (f32) (j * 0x26))),
                              (s32) ((lbl_8029E15C * sprite->size.current) + sprite->y.current));
        }
    }

    shape = g_scene->shapeTable->entries[g_actorTable[4]->param2].shape;
    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    if (ctx->playerCount != 0) {
        SetTevPresetB(1);
        for (i = 0, sprite = ctx->sprites; i < ctx->playerCount; i++, sprite++) {
            DrawQuadAtCorners(&rects[2 + ctx->playerId[i]], 1, (s32) (lbl_8029E170 + sprite->x.current),
                              (s32) ((lbl_8029E174 * sprite->size.current) + sprite->y.current),
                              (s32) (lbl_8029E178 + sprite->x.current),
                              (s32) ((lbl_8029E17C * sprite->size.current) + sprite->y.current));
        }
    }
}
