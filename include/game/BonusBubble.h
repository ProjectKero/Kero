#ifndef GAME_BONUSBUBBLE_H
#define GAME_BONUSBUBBLE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/Quads.h"
#include "game/BonusBubbleExtraData.h"

#define BILLBOARD_GLYPH_PLUS 10

#define BILLBOARD_GLYPH_MINUS 11

extern UvRect g_billboardGlyphs[12]; /* the digits 0-9, then BILLBOARD_GLYPH_* */

void DrawBillboardNumberFaded(s32 value, BOOL small, f32 alpha);

void DrawBillboardNumber(BonusBubbleExtraData *bubble);

void DrawBillboardNodePrimitive(Actor *node, void *item);

void DrawShapePrimitiveSeparateUvs(Actor *node, ShapePrimitive *item);

void DrawBonusBubble(Actor *node, void *item);

void DrawBillboardNode(SceneView *view, Actor *node, ShapeTable *table);

BOOL ApplySharedTexMtxTexGen(Actor *node, void *item);

/* Pops a bonus bubble (the hit handler of codes 0x1F, 0x25 and 0x42): scores
 * it against the level's combo, runs its event and plays the pop sound. Only
 * `target` is read. */
s32 HitBonusBubble(Actor *target, Actor *mover, Vec *moverPos);

void UpdateRotatingTexMatrix(void);

void TickBonusBubble(Scene *scene, Actor *actor);

/* Whether the bubble is still waiting to be popped (BONUS_BUBBLE_WAITING). */
BOOL IsBonusBubbleUnpopped(Actor *actor);

/* Sets what the bubble awards when popped (BonusBubbleExtraData.points). */
void SetBonusBubblePoints(Actor *actor, s32 value);

/* Brings a popped bubble back, unless it is a one-shot bubble that has been popped. */
void ResetBonusBubble(Actor *actor);

/* The set-up InitCtxSubtypeAndAllocExtraData does after allocating the
 * extra data of codes 0x1F and 0x42: a random phase, the node's position
 * and scale to remember, DRAW_KIND_BONUS_BUBBLE, and the callback ApplySharedTexMtxTexGen. */
void InitBonusBubble(Actor *node);

/* The vertex positions of a row of glyph quads; quad n of a row uses the
 * vertices g_billboardQuadVertices[n]. */
extern Vec g_billboardGlyphPositions[8]; /* a times sign (a tilted plus) and one glyph, as two separate quads */

extern Vec g_billboardTwoDigitPositions[8];        /* a sign and two digits */

extern Vec g_billboardThreeDigitPositions[10];     /* a sign and three digits */

extern Vec g_billboardTwoDigitPositionsSmall[8];   /* the same rows at 0.7 scale */

extern Vec g_billboardThreeDigitPositionsSmall[10];

extern u8 g_billboardQuadVertices[4][4];

extern f32 g_texMtxRotateTime;

/* The shared texture matrix (channel 6) UpdateRotatingTexMatrix
 * rebuilds every frame; defined as u8[0x40] in game/DolphinRuntimeState.c. */
extern Mtx44 g_rotatingTexMtx;

#endif
