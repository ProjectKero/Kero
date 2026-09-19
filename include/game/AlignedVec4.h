#ifndef GAME_ALIGNEDVEC4_H
#define GAME_ALIGNEDVEC4_H

#include <dolphin/types.h>

/* Four floats the game keeps 16-byte aligned (paired-single loads/stores). */
typedef struct AlignedVec4 {
    f32 v[4];
} AlignedVec4 __attribute__((aligned(16)));

#endif
