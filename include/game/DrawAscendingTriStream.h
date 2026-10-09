#ifndef GAME_DRAWASCENDINGTRISTREAM_H
#define GAME_DRAWASCENDINGTRISTREAM_H

#include <dolphin/types.h>

void *DrawAscendingTriStream(GXVtxFmt, s32, u16 *);
void *DrawDoubledTriStream(GXVtxFmt, s32, u16 *);
void *DrawUnrolledDescendingTriStream(GXVtxFmt, s32, u16 *);

#endif
