#ifndef DOOM_Z_ZONE_H
#define DOOM_Z_ZONE_H

#include <dolphin/types.h>
#include <dolphin/os.h>

/* Doom's zone memory allocator (z_zone.c), adapted by the game: blocks
 * carry an in-use flag instead of Doom's user pointer and purge tag, and a
 * mutex guards the zone. */

typedef struct memblock_s {
    /* 0x00 */ u32 size;               /* including this header */
    /* 0x04 */ u16 flag;               /* nonzero while allocated */
    /* 0x06 */ u16 id;                 /* ZONEID */
    /* 0x08 */ struct memblock_s *prev;
    /* 0x0C */ struct memblock_s *next;
    /* 0x10 */ u8 pad[0x10];
} memblock_t; /* size 0x20 */

typedef struct memzone_s {
    /* 0x00 */ u32 size;               /* total bytes in the zone */
    /* 0x04 */ u8 pad04[0x8];
    /* 0x0C */ memblock_t *rover;      /* where the next search starts */
    /* 0x10 */ memblock_t blocklist;   /* head/tail sentinel of the block list */
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ memblock_t firstBlock;
} memzone_t;

extern OSMutex zoneMutex;
extern memzone_t *mainzone;

void Z_Init(void);
void *Z_Malloc(u32 size);
void Z_Free(void *ptr);
void *Z_Realloc(void *ptr, s32 newSize);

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
