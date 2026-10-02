#ifndef GAME_DRAWBILLBOARDNUMBER_H
#define GAME_DRAWBILLBOARDNUMBER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"

/* A glyph's rectangle in a number texture: s16 texture coordinates with
 * 14 fraction bits. */
typedef struct GlyphUVRect {
    s16 u0, v0;
    s16 u1, v1;
} GlyphUVRect;

#define BILLBOARD_GLYPH_PLUS 10
#define BILLBOARD_GLYPH_MINUS 11

/* The vertex positions of a row of glyph quads; quad n of a row uses the
 * vertices g_billboardQuadVertices[n]. */
extern Vec g_billboardGlyphPositions[8];           /* a times sign (a tilted plus) and one glyph,
                                                    * as two separate quads */
extern Vec g_billboardTwoDigitPositions[8];        /* a sign and two digits */
extern Vec g_billboardThreeDigitPositions[10];     /* a sign and three digits */
extern Vec g_billboardTwoDigitPositionsSmall[8];   /* the same rows at 0.7 scale */
extern Vec g_billboardThreeDigitPositionsSmall[10];
extern u8 g_billboardQuadVertices[4][4];
extern GlyphUVRect g_billboardGlyphs[12]; /* the digits 0-9, then BILLBOARD_GLYPH_* */

/* The extra data of a billboard number node. */
typedef struct BillboardNumber {
    /* +0x00 */ u8 unk00[0x1C];
    /* +0x1C */ s16 value;
    /* +0x1E */ u8 hidden; /* non-zero: the node's own shape primitive is not drawn */
    /* +0x1F */ u8 flags; /* BILLBOARD_NUMBER_* */
    /* +0x20 */ u8 unk20[0x1C];
    /* +0x3C */ f32 *alpha; /* the fade of a BILLBOARD_NUMBER_FADED number */
} BillboardNumber;

/* BillboardNumber.flags */
#define BILLBOARD_NUMBER_GLYPH 0x1 /* `value` is a glyph index drawn after a times sign */
#define BILLBOARD_NUMBER_SMALL_ABOVE 0x2 /* the value in the small rows, opaque, above the node */
#define BILLBOARD_NUMBER_FADED 0x4 /* the value faded by `*alpha` */
#define BILLBOARD_NUMBER_WORLD_ORIENTED 0x8 /* uses the node's own transform, not one facing the camera */

void DrawBillboardNumber(BillboardNumber *number);
void DrawBillboardNumberFaded(s32 value, BOOL small, f32 alpha);
void DrawBillboardNodePrimitive(Actor *node, void *item);

#endif
