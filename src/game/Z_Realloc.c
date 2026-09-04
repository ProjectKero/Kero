#include <game/GameHeap.h>
#include <string.h>

/**
 * @note Address: 0x80127D5C
 * @note Size: 0x2CC
 *
 * Real name confirmed via its own OSReport error string at `lbl_801640D8`:
 * "Z_Realloc: can't reallocate %dbytes to %dbytes\n" (the sibling
 * corruption-warning string at `lbl_801640A8` - "Z_Free: freed a pointer
 * (%08X) without ZONEID\n" - likewise confirms the still-unlanded
 * `GameHeapFree` (see game/GameHeap.h) is really named `Z_Free`, though
 * that rename isn't applied here since it isn't independently decompiled
 * yet). The game's custom heap allocator (see game/GameHeapAlloc.c) is
 * apparently really called the "Zone" allocator, hence the `Z_` prefix.
 *
 * `ptr` is an existing live allocation's data pointer (so `block = ptr -
 * 0x20` is its GameHeapBlock header, same convention as GameHeapAlloc's
 * own `header+0x20` data area). `newSize` is rounded up to the next
 * multiple of 0x20 (`newAligned`) exactly like GameHeapAlloc's own size
 * rounding. Three cases, checked in this order:
 *
 * 1. `block->size >= newAligned + 0x80`: there's enough slack to shrink
 *    the block in place. Splits off everything past `newAligned` bytes
 *    into a brand new free block spliced right after `block` in its
 *    doubly-linked chain, coalescing it with the following block if that
 *    one is already free (`flag == 0`) - same coalesce shape as the
 *    free-list mechanics `GameHeapAlloc`/`GameHeapFree` presumably share.
 *    Returns `ptr` unchanged (no data ever moves).
 * 2. Otherwise, if `newAligned < block->size` (shrinking, but not enough
 *    to be worth splitting a new block off): no-op, returns `ptr`
 *    unchanged.
 * 3. Otherwise (`newAligned >= block->size`, i.e. growing or exactly
 *    unchanged): locks the heap and does a first-fit search over the
 *    free list starting at `g_gameHeap->sentinel.next` - the *exact*
 *    same loop shape as `GameHeapAlloc`'s own search (splitting the
 *    found block if its own leftover exceeds 0x40 bytes, marking it
 *    busy/tagging its magic, advancing `g_gameHeap->firstFreeBlock`). If
 *    a block is found, copies `block->size` bytes (the OLD block's full
 *    size, not just the caller's original requested size - a real,
 *    harmless overcopy since the new block is always at least as big)
 *    from `ptr` into the new block's data area via `memcpy`, then either
 *    reports corruption (`lbl_801640A8`, does NOT free the old block) if
 *    `block->magic != 0x3A94`, or - the normal case - frees `block` back
 *    into the heap (unlinking/coalescing with both neighbors, same
 *    shape as the in-place-split path above) and returns the new data
 *    pointer. If no free block is big enough, reports the
 *    `lbl_801640D8` error above and returns NULL.
 *
 * NOTE - a genuine retail bug, faithfully preserved: unlike every other
 * exit path in this function (and unlike GameHeapAlloc's own "not found"
 * path), the case-3 "no free block big enough" failure returns NULL
 * WITHOUT ever calling OSUnlockMutex - confirmed via disasm, there is no
 * `bl OSUnlockMutex` anywhere between the lock at the top of case 3 and
 * the `OSReport`+return at the bottom of that failure path. This leaks
 * the mutex locked forever on that one failure path in retail itself.
 *
 * CORRECTED 2026-09-03: this file previously claimed "TRUE 100%" here -
 * that claim was verified FALSE (166/227 raw diffs via elfutil.py
 * against the real retail object, independently cross-checked against
 * raw DOL bytes directly at 0x80127D5C to rule out a stale-extraction
 * false positive). The control flow diverges immediately after the
 * size-rounding prologue (a `bge`/opposite-branch-target mismatch, not
 * a register/scheduling residual) - the logic below is NOT confirmed
 * correct and needs real re-investigation, not just a codegen fix.
 * Despite looking, on paper, more convoluted than GameHeapAlloc's own
 * simple search-loop shape (that one keeps a single cursor; this
 * function's real disasm appeared to keep a second lagging register
 * tracking "the node currently being tested"), MWCC's own -O4 loop
 * restructuring reproduces retail's exact shape from the plain while-loop
 * written below - no manual restructuring needed. Confirmed sole caller:
 * game/ShrinkIndexedElementArray.c's MaybeShrinkIndexedElementArray, for
 * the shrink case only (own comment notes no bl caller independently
 * found for that file either, but this function itself handles grow too
 * - see the case-3 free-list search above).
 */
void *Z_Realloc(void *ptr, s32 newSize) {
    GameHeapBlock *block = (GameHeapBlock *) ((u8 *) ptr - 0x20);
    u32 newAligned = (newSize + 0x1F) & ~0x1F;

    if (block->size >= newAligned + 0x80) {
        u32 needed = newAligned + 0x20;
        GameHeapBlock *newBlock = (GameHeapBlock *) ((u8 *) ptr + newAligned);
        GameHeapBlock *oldNext;

        OSLockMutex(&g_gameHeapMutex);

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

    if (newAligned < block->size) {
        return ptr;
    }

    {
        u32 needed = newAligned + 0x20;
        GameHeapBlock *sentinel = &g_gameHeap->sentinel;
        GameHeapBlock *cur = sentinel->next;
        void *result;

        OSLockMutex(&g_gameHeapMutex);

        while (TRUE) {
            if (cur == sentinel) {
                cur = NULL;
                break;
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

        if (cur == NULL) {
            /* Real retail bug: no OSUnlockMutex on this path - see the
             * doc comment above. */
            OSReport("Z_Realloc: can't reallocate %dbytes to %dbytes\n", block->size, newAligned);
            return NULL;
        }

        {
            u32 leftover = cur->size - needed;
            if (leftover > 0x40) {
                GameHeapBlock *splitBlock = (GameHeapBlock *) ((u8 *) cur + newAligned + 0x20);
                splitBlock->size = leftover;
                splitBlock->flag = 0;
                splitBlock->magic = 0x3A94;
                splitBlock->prev = cur;
                splitBlock->next = cur->next;
                splitBlock->next->prev = splitBlock;
                cur->next = splitBlock;
                cur->size = needed;
            }
        }

        cur->flag = 1;
        cur->magic = 0x3A94;
        g_gameHeap->firstFreeBlock = cur->next;
        OSUnlockMutex(&g_gameHeapMutex);
        result = (u8 *) cur + 0x20;

        memcpy(result, ptr, block->size);

        if (block->magic != 0x3A94) {
            OSReport("Z_Free: freed a pointer (%08X) without ZONEID\n", (u32) block);
            return result;
        }

        OSLockMutex(&g_gameHeapMutex);
        block->flag = 0;
        {
            GameHeapBlock *prev = block->prev;
            if (prev->flag == 0) {
                /* Coalesce backward: prev absorbs block. */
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
                /* Coalesce forward: block absorbs next. */
                block->size += next->size;
                block->next = next->next;
                block->next->prev = block;
                if (next == g_gameHeap->firstFreeBlock) {
                    g_gameHeap->firstFreeBlock = block;
                }
            }
        }
        OSUnlockMutex(&g_gameHeapMutex);

        return result;
    }
}
