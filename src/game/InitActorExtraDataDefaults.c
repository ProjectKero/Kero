#include <dolphin/types.h>
#include "game/RenderSlotFlags.h"
#include "game/AllocChildActorWithShapeRecordBuffer.h"

/* Same "actor ctx" struct family as game/SetSlotVec3Field.c: ctx+0x74 is
 * the extra-data sub-struct pointer, ctx+0x38/0x3C/0x40 the position
 * (matches MaybeSpawnLinkedChildActor's own copy of the very same 3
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
 * @note Match: 95.31% (fuzzy)
 *
 * Dispatches InitCtxSubtypeAndAllocExtraData(ctx, 0x1E), then initializes several fields of
 * ctx's own extra-data sub-struct (ctx+0x74): +0x34 from
 * AllocChildActorWithShapeRecordBuffer(ctx), +0x30 = ctx itself (a
 * parent back-pointer, matching the sibling +0x58 back-pointer in
 * MaybeSpawnLinkedChildActor), +0x3C/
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
 *
 * 187/192 bytes identical to retail (raw_bytes_match, 5 real diffs, all
 * within the 3-field position copy above): retail's own scheduler
 * hoists the 2nd field's load ahead of the 1st field's store (load x,
 * load y, store x, store y, load z, store z) while every C-level
 * statement order/temp-caching variant tried here reproduces either a
 * strict load-store-load-store-load-store or a load-load-load-store-
 * store-store grouping, never retail's asymmetric 2-then-1 split -
 * same class of pure instruction-scheduling tie-break as
 * game/UnlinkActiveNode.c's own documented 2-instruction gap. Not
 * chased further.
 */
void *MaybeInitActorExtraDataDefaults(void *ctx) {
    void *extraData;

    InitCtxSubtypeAndAllocExtraData(ctx, 0x1E);
    extraData = *(void **) ((u8 *) ctx + 0x74);
    *(s32 *) ((u8 *) extraData + 0x34) = (s32) AllocChildActorWithShapeRecordBuffer((s32) ctx);
    *(void **) ((u8 *) extraData + 0x30) = ctx;
    {
        void *parent = *(void **) ((u8 *) extraData + 0x30);
        *(s32 *) ((u8 *) extraData + 0x3C) = *(s32 *) ((u8 *) parent + 0x38);
        *(s32 *) ((u8 *) extraData + 0x40) = *(s32 *) ((u8 *) parent + 0x3C);
        *(s32 *) ((u8 *) extraData + 0x44) = *(s32 *) ((u8 *) parent + 0x40);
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
