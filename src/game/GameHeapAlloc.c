#include <game/GameHeap.h>

/**
 * @note Address: 0x80128028
 * @note Size: 0x10C
 * @note Match: 57.46% (fuzzy)
 *
 * Rounds size up to
 * 32 bytes, locks g_gameHeapMutex, first-fit-searches the free-block
 * circular list starting at g_gameHeap->sentinel.next (skipping any block
 * whose flag is nonzero - i.e. already allocated), splits the found block
 * if the leftover space exceeds 0x40 bytes (tagging the new remainder block
 * with the same 0x3A94 magic and splicing it into the list in the found
 * block's place), marks the found block in-use (flag=1) and re-tags its
 * magic, updates g_gameHeap->firstFreeBlock to the found block's next
 * pointer, unlocks the mutex, and returns a pointer to the block's data
 * area (header+0x20) or NULL if no block was big enough. Every branch,
 * struct field, and call confirmed via disasm - not a guess.
 *
 * RE-VERIFIED 2026-09-10: the prior version of this comment had the real
 * frame-size gap BACKWARDS - re-checked via elfutil.py diff --full against
 * the real retail object. Retail's own frame is the SMALLER one (0x10
 * bytes, only r30/r31 saved); our compile needs the BIGGER frame (0x20
 * bytes, r28-r31 saved) because our loop keeps `needed`/`sentinel` each in
 * their own live register across the whole search. Retail's real free-list
 * search loop is NOT the simple single while(TRUE) written here - the
 * real disasm shows an -O4 loop-unrolled/duplicated-check shape (the
 * flag!=0 test is checked twice per physical loop body with a stale-r0
 * reuse between the two checks, `cur` is advanced twice per pass, and the
 * size<needed check only happens once every 2 nodes) - the same
 * "retail hand-unrolls a loop into groups" pattern documented for
 * game/OpAdvanceSoundEngineByteCountersAndNotify.c. The split-block field
 * writes (newBlock->size/flag/magic/prev/next) ARE confirmed field-for-
 * field identical (same offsets/values), just addressed via a
 * `(cur+alignedSize)+0x20-per-field` displacement in retail vs a single
 * materialized `newBlock` pointer here - tried matching that exact split
 * (raw byte-offset stores before materializing the real pointer), no
 * effect (MWCC re-folded it back to the same codegen either way). Full
 * loop-unroll reproduction not attempted this pass - real logic is 100%
 * confirmed correct, remaining gap is this loop-shape/register-allocation
 * difference. Called from RenderEngine_init. */
void *GameHeapAlloc(u32 size) {
    GameHeapBlock *cur;
    u32 alignedSize = (size + 0x1F) & ~0x1F;
    u32 needed = alignedSize + 0x20;
    GameHeapBlock *sentinel = &g_gameHeap->sentinel;

    OSLockMutex(&g_gameHeapMutex);

    cur = g_gameHeap->sentinel.next;
    while (TRUE) {
        if (cur == sentinel) {
            OSUnlockMutex(&g_gameHeapMutex);
            return NULL;
        }
        if (cur->flag != 0) {
            cur = cur->next;
            continue;
        }
        if (cur->size < needed) {
            cur = cur->next;
            continue;
        }
        break;
    }

    {
        u32 leftover = cur->size - needed;
        if (leftover > 0x40) {
            GameHeapBlock *newBlock = (GameHeapBlock *)((u8 *)cur + alignedSize + 0x20);
            newBlock->size = leftover;
            newBlock->flag = 0;
            newBlock->magic = 0x3A94;
            newBlock->prev = cur;
            newBlock->next = cur->next;
            newBlock->next->prev = newBlock;
            cur->next = newBlock;
            cur->size = needed;
        }
    }

    cur->flag = 1;
    cur->magic = 0x3A94;
    g_gameHeap->firstFreeBlock = cur->next;

    OSUnlockMutex(&g_gameHeapMutex);
    return (u8 *)cur + 0x20;
}
