#ifndef GAME_DRAWTRIPLEDQUADSTREAM_H
#define GAME_DRAWTRIPLEDQUADSTREAM_H

#include <dolphin/types.h>

void *DrawTripledQuadStream(GXVtxFmt, s32, u16 *);
void *DrawAlternatingQuadStream(GXVtxFmt, s32, u16 *);
void *DrawSparseQuadStream(GXVtxFmt, s32, u16 *);

#endif
