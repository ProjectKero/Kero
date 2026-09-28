#ifndef GAME_ALIGNEDQUATERNION_H
#define GAME_ALIGNEDQUATERNION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A quaternion kept 16-byte aligned. */
typedef Quaternion AlignedQuaternion __attribute__((aligned(16)));

#endif
