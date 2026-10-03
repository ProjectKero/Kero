#ifndef GAME_ALIGNEDVEC4_H
#define GAME_ALIGNEDVEC4_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* Four floats the game keeps 16-byte aligned (paired-single loads/stores). */
typedef struct AlignedVec4 {
    f32 v[4];
} AlignedVec4 __attribute__((aligned(16)));

/* A Vec the game keeps 16-byte aligned. */
typedef Vec AlignedVec __attribute__((aligned(16)));

#endif
