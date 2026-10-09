#ifndef GAME_RESETLEVELEXITGLOBALS_H
#define GAME_RESETLEVELEXITGLOBALS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void ResetLevelExitState(void);

/* Expands the three basis rows `src` into the upper-left 3x3 of a 4x4. */
void Mtx33ToMtx44(Mtx44 dst, Vec src[3]);

/* Copies rows 0-2 of `src` into `dst[0..2]` and normalizes each. */
Vec *CopyMtx34ToVecRows(Vec *dst, Mtx44 src);

/* An orthonormal basis looking along `dir`, into rows 0-2 of `out`. */
MtxPtr BuildBasisFromDirection(Vec *dir, Mtx44 out);

f32 EvaluateEasingCurve(s32 type, f32 t, f32 duration);

#endif
