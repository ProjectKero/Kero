#ifndef GAME_DRAWTRIPLEDTRISTREAM_H
#define GAME_DRAWTRIPLEDTRISTREAM_H

#include <dolphin/types.h>

void *DrawTripledTriStream(GXVtxFmt, s32, u16 *);
void *DrawAlternatingTriStream(GXVtxFmt, s32, u16 *);
void *DrawSparseTriStream(GXVtxFmt, s32, u16 *);

#endif
