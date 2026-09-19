#ifndef GAME_ALIGNEDMTX44_H
#define GAME_ALIGNEDMTX44_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A 4x4 matrix the game keeps 16-byte aligned (on the stack this gives the
 * clrlwi/subfic/stwux frame realignment prologue). */
typedef struct AlignedMtx44 {
    Mtx44 m;
} AlignedMtx44 __attribute__((aligned(16)));

#endif
