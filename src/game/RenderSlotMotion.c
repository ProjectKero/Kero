#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/RenderSlot.h"
#include "game/RenderSlotMotion.h"

/**
 * @note Address: 0x8005426C
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
 *
 * Through the actor's extra data (include/game/RenderSlot.h). Calls
 * InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_04), then writes 4 caller-supplied floats into the slot's
 * own motionA/motionC/motionD/motionB fields (+0x38/+0x3C/+0x40/ +0x44 =
 * a/c/d/b, not the call's own a/b/c/d order - confirmed by disasm, not
 * guessed) and clears unk34. Sets flag bit 0x20 in ctx+0x10, then copies a
 * run of 9 floats from ctx's own +0x44..0x64 into slot's own motionSync[0..8]
 * (+0x48..0x68) - each destination = its own source offset + 4, i.e. slot
 * mirrors this block of ctx but shifted 4 bytes later in its own layout (NOT
 * a same-buffer history/ring shift, since source and destination are 2
 * different objects; this just syncs ctx's current block into the slot's
 * copy). motionSync[0]/[1..3] are the same memory LinkRenderSlot writes
 * as scale/target-position - one real f32[9] array, not two competing fields.
 */
void InitActorMotion(void *ctx, f32 a, f32 b, f32 c, f32 d) {
    RenderSlot *slot;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_04);
    slot = ((Actor *) ctx)->extraData;
    slot->unk34 = 0;
    slot->motionA = a;
    slot->motionC = c;
    slot->motionD = d;
    slot->motionB = b;

    ((Actor *) ctx)->flags |= 0x20;

    slot->motionSync[0] = ((Actor *) ctx)->rot[0].x;
    slot->motionSync[1] = ((Actor *) ctx)->rot[0].y;
    slot->motionSync[2] = ((Actor *) ctx)->rot[0].z;
    slot->motionSync[3] = ((Actor *) ctx)->rot[1].x;
    slot->motionSync[4] = ((Actor *) ctx)->rot[1].y;
    slot->motionSync[5] = ((Actor *) ctx)->rot[1].z;
    slot->motionSync[6] = ((Actor *) ctx)->rot[2].x;
    slot->motionSync[7] = ((Actor *) ctx)->rot[2].y;
    slot->motionSync[8] = ((Actor *) ctx)->rot[2].z;
}
