#ifndef GAME_PLAINMTX44_H
#define GAME_PLAINMTX44_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* A 4x4 matrix on the stack without the 16-byte alignment AlignedMtx44 gives
 * it; assigning one copies it word by word. */
typedef struct PlainMtx44 {
    Mtx44 m;
} PlainMtx44;

#endif
