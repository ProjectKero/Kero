#ifndef GAME_DRAWASCENDINGQUADSTREAM_H
#define GAME_DRAWASCENDINGQUADSTREAM_H

#include <dolphin/types.h>

void *DrawAscendingQuadStream(GXVtxFmt, s32, u16 *);
void *DrawDoubledQuadStream(GXVtxFmt, s32, u16 *);
void *DrawDescendingQuadStream(GXVtxFmt, s32, u16 *);

#endif
