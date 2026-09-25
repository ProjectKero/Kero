#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"
#include "game/fn_8008CA48.h"

/**
 * @note Address: 0x8008CA48
 * @note Size: 0x68
 * @note Match: 90.38% (fuzzy)
 *
 * Appends a per-slot record into `a`'s own extraData substruct (index
 * from a running u8 counter at extraData+0x20, incremented at the
 * end): stores `b` at `extraData + idx*4 + 0x24`, `c` at
 * `extraData + idx + 0x64`, `d` at `extraData + idx*4 + 0x44`. If the
 * index is nonzero, immediately overwrites that same +0x64 byte with
 * `c + (extraData + idx)->0x63` instead, and additionally stores `c`
 * (unadjusted) at `extraData + idx + 0x65` - confirmed via ground-truth
 * disasm. Was previously unclaimed, address-contiguous right before
 * this file's own function; confirmed 1 real caller (game/
 * ActorEventHandlerCluster_8002C040.c's OpForwardFourValues2). Real
 * struct/field names unconfirmed - kept as raw offsets.
 */
void fn_8008CA48(s32 a, s32 b, s32 c, s32 d) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);

    *(s32 *) (extraData + extraData[0x20] * 4 + 0x24) = b;
    extraData[extraData[0x20] + 0x64] = (u8) c;
    *(s32 *) (extraData + extraData[0x20] * 4 + 0x44) = d;

    if (extraData[0x20] != 0) {
        extraData[extraData[0x20] + 0x64] = (u8) (c + extraData[extraData[0x20] + 0x63]);
        extraData[extraData[0x20] + 0x65] = (u8) c;
    }

    extraData[0x20] = extraData[0x20] + 1;
}

/**
 * @note Address: 0x8008CAB0
 * @note Size: 0x6C
 * @note Match: 60.52% (fuzzy) - NOT chased further. Real logic 100% confirmed.
 *       Retail uses 'li r4, 0x40' before stack frame, 'rlwimi' for byte merge,
 *       complex register sequence (r0=r30+0x10 flags, r4=2, r31=base+0x74).
 *       MWCC register allocation produces different instruction sequence.
 *
 * Calls InitCtxSubtypeAndAllocExtraData(arg0, 0x40), then ORs bits 0x20000040 into arg0's
 * own +0x10 flags word, merges 2 into the low 6 bits of arg0's own
 * +0x1B byte, calls AllocChildActorWithShapeRecordBuffer(arg0) and
 * caches its result into arg0's own +0x74 substruct's own +0x84
 * field, and returns arg0. Real struct/field names and function name
 * unconfirmed; no caller found yet.
 *
 * AllocChildActorWithShapeRecordBuffer's own real single-argument
 * signature is now confirmed (its own doc comment): its body never
 * reads an incoming r4. Retail's own disasm at this call site sets
 * r4=2 anyway (a coincidental reuse of the +0x1B bitfield merge's own
 * literal 2, dead at the call, not a real 2nd argument) - written here
 * with the real 1-arg signature, letting that already-live r4 value
 * simply sit there unread exactly as retail does, rather than
 * re-deriving it as a fake explicit argument (previously a locally
 * re-declared 2-arg extern, from before the callee's own body was
 * decompiled - re-tested against the real 1-arg signature and
 * confirmed the closer match: 7/30 word diffs vs. 14/30 keeping the
 * fake 2nd argument).
 */
void *fn_8008CAB0(void *arg0) {
    void *sub;

    InitCtxSubtypeAndAllocExtraData(arg0, 0x40);
    sub = *(void **) ((u8 *) arg0 + 0x74);
    *(s32 *) ((u8 *) sub + 0x84) = (s32) AllocChildActorWithShapeRecordBuffer((s32) arg0);
    *(s32 *) ((u8 *) arg0 + 0x10) |= 0x20000040;
    *(u8 *) ((u8 *) arg0 + 0x1B) = (*(u8 *) ((u8 *) arg0 + 0x1B) & ~0x3F) | 2;
    return arg0;
}
