#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/GameHeap.h"
#include "game/fn_80134BC4.h"

/**
 * @note Address: 0x80134BC4
 * @note Size: 0xB0
 *
 * Real body of the "bind an actor-event record pool to its course/
 * state's shared bytecode container" step already documented in
 * include/game/ActorEventRecord.h's own top comment. NOTE: despite
 * this file's existing header typing the first parameter as
 * `ActorEventRecord *`, the fields this function actually touches
 * (+0x0/+0x4/+0x8/+0xC/+0x10/+0x52E/+0x530) do NOT match that per-
 * record struct's own layout (whose +0x4/+0xC are `codeIndex`/
 * `field0xC`, plain scratch scalars, not pointers) - `owner` here is
 * really the SEPARATE container object that HOLDS the ActorEventRecord
 * array at +0x530 (count at +0x52E), confirmed by this function's own
 * loop at the end. Kept as raw offset casts rather than widening
 * either struct on this single function's evidence; a proper
 * `ActorEventContainer` type is a good follow-up.
 *
 * Frees `owner`'s own previous blob (if any), installs the new one,
 * and re-derives 4 cached pointers into it: +0xC = &offsetTable[0]
 * (blob+4), +0x10 = entryCount (blob's own leading u32), +0x4 =
 * &codes[0] (right after the offset table and the codeWordCount
 * u32), +0x8 = a 3rd resolved-offset table 8 bytes past the codes
 * array (padded to a 4-byte multiple). Finally zeroes the +0x0 field
 * of every record in the pool (owner's own +0x530 array, stride
 * 0x42C), invalidating any previously-cached bindings.
 *
 * Confirmed callers: game/ResolveCourseHandle.c, as
 * `fn_80134BC4(scene->eventRecords, blob)`.
 *
 * @note Match: 95.23% (fuzzy) - closed a 61->4/45-insn gap via 3
 * register-tiebreak levers: (1) NOT caching the record-array trip
 * count in a local (retail re-reads owner->0x52E every iteration,
 * which also stopped the loop from being 8x-unrolled); (2) retyping
 * both parameters directly to `u8 *` instead of adding cast-locals;
 * (3) mutating `b` itself in place to walk past the offset table
 * (matching retail's own register reuse) instead of introducing a
 * separate `afterOffsetTable` local. Remaining 4/45 residual is a
 * register-materialization tie-break in the final `afterCodes + 8`
 * store, not chased further this pass.
 */
void fn_80134BC4(u8 *owner, u8 *b) {
    u32 codeWordCount;
    u8 *afterCodes;
    s32 i;

    if (*(void **) owner != NULL) {
        GameHeapFree(*(void **) owner);
    }
    *(void **) owner = b;

    *(void **) (owner + 0xC) = b + 4;

    *(u32 *) (owner + 0x10) = *(u32 *) b;
    b = b + *(u32 *) b * 4 + 4;
    *(void **) (owner + 0x4) = b + 4;

    codeWordCount = *(u32 *) b;
    afterCodes = b + (((codeWordCount + 1) >> 1) << 2);
    *(void **) (owner + 0x8) = afterCodes + 8;

    for (i = 0; i < *(u16 *) (owner + 0x52E); i++) {
        *(s32 *) (owner + 0x530 + i * 0x42C) = 0;
    }
}
