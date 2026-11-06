#ifndef GAME_EASINGANDBASIS_H
#define GAME_EASINGANDBASIS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

void ResetLevelExitState(void);

/* Expands the three basis rows `src` into the upper-left 3x3 of a 4x4. */
void Mtx33ToMtx44(Mtx44 dst, Vec src[3]);

/* Copies rows 0-2 of `src` into `dst[0..2]` and normalizes each. */
Vec *CopyMtx34ToVecRows(Vec *dst, Mtx44 src);

/* An orthonormal basis looking along `dir`, into rows 0-2 of `out`. */
MtxPtr BuildBasisFromDirection(Vec *dir, Mtx44 out);

f32 EvaluateEasingCurve(s32 type, f32 t, f32 duration);

Actor *AllocAnimationNode(Actor *parent, s8 kind, s8 easing);
s32 RandomSign(void);

#endif
