#ifndef GAME_CAMERAMATRICES_H
#define GAME_CAMERAMATRICES_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/BuildSideBasisFromDirection.h"

void BuildReflectionMtx(AlignedMtx44 *out, f32 *plane);

/* SetSceneCameraLookAt for a DirectionBasis: aims `basis` from `eye` at
 * `target` with `up` as the up hint. Returns FALSE (leaving it alone) when
 * they coincide or `up` cannot be made perpendicular. */
BOOL SetDirectionBasisLookAt(DirectionBasis *basis, Vec *eye, Vec *target, Vec *up);

/* A view matrix at `eye` looking at `target`, with `up` as the up hint;
 * FALSE (and `m` untouched) if eye and target coincide. */
BOOL BuildLookAtMtx44(Mtx44 m, Vec *eye, Vec *target, Vec *up);

void *RotXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle);
void *RotZToMtx44(Mtx44 dst, f32 angle);
void *RotYToMtx44(Mtx44 dst, f32 angle);
void *RotXToMtx44(Mtx44 dst, f32 angle);
void *RotZXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle, f32 zAngle);
void *RotYXZToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle, f32 zAngle);
Mtx44Ptr AxisAngleToMtx44(Mtx44 dst, Vec *axis, f32 angle);
void InverseAffineMtx44(Mtx44 dst, Mtx44 src);

#endif
