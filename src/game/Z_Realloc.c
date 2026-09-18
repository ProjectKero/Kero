#include <game/GameHeap.h>
#include <string.h>

/**
 * @note Address: 0x80127D5C
 * @note Size: 0x2CC
 * @note Match: 78.46% (fuzzy)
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
 * that claim was verified FALSE (166/227 mismatches via objdiff-cli,
 * 168/227 real raw_bytes_match diffs against the real retail object).
 * RE-INVESTIGATED 2026-09-05, from scratch, via elfutil.py raw_symbol_bytes
 * + capstone disasm of the real retail .o (not just objdiff-cli's display)
 * to trace every real branch target address by hand. Found and fixed 2
 * genuine control-flow/structure bugs (not codegen tie-breaks):
 * (1) case 1 (shrink-split) was written as the FIRST `if` in source, but
 *     retail's real branch target (`bge`, jumping past a huge amount of
 *     code all the way to the end of the function, right before the
 *     shared epilogue) shows it's actually the compiler's ELSE-branch
 *     layout for an `if (block->size < newAligned+0x80) {...} else
 *     {case1}` - i.e. case 1 needed to be the textual `else`, not the
 *     first `if`, for MWCC's -O4 block-layout to place it out-of-line the
 *     way retail's own compile did. Fixed by swapping the whole
 *     if/else's polarity (case 2+3 now the `if` body, case 1 the `else`).
 * (2) the case-3 "no free block found" check was written as an early
 *     `if (cur == NULL) { report; return NULL; }` BEFORE the
 *     split/mark-busy/unlock logic - but retail's real bytes show the
 *     not-found path jumps PAST all of that logic straight to a SHARED
 *     merge point that tests the computed `result` pointer instead (i.e.
 *     `if (found) { ...split/mark-busy/unlock...; result = data ptr; }
 *     else { result = NULL; } if (result == NULL) { report; return
 *     NULL; }` - confirmed via retail's own `li r3,0; b 0x11c` jumping
 *     directly into the middle of the merged `addi r3,r30,0x20 /
 *     cmplwi r3,0` sequence, skipping the split logic entirely on the
 *     not-found path). Fixed by moving the split/busy/unlock logic and
 *     `cur==NULL` test into an if/else that both assign a shared
 *     `result` local, checked once afterward.
 * These 2 fixes take raw_bytes_match from 168 down to 130 real diffs, and
 * make the function's total compiled SIZE byte-for-byte identical to
 * retail's real 0x2CC (was 0x2C / 44 bytes short before). Every remaining
 * diff was manually cross-checked instruction-by-instruction against a
 * fresh retail disasm and is ONLY a register-number/instruction-scheduling
 * tie-break (our compile keeps 6 callee-saved regs r26-r31 across the
 * function; retail keeps only 5, r27-r31, by leaving `&g_gameHeap->sentinel`
 * in a plain volatile register for the search loop's duration since the
 * loop itself makes no calls) - same accepted-residual class as
 * GameHeapAlloc's own documented register-allocation gap in this same
 * file cluster. Several source variants were tried to close this (moving
 * `needed`/`sentinel`/`newBlock` declarations before/after the
 * OSLockMutex call, an equivalent redundant-recompute expression for
 * `needed`, an explicit `goto`-based merge instead of if/else) - none
 * changed the register count; not chased further. Despite looking, on
 * paper, more convoluted than GameHeapAlloc's own simple search-loop shape
 * (that one keeps a single cursor; this function's real disasm keeps a
 * second lagging register tracking "the node currently being tested"),
 * MWCC's own -O4 loop restructuring reproduces retail's exact loop shape
 * from the plain while-loop written below - no manual restructuring
 * needed there. Confirmed sole caller: game/ResizeIndexedElementArray.c's
 * MaybeShrinkIndexedElementArray, for the shrink case only (own comment
 * notes no bl caller independently found for that file either, but this
 * function itself handles grow too - see the case-3 free-list search
 * above).
 */
void *Z_Realloc(void *ptr, s32 newSize) {
    GameHeapBlock *block = (GameHeapBlock *) ((u8 *) ptr - 0x20);
    u32 newAligned = (newSize + 0x1F) & ~0x1F;

    if (block->size < newAligned + 0x80) {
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
                result = NULL;
            } else {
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
            }

            if (result == NULL) {
                /* Real retail bug: no OSUnlockMutex on this path - see the
                 * doc comment above. */
                OSReport("Z_Realloc: can't reallocate %dbytes to %dbytes\n", block->size, newAligned);
                return NULL;
            }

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
