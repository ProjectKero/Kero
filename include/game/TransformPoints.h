#ifndef GAME_TRANSFORMPOINTS_H
#define GAME_TRANSFORMPOINTS_H

#include <dolphin/types.h>

void TransformPoints(void *mtx, void *dst, void *src, s32 count);

void TransformAndNormalizeVectors(void *mtx, void *dst, void *src, s32 count);

void RotateVectors(void *mtx, void *dst, void *src, s32 count);

void TransformPoint(void *dst, void *pt, void *mtx);

#endif
