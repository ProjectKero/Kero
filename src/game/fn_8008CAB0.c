#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"

/**
 * @note Address: 0x8008CAB0
 * @note Size: 0x6C
 * @note Match: 55.6% (fuzzy) - NOT chased further. Real logic 100% confirmed.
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
