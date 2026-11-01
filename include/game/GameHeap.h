#ifndef GAME_GAMEHEAP_H
#define GAME_GAMEHEAP_H

#include <dolphin/types.h>
#include "doom/z_zone.h"

/* Z_Malloc behind an inline. The allocators that go through it keep their size and the new block in
 * registers across its return the way the retail ones do; called directly, the registers come out
 * swapped. Returns NULL when the heap is full. */
static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/* Frees `p` and clears it. */
#define FREE(p) \
    { \
        Z_Free(p); \
        (p) = NULL; \
    }

/* Frees `p` when it is set and clears it (a statement: no trailing
 * semicolon needed, and no do-while wrapper, which would change the code). */
#define FREE_IF_USED(p) \
    if ((p) != NULL) { \
        Z_Free(p); \
        (p) = NULL; \
    }

#endif
