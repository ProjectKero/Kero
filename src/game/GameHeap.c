#include <game/GameHeap.h>
#include <string.h>

/* The zone allocator's strings are .rodata in retail. */
#pragma readonly_strings on

/* Doom's Z_Malloc: a first-fit search from the start of the block list
 * that splits off any usable remainder. Fails without unlocking. */
static inline void *ZMalloc(u32 size) {
    GameHeapBlock *rover;
    GameHeapBlock *newblock;
    GameHeapBlock *base;
    s32 extra;

    size = (size + 0x1F) & ~0x1F;
    OSLockMutex(&g_gameHeapMutex);
    size += sizeof(GameHeapBlock);

    base = g_gameHeap->sentinel.next;
    rover = base;
    do {
        if (rover == &g_gameHeap->sentinel) {
            return NULL;
        }
        if (rover->flag) {
            base = rover = rover->next;
        } else {
            rover = rover->next;
        }
    } while (base->flag != 0 || base->size < size);

    extra = base->size - size;
    if (extra > 0x40) {
        newblock = (GameHeapBlock *) ((u8 *) base + size);
        newblock->size = extra;
        newblock->flag = 0;
        newblock->prev = base;
        newblock->magic = 0x3A94;
        newblock->next = base->next;
        newblock->next->prev = newblock;
        base->next = newblock;
        base->size = size;
    }

    base->flag = 1;
    base->magic = 0x3A94;
    g_gameHeap->firstFreeBlock = base->next;
    OSUnlockMutex(&g_gameHeapMutex);
    return (u8 *) base + sizeof(GameHeapBlock);
}

/* Doom's Z_Free: returns the block to the zone, merging it with free
 * neighbours. */
static inline void ZFree(void *ptr) {
    GameHeapBlock *block = (GameHeapBlock *) ((u8 *) ptr - 0x20);

    if (block->magic != 0x3A94) {
        OSReport("Z_Free: freed a pointer (%08X) without ZONEID\n", (u32) block);
        return;
    }

    OSLockMutex(&g_gameHeapMutex);
    block->flag = 0;

    {
        GameHeapBlock *prev = block->prev;
        if (prev->flag == 0) {
            prev->size += block->size;
            prev->next = block->next;
            prev->next->prev = prev;
            if (block == g_gameHeap->firstFreeBlock) {
                g_gameHeap->firstFreeBlock = prev;
            }
            block = prev;
        }
    }
    {
        GameHeapBlock *next = block->next;
        if (next->flag == 0) {
            block->size += next->size;
            block->next = next->next;
            block->next->prev = block;
            if (next == g_gameHeap->firstFreeBlock) {
                g_gameHeap->firstFreeBlock = block;
            }
        }
    }

    OSUnlockMutex(&g_gameHeapMutex);
}

/**
 * @note Address: 0x80127D5C
 * @note Size: 0x2CC
 * @note Match: 88.76% (fuzzy)
 *
 * Resizes an allocation. A big enough shrink splits the tail off in place
 * (merging it with a free successor); a small shrink changes nothing;
 * growing allocates a new block, copies the old contents and frees the
 * old block (ZMalloc/ZFree inlined). If the heap is full it reports
 * "can't reallocate" and returns NULL, still holding the heap's lock.
 *
 * The inlined ZMalloc gets the already-aligned size and aligns it again.
 *
 * NonMatching: the block pointer and ZMalloc's rover trade registers
 * (r30/r31), as do its size and sentinel (r4/r5).
 */
void *Z_Realloc(void *ptr, s32 newSize) {
    GameHeapBlock *block = (GameHeapBlock *) ((u8 *) ptr - 0x20);
    u32 newAligned = (newSize + 0x1F) & ~0x1F;

    if (block->size < newAligned + 0x80) {
        void *result;

        if (newAligned < block->size) {
            return ptr;
        }

        result = ZMalloc(newAligned);
        if (result == NULL) {
            OSReport("Z_Realloc: can't reallocate %dbytes to %dbytes\n", block->size, newAligned);
            return NULL;
        }

        memcpy(result, ptr, block->size);
        ZFree(ptr);
        return result;
    } else {
        u32 needed;
        GameHeapBlock *newBlock;
        GameHeapBlock *oldNext;

        OSLockMutex(&g_gameHeapMutex);

        needed = newAligned + 0x20;
        newBlock = (GameHeapBlock *) ((u8 *) ptr + newAligned);
        newBlock->size = block->size - needed;
        block->size = needed;
        newBlock->flag = 0;
        newBlock->magic = 0;
        newBlock->prev = block;
        oldNext = block->next;
        newBlock->next = oldNext;
        block->next = newBlock;

        if (oldNext->flag == 0) {
            newBlock->size += oldNext->size;
            newBlock->next = oldNext->next;
            if (oldNext == g_gameHeap->firstFreeBlock) {
                g_gameHeap->firstFreeBlock = newBlock;
            }
        }
        newBlock->next->prev = newBlock;

        OSUnlockMutex(&g_gameHeapMutex);
        return ptr;
    }
}

/* ---- formerly game/GameHeapAlloc.c (same retail translation unit) ---- */

/**
 * @note Address: 0x80128028
 * @note Size: 0x10C
 * @note Match: 100.00% (fuzzy)
 *
 * Doom's Z_Malloc (the heap is Doom's zone allocator with its own zone id,
 * 0x3A94): allocates `size` bytes rounded up to 32. Like ZMalloc, which
 * Z_Realloc inlines, it returns NULL without unlocking the heap when full.
 */
void *GameHeapAlloc(u32 size) {
    GameHeapBlock *rover;
    GameHeapBlock *newblock;
    GameHeapBlock *base;
    s32 extra;

    size = (size + 0x1F) & ~0x1F;
    OSLockMutex(&g_gameHeapMutex);
    size += sizeof(GameHeapBlock);

    base = g_gameHeap->sentinel.next;
    rover = base;
    do {
        if (rover == &g_gameHeap->sentinel) {
            return NULL;
        }
        if (rover->flag) {
            base = rover = rover->next;
        } else {
            rover = rover->next;
        }
    } while (base->flag != 0 || base->size < size);

    extra = base->size - size;
    if (extra > 0x40) {
        newblock = (GameHeapBlock *) ((u8 *) base + size);
        newblock->size = extra;
        newblock->flag = 0;
        newblock->prev = base;
        newblock->magic = 0x3A94;
        newblock->next = base->next;
        newblock->next->prev = newblock;
        base->next = newblock;
        base->size = size;
    }

    base->flag = 1;
    base->magic = 0x3A94;
    g_gameHeap->firstFreeBlock = base->next;
    OSUnlockMutex(&g_gameHeapMutex);
    return (u8 *) base + sizeof(GameHeapBlock);
}

/* ---- formerly game/GameHeapFree.c (same retail translation unit) ---- */

/**
 * @note Address: 0x80128134
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Real name: GameHeapFree, though real retail source calls it Z_Free
 * (per the embedded corruption string "Z_Free: freed a pointer (%08X)
 * without ZONEID\n"). `ptr` is an existing live allocation's data
 * pointer, so `block = ptr - 0x20` is its GameHeapBlock header. If
 * `block->magic` isn't the live 0x3A94 tag, reports corruption via
 * OSReport and returns immediately without locking the mutex or
 * touching the heap. Otherwise locks g_gameHeapMutex, marks the block
 * free (flag = 0), and coalesces with both neighbors: absorbs `prev`
 * backward if `prev->flag == 0`, then absorbs `next` forward if
 * `next->flag == 0`, fixing up g_gameHeap->firstFreeBlock in either
 * case if the removed block used to be the free-list head.
 */
void GameHeapFree(void *ptr) {
    ZFree(ptr);
}

/* ---- formerly game/GameHeap.c (same retail translation unit) ---- */

GameHeap *g_gameHeap;

/**
 * @note Address: 0x8012822C
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Reserves a chunk of the OS memory arena (from OSGetArenaLo() upward,
 * at most 0x1800000/24MB) for a custom free-list heap, moves the OS's
 * own ArenaLo past that reservation via OSSetArenaLo so the general-
 * purpose OSAlloc allocator can't also claim it, then initializes the
 * heap struct's sentinel/first-free-block circular list in place at
 * the reserved address and calls OSInitMutex on the shared heap mutex.
 * `size` is deliberately `s32`, not `u32`, despite always holding a
 * non-negative byte count - this affects MWCC's compare-instruction
 * choice and must not be "corrected" to unsigned.
 */
void InitGameHeap(void) {
    GameHeap *heap = (GameHeap *)OSGetArenaLo();
    void *arenaHi = OSGetArenaHi();
    s32 size = (u32)arenaHi - (u32)heap;
    void *newLo;

    if (size > 0x1800000) {
        newLo = (void *)((((u32)heap) & 0xFF000000) + 0x1800000);
        size = (u32)newLo - (u32)heap;
    } else {
        newLo = arenaHi;
    }
    OSSetArenaLo(newLo);

    g_gameHeap = heap;
    heap->size = size;

    heap = g_gameHeap;
    heap->sentinel.prev = &heap->firstBlock;
    heap->sentinel.next = &heap->firstBlock;
    heap->sentinel.flag = 1;
    heap->sentinel.magic = 0;
    heap->sentinel.size = 0;

    heap->firstFreeBlock = &heap->firstBlock;

    heap->firstBlock.next = &heap->sentinel;
    heap->firstBlock.prev = &heap->sentinel;
    heap->firstBlock.flag = 0;
    heap->firstBlock.magic = 0x3A94;
    heap->firstBlock.size = heap->size - 0x40;

    OSInitMutex(&g_gameHeapMutex);
}
