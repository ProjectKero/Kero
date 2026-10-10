#ifndef GAME_MTX44IDENTITY_H
#define GAME_MTX44IDENTITY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* 0.0f, never written: the math helpers' zero, e.g. a squared length of
 * exactly this skips the rsqrt. */
extern const f32 g_zeroFloat;

void Mtx44Identity(Mtx44 dst);

#endif
