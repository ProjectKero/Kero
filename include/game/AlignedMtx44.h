#ifndef GAME_ALIGNEDMTX44_H
#define GAME_ALIGNEDMTX44_H

#include <dolphin/mtx.h>

/* A 4x4 matrix the game keeps 16-byte aligned, on the stack too. The game
 * also copies plain Mtx44s through it, which on x86 would need them aligned
 * too (SSE moves), so the port leaves the alignment out. */
#ifdef KERO_PORT
typedef struct AlignedMtx44 {
    Mtx44 m;
} AlignedMtx44;
#else
typedef struct AlignedMtx44 {
    Mtx44 m;
} AlignedMtx44 __attribute__((aligned(16)));
#endif

#endif
