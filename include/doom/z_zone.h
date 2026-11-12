#ifndef DOOM_Z_ZONE_H
#define DOOM_Z_ZONE_H

#include <dolphin/types.h>
#include <dolphin/os.h>

/* Doom's zone memory allocator (z_zone.c), adapted by the game: blocks
 * carry an in-use flag instead of Doom's user pointer and purge tag, and a
 * mutex guards the zone. */

/* The most of the arena the zone takes. A 64-bit build's structures are
 * bigger, so it gets more. */
#ifdef KERO_PORT_64BIT
#define ZONE_MAX_SIZE 0x6000000
#else
#define ZONE_MAX_SIZE 0x1800000
#endif

typedef struct memblock_s {
    /* 0x00 */ u32 size;               /* including this header */
    /* 0x04 */ u16 flag;               /* nonzero while allocated */
    /* 0x06 */ u16 id;                 /* ZONEID */
    /* 0x08 */ struct memblock_s *prev;
    /* 0x0C */ struct memblock_s *next;
    /* 0x10 */ u8 pad[0x18 - 2 * sizeof(struct memblock_s *)]; /* to 0x20, keeping blocks aligned */
} memblock_t; /* size 0x20 */

typedef struct memzone_s {
    /* 0x00 */ u32 size;               /* total bytes in the zone */
#ifdef KERO_PORT_64BIT
    u8 pad04[0x4]; /* keeps firstBlock, and so every block, 32-byte aligned */
#else
    /* 0x04 */ u8 pad04[0x8];
#endif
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

#endif
