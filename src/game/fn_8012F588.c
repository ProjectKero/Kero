#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8012F588.h"
#include "game/GameHeap.h"

/**
 * @note Address: 0x8012F588
 * @note Size: 0x104
 * @note Match: 79.1% (14 of 67 instructions differ)
 *
 * Previously fully-unclaimed. Constructor for the "IndexedElementArray"
 * struct family game/GetIndexedElementPtr.c/game/ResizeIndexedElementArray.c
 * already independently confirm (+0 stride, +4 capacity, +8 count, +0xC
 * chunk size, +0x14 base ptr) - ~13 real call sites project-wide, always
 * with 3 literal constants, e.g. `fn_8012F588(4, 0x200, 0x100)`
 * (game/MaybeFlushActorMarkerQueue.c's `trail`,
 * game/MaybeSpawnMarkerDecalSlot.c) and `fn_8012F588(0xC, 0x100, 0x40)`
 * (game/ChampionLevelState.c/game/SetupAimTurnState.c/
 * game/SetupBallisticPowerTurnState.c's own ctx+0x378 field) -
 * `AllocIndexedElementArray(stride, initialCapacity, chunkSize)`.
 *
 * Allocates the 0x18-byte struct itself via GameHeapAlloc, returning
 * NULL immediately on failure (no other work happens on that path -
 * NOT a separate early-return in the real source, but the whole rest
 * of the function nested inside a positive `rec != NULL` check, so it
 * falls straight through to the shared final return of `rec`). Zeroes
 * it, then sets `stride`(+0) from the 1st argument, `+0x10` (a 4th
 * field none of this struct family's other landed functions read -
 * this constructor's own "requested capacity" input, distinct from the
 * persistent `capacity`(+4) field below) from the 2nd argument, and
 * `chunkSize`(+0xC) from the 3rd; `count`(+8) is set to 0 explicitly
 * (redundant with the memset, matching retail's own real instruction
 * sequence exactly).
 *
 * The remainder is a shared "ensure buffer matches +0x10's requested
 * capacity" block (persistent `capacity`(+4) is still 0 from the
 * memset at this point, so this always takes the "needs a change"
 * branch on first construction - the `capacity == +0x10` skip path
 * only ever fires on some OTHER, not-yet-found caller of this same
 * shared block): frees any existing `basePtr`(+0x14) if present, sets
 * `capacity`(+4) to 0 (NOT `count` - confirmed via ground-truth disasm;
 * `count` is only ever touched at construction time in this specific
 * function), then if the requested `+0x10` is nonzero, allocates
 * `stride * +0x10` bytes for `basePtr` - on success sets `capacity` to
 * `+0x10` (buffer now live), on failure frees the whole struct and
 * returns NULL. If the requested `+0x10` was 0, `basePtr` stays NULL
 * (valid empty container, not a failure). The GameHeapAlloc result is
 * stored into `basePtr` BEFORE being checked, then re-loaded fresh
 * from the field for the NULL test (matches retail's real redundant
 * reload instruction, not just the call's own return register).
 * `capacity`/`+0x10` are compared/tested as unsigned (retail uses
 * cmplw/cmplwi here, not cmpw/cmpwi) even though both fields are
 * otherwise treated as plain s32 elsewhere in this same function.
 *
 * Remaining residual: the `+0x10==0` sub-case (basePtr set to NULL, no
 * allocation) compiles with a different branch/join shape than
 * retail's own equivalent path - tried the same goto-labeled-block
 * technique this struct family's sibling functions in
 * game/ResizeIndexedElementArray.c needed, without fully closing it;
 * not chased further given the size.
 */
void *fn_8012F588(s32 stride, s32 requestedCapacity, s32 chunkSize) {
    u8 *rec = (u8 *) GameHeapAlloc(0x18);

    if (rec != NULL) {
        s32 ok;

        memset(rec, 0, 0x18);
        *(s32 *) (rec + 0) = stride;
        *(s32 *) (rec + 0x10) = requestedCapacity;
        *(s32 *) (rec + 0xC) = chunkSize;
        *(s32 *) (rec + 8) = 0;

        if (*(u32 *) (rec + 4) == *(u32 *) (rec + 0x10)) {
            ok = 1;
            goto block_join;
        }

        if (*(void **) (rec + 0x14) != NULL) {
            GameHeapFree(*(void **) (rec + 0x14));
        }
        *(s32 *) (rec + 4) = 0;
        if (*(u32 *) (rec + 0x10) == 0) {
            *(void **) (rec + 0x14) = NULL;
            goto block_ok;
        }

        *(void **) (rec + 0x14) = GameHeapAlloc(*(s32 *) (rec + 0) * *(s32 *) (rec + 0x10));
        if (*(void **) (rec + 0x14) == NULL) {
            ok = 0;
            goto block_join;
        }
        *(s32 *) (rec + 4) = *(s32 *) (rec + 0x10);

block_ok:
        ok = 1;

block_join:
        if (!ok) {
            GameHeapFree(rec);
            rec = NULL;
        }
    }

    return rec;
}
