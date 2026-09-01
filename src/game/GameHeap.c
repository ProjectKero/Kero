#include <game/GameHeap.h>

GameHeap *g_gameHeap;

/* real address 0x8012822C, size 0xB8. TRUE 100% (raw_bytes_match:
 * IDENTICAL). Reserves a chunk of the OS memory arena (from OSGetArenaLo()
 * upward, at most 0x1800000/24MB) for a custom free-list heap, moves the
 * OS's own ArenaLo past that reservation via OSSetArenaLo so the general-
 * purpose OSAlloc allocator can't also claim it, then initializes the heap
 * struct's sentinel/first-free-block circular list in place at the
 * reserved address and calls OSInitMutex on the shared heap mutex.
 * Confirmed via disasm - not a guess. `heap = g_gameHeap;` mid-function (a
 * re-read of the global just written) is real, not a simplification error -
 * matches retail's own reload, confirmed via ground-truth disasm
 * (objdiff-cli's pretty-printed register names can relabel registers for
 * readability and looked like retail avoided the reload - that was a
 * display artifact, not the real bytes). `size` is declared `s32`
 * (signed), not `u32`, despite always holding a non-negative byte count -
 * six different explicit-unsigned-cast/comparison rewrites all failed to
 * reproduce retail's `cmplw` (unsigned compare) instruction while `size`
 * was typed `u32`; the isolated permuter (tools/permuter_work/InitGameHeap)
 * found in ~270 iterations that declaring it signed instead is what
 * actually flips MWCC's chosen compare instruction - confirmed empirically,
 * not obvious from first principles, don't second-guess it. */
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
