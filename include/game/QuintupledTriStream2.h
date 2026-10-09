#ifndef GAME_QUINTUPLEDTRISTREAM2_H
#define GAME_QUINTUPLEDTRISTREAM2_H

#include <dolphin/types.h>

void *DrawQuintupledTriStream2(GXVtxFmt, s32, u16 *);
void *DrawQuadrupledTriStream2(GXVtxFmt, s32, u16 *);
void *DrawUnrolledTripledSmallTriStream2(GXVtxFmt, s32, u16 *);
void *DrawUnrolledDoubledTriStream(GXVtxFmt, s32, u16 *);

#endif
