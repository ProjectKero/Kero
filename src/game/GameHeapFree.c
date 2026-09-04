#include <game/GameHeap.h>

/**
 * @note Address: 0x80128134
 * @note Size: 0xF8
 *
 * Real name: GameHeapFree, though real retail source calls it Z_Free (see
 * game/Z_Realloc.c's own doc comment: found via the corruption string
 * embedded in this function's own bad-magic branch, `lbl_801640A8` -
 * "Z_Free: freed a pointer (%08X) without ZONEID\n").
 *
 * `ptr` is an existing live allocation's data pointer, so `block = ptr -
 * 0x20` is its GameHeapBlock header (same convention as GameHeapAlloc's
 * own `header+0x20` data area and Z_Realloc's own `ptr - 0x20`). If
 * `block->magic` isn't the live 0x3A94 tag, reports corruption via
 * OSReport and returns immediately WITHOUT locking the mutex or touching
 * the heap at all - confirmed via disasm, matching Z_Realloc's own
 * analogous bad-magic branch (also inline, also skipping its own
 * lock/free). Otherwise locks g_gameHeapMutex, marks the block free
 * (flag = 0), and coalesces with both neighbors - the exact same shape as
 * Z_Realloc's own free-half (see that file's own comment for the shared
 * mechanics): absorbs `prev` backward if `prev->flag == 0`, then absorbs
 * `next` forward if `next->flag == 0`, fixing up g_gameHeap->firstFreeBlock
 * in either case if the removed block used to be the free-list head.
 *
 * TRUE 100% (raw_bytes_match confirmed, 0xF8/0xF8 bytes identical).
 */
void GameHeapFree(void *ptr) {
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
