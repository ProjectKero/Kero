#ifndef GAME_MTX44_H
#define GAME_MTX44_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Real 2nd-vs-1st-arg question doesn't apply - only ever called with a
 * single Mtx44 argument, right after GetChannelMtx(1, mtx) - see
 * GetInverseViewRotation's own sibling call sequence and game/DrawPlayerMarkerBillboard.c's
 * own top comment. */
void TransposeMtx44InPlace(Mtx44 mtx);

void TransformPoints(void *mtx, void *dst, void *src, s32 count);

void TransformAndNormalizeVectors(void *mtx, void *dst, void *src, s32 count);

void RotateVectors(void *mtx, void *dst, void *src, s32 count);

void TransformPoint(void *dst, void *pt, void *mtx);

void ScaleMtx44Rows3(void *outMtx, void *scale);
void ScaleMtx44ByAxisVec(void *outMtx, void *scale);

void RotatePoint(void *dst, void *src, void *mtx);

void TransposeMtx44(Mtx44 dst, Mtx44 src);

void ConcatMtx44(void *dst, void *rowSrc, void *heldMtx);

/* 0.0f, never written: the math helpers' zero, e.g. a squared length of
 * exactly this skips the rsqrt. */
extern const f32 kZeroFloat;

void Mtx44Identity(Mtx44 dst);

#endif
