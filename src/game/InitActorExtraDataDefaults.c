#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitActorExtraDataDefaults.h"
#include "game/RenderSlotFlags.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"

/* Same "actor ctx" struct family as game/SetSlotVec3Field.c: ctx+0x74 is
 * the extra-data sub-struct pointer, ctx+0x38/0x3C/0x40 the position
 * (matches SpawnLinkedChildActor's own copy of the very same 3
 * fields). Real purpose of lbl_8029BD18 unconfirmed - a persistent (not
 * per-call-reset) f32 accumulator, initialized to 2.0f, conditionally
 * scaled in place by ctx->0x68 - kept as a plain extern rather than
 * guessing a name. */
extern f32 lbl_8029BD18;
extern const f32 kActorExtraDataDefaultZero;
extern const f32 kActorExtraDataDefaultTimeout;

/**
 * @note Address: 0x8005AC24
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * Dispatches InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_1E), then initializes several fields of
 * ctx's own extra-data sub-struct (ctx+0x74): +0x34 from
 * AllocChildActorWithShapeRecordBuffer(ctx), +0x30 = ctx itself (a
 * parent back-pointer, matching the sibling +0x58 back-pointer in
 * SpawnLinkedChildActor), +0x3C/
 * +0x40/+0x44 copied from ctx's own +0x38/+0x3C/+0x40 position fields
 * (read back through the just-written +0x30 back-pointer rather than
 * `ctx` directly - matches retail's own extra reload there), plus a
 * batch of fixed defaults: +0x2C=0, +0x24=5, +0x20=0.0f, +0x38=0,
 * +0x3A=0x1E, +0x50=5.5f. If ctx's own +0x10 flags word has bit
 * 0x10000000 set, scales the persistent lbl_8029BD18 accumulator by
 * ctx's own +0x68 field in place. Finally sets bit 0x20 in ctx's own
 * +0x10 flags word and returns ctx. Real struct/field names beyond the
 * ones already confirmed by the sibling files above are unconfirmed -
 * kept as raw offset casts.
 */
void *InitActorExtraDataDefaults(void *ctx) {
    void *extraData;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_1E);
    extraData = *(void **) ((u8 *) ctx + 0x74);
    *(s32 *) ((u8 *) extraData + 0x34) = (s32) AllocChildActorWithShapeRecordBuffer((s32) ctx);
    *(void **) ((u8 *) extraData + 0x30) = ctx;
    {
        void *parent = *(void **) ((u8 *) extraData + 0x30);
        *(Vec *) ((u8 *) extraData + 0x3C) = ((Actor *) parent)->pos;
    }
    *(s16 *) ((u8 *) extraData + 0x2C) = 0;
    *(s8 *) ((u8 *) extraData + 0x24) = 5;
    *(f32 *) ((u8 *) extraData + 0x20) = kActorExtraDataDefaultZero;
    *(s16 *) ((u8 *) extraData + 0x38) = 0;
    *(s16 *) ((u8 *) extraData + 0x3A) = 0x1E;
    *(f32 *) ((u8 *) extraData + 0x50) = kActorExtraDataDefaultTimeout;
    if (*(s32 *) ((u8 *) ctx + 0x10) & 0x10000000) {
        lbl_8029BD18 *= *(f32 *) ((u8 *) ctx + 0x68);
    }
    *(s32 *) ((u8 *) ctx + 0x10) |= 0x20;
    return ctx;
}
