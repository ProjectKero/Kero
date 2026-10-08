#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/RenderSlot.h"
#include "game/InitLilyPad.h"

/**
 * @note Address: 0x8005426C
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
 *
 * Makes `ctx` a Lily Pad (ACTOR_CODE_LILY_PAD): its motionA/motionC/motionD/
 * motionB take a/c/d/b (in that order), unk34 is cleared, the actor is
 * flagged 0x20, and the 9 floats at its +0x44 are copied into motionSync.
 */
void InitLilyPad(void *ctx, f32 a, f32 b, f32 c, f32 d) {
    RenderSlot *slot;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_LILY_PAD);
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
