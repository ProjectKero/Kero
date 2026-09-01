#include <game/GameHeap.h>

/* real address 0x80128028, size 0x10C, 57.5% fuzzy match. Rounds size up to
 * 32 bytes, locks g_gameHeapMutex, first-fit-searches the free-block
 * circular list starting at g_gameHeap->sentinel.next (skipping any block
 * whose flag is nonzero - i.e. already allocated), splits the found block
 * if the leftover space exceeds 0x40 bytes (tagging the new remainder block
 * with the same 0x3A94 magic and splicing it into the list in the found
 * block's place), marks the found block in-use (flag=1) and re-tags its
 * magic, updates g_gameHeap->firstFreeBlock to the found block's next
 * pointer, unlocks the mutex, and returns a pointer to the block's data
 * area (header+0x20) or NULL if no block was big enough. Every branch,
 * struct field, and call confirmed via disasm - not a guess. Remaining gap
 * is real logic 100% but a bigger stack frame/register-allocation gap than
 * usual (retail keeps `needed` and `&sentinel` computed once up front in
 * dedicated callee-saved registers across the whole function, 0x20-byte
 * frame; our compile recomputes/reloads them in a couple of places instead,
 * 0x10-byte frame) - not chased further this pass (GameHeapAlloc was never
 * a required worklist entry, discovered as a bonus while landing
 * InitGameHeap). Called from RenderEngine_init. */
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
