#include "doom/z_zone.h"
#include <string.h>

/* The zone allocator's strings are .rodata in retail. */
#pragma readonly_strings on

#define ZONEID 0x3A94
#define MINFRAGMENT 64

/* Doom's Z_Malloc: a first-fit search from the start of the block list
 * that splits off any usable remainder. Fails without unlocking. */
static inline void *ZMalloc(u32 size) {
    s32 extra;
    memblock_t *start;
    memblock_t *rover;
    memblock_t *newblock;
    memblock_t *base;

    size = (size + 0x1F) & ~0x1F;
    OSLockMutex(&zoneMutex);
    size += sizeof(memblock_t);

    base = mainzone->blocklist.next;
    rover = base;
    start = &mainzone->blocklist;
    do {
        if (rover == start) {
            return NULL;
        }
        if (rover->flag) {
            base = rover = rover->next;
        } else {
            rover = rover->next;
        }
    } while (base->flag != 0 || base->size < size);

    extra = base->size - size;
    if (extra > MINFRAGMENT) {
        newblock = (memblock_t *) ((u8 *) base + size);
        newblock->size = extra;
        newblock->flag = 0;
        newblock->prev = base;
        newblock->id = ZONEID;
        newblock->next = base->next;
        newblock->next->prev = newblock;
        base->next = newblock;
        base->size = size;
    }

    base->flag = 1;
    base->id = ZONEID;
    mainzone->rover = base->next;
    OSUnlockMutex(&zoneMutex);
    return (u8 *) base + sizeof(memblock_t);
}

/* Doom's Z_Free: returns the block to the zone, merging it with free
 * neighbours. */
static inline void ZFree(void *ptr) {
    memblock_t *block;
    memblock_t *other;

    block = (memblock_t *) ((u8 *) ptr - sizeof(memblock_t));

    if (block->id != ZONEID) {
        OSReport("Z_Free: freed a pointer (%08X) without ZONEID\n", (u32) block);
        return;
    }

    OSLockMutex(&zoneMutex);
    block->flag = 0;

    other = block->prev;
    if (other->flag == 0) {
        other->size += block->size;
        other->next = block->next;
        other->next->prev = other;
        if (block == mainzone->rover) {
            mainzone->rover = other;
        }
        block = other;
    }

    other = block->next;
    if (other->flag == 0) {
        block->size += other->size;
        block->next = other->next;
        block->next->prev = block;
        if (other == mainzone->rover) {
            mainzone->rover = block;
        }
    }

    OSUnlockMutex(&zoneMutex);
}

/**
 * @note Address: 0x80127D5C
 * @note Size: 0x2CC
 *
 * Resizes an allocation. A big enough shrink splits the tail off in place
 * (merging it with a free successor); a small shrink changes nothing;
 * growing allocates a new block, copies the old contents and frees the
 * old block (ZMalloc/ZFree inlined). If the heap is full it reports
 * "can't reallocate" and returns NULL, still holding the heap's lock.
 *
 * The inlined ZMalloc gets the already-aligned size and aligns it again.
 *
 * NonMatching: the block pointer and ZMalloc's result trade registers
 * (r30/r31), and retail builds the result in r3 and copies it where this
 * build computes it in place (3 instructions).
 * @note Match: 97.21% (fuzzy) 54 (objcmp) 54 (rawdiff)
 */
void *Z_Realloc(void *ptr, s32 newSize) {
    memblock_t *block = (memblock_t *) ((u8 *) ptr - sizeof(memblock_t));
    u32 newAligned = (newSize + 0x1F) & ~0x1F;

    if (block->size < newAligned + 0x80) {
        void *result;

        if (newAligned < block->size) {
            return ptr;
        }

        result = ZMalloc(newAligned);
        if (result != NULL) {
            memcpy(result, ptr, block->size);
            ZFree(ptr);
        } else {
            OSReport("Z_Realloc: can't reallocate %dbytes to %dbytes\n", block->size, newAligned);
        }
        return result;
    } else {
        u32 needed;
        memblock_t *newBlock;
        memblock_t *oldNext;

        OSLockMutex(&zoneMutex);

        needed = newAligned + sizeof(memblock_t);
        newBlock = (memblock_t *) ((u8 *) ptr + newAligned);
        newBlock->size = block->size - needed;
        block->size = needed;
        newBlock->id = 0;
        newBlock->flag = 0;
        newBlock->prev = block;
        oldNext = block->next;
        newBlock->next = oldNext;
        block->next = newBlock;

        if (oldNext->flag == 0) {
            newBlock->size += oldNext->size;
            newBlock->next = oldNext->next;
            if (oldNext == mainzone->rover) {
                mainzone->rover = newBlock;
            }
        }
        newBlock->next->prev = newBlock;

        OSUnlockMutex(&zoneMutex);
        return ptr;
    }
}


/**
 * @note Address: 0x80128028
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * Doom's Z_Malloc (the heap is Doom's zone allocator with its own zone id,
 * ZONEID): allocates `size` bytes rounded up to 32. Like ZMalloc, which
 * Z_Realloc inlines, it returns NULL without unlocking the heap when full.
 */
void *Z_Malloc(u32 size) {
    s32 extra;
    memblock_t *start;
    memblock_t *rover;
    memblock_t *newblock;
    memblock_t *base;

    size = (size + 0x1F) & ~0x1F;
    OSLockMutex(&zoneMutex);
    size += sizeof(memblock_t);

    base = mainzone->blocklist.next;
    rover = base;
    start = &mainzone->blocklist;
    do {
        if (rover == start) {
            return NULL;
        }
        if (rover->flag) {
            base = rover = rover->next;
        } else {
            rover = rover->next;
        }
    } while (base->flag != 0 || base->size < size);

    extra = base->size - size;
    if (extra > MINFRAGMENT) {
        newblock = (memblock_t *) ((u8 *) base + size);
        newblock->size = extra;
        newblock->flag = 0;
        newblock->prev = base;
        newblock->id = ZONEID;
        newblock->next = base->next;
        newblock->next->prev = newblock;
        base->next = newblock;
        base->size = size;
    }

    base->flag = 1;
    base->id = ZONEID;
    mainzone->rover = base->next;
    OSUnlockMutex(&zoneMutex);
    return (u8 *) base + sizeof(memblock_t);
}


/**
 * @note Address: 0x80128134
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * Real name: Z_Free, though real retail source calls it Z_Free
 * (per the embedded corruption string "Z_Free: freed a pointer (%08X)
 * without ZONEID\n"). `ptr` is an existing live allocation's data
 * pointer, so `block = ptr - sizeof(memblock_t)` is its header. If
 * `block->id` isn't ZONEID, reports corruption via
 * OSReport and returns immediately without locking the mutex or
 * touching the heap. Otherwise locks zoneMutex, marks the block
 * free (flag = 0), and coalesces with both neighbors: absorbs `prev`
 * backward if `prev->flag == 0`, then absorbs `next` forward if
 * `next->flag == 0`, fixing up mainzone->rover in either
 * case if the removed block used to be the free-list head.
 */
void Z_Free(void *ptr) {
    ZFree(ptr);
}


memzone_t *mainzone;

/* Doom's system hook: the zone's memory, the arena up to 24MB, which it
 * takes from the OS. */
static inline u8 *I_ZoneBase(s32 *size) {
    u8 *base = OSGetArenaLo();
    void *arenaHi = OSGetArenaHi();
    void *newLo;

    *size = (u32) arenaHi - (u32) base;
    if (*size > 0x1800000) {
        newLo = (void *) ((((u32) base) & 0xFF000000) + 0x1800000);
        *size = (u32) newLo - (u32) base;
    } else {
        newLo = arenaHi;
    }
    OSSetArenaLo(newLo);
    return base;
}

/**
 * @note Address: 0x8012822C
 * @note Size: 0xB8
 * @note Match: 100%
 *
 * Reserves a chunk of the OS memory arena (from OSGetArenaLo() upward,
 * at most 0x1800000/24MB) for a custom free-list heap, moves the OS's
 * own ArenaLo past that reservation via OSSetArenaLo so the general-
 * purpose OSAlloc allocator can't also claim it, then initializes the
 * heap struct's blocklist/first-free-block circular list in place at
 * the reserved address and calls OSInitMutex on the shared heap mutex.
 * `size` is deliberately `s32`, not `u32`, despite always holding a
 * non-negative byte count - this affects MWCC's compare-instruction
 * choice and must not be "corrected" to unsigned.
 */
void Z_Init(void) {
    memzone_t *zone;
    s32 size;

    mainzone = (memzone_t *) I_ZoneBase(&size);
    mainzone->size = size;

    zone = mainzone;
    zone->blocklist.prev = &zone->firstBlock;
    zone->blocklist.next = &zone->firstBlock;
    zone->blocklist.flag = 1;
    zone->blocklist.id = 0;
    zone->blocklist.size = 0;

    zone->rover = &zone->firstBlock;

    zone->firstBlock.next = &zone->blocklist;
    zone->firstBlock.prev = &zone->blocklist;
    zone->firstBlock.flag = 0;
    zone->firstBlock.id = ZONEID;
    zone->firstBlock.size = zone->size - 0x40;

    OSInitMutex(&zoneMutex);
}
