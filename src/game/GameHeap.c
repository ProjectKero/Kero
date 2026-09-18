#include <game/GameHeap.h>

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
