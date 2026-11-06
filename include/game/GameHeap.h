#ifndef GAME_GAMEHEAP_H
#define GAME_GAMEHEAP_H

#include <dolphin/types.h>
#include "doom/z_zone.h"

/* Allocates `size` bytes from the game heap (Z_Malloc). Returns NULL when the heap is full. */
static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/* Frees `p` and clears it. */
#define FREE(p) \
    { \
        Z_Free(p); \
        (p) = NULL; \
    }

/* Frees `p` when it is set and clears it (a plain if statement: no trailing
 * semicolon needed). */
#define FREE_IF_USED(p) \
    if ((p) != NULL) { \
        Z_Free(p); \
        (p) = NULL; \
    }

#endif
