#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/BindTextureFromNestedActorExtraDataField0x32_1.h"
#include "game/BindTextureFromNestedActorExtraDataField0x32_2.h"
#include "game/Actor.h"


/**
 * @note Address: 0x8004EFB0
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Binds texture cache slot 0 (via SetTexObjByIndex, the same texture-cache
 * bind helper game/SetActorTexturedBlendState.c calls on its own
 * texture-id field) from a nested actor's extra-data +0x32 s16 field:
 * `actor+8` is dereferenced to get a sub-object, whose own extra-data
 * (*(void**)(sub+0x74)) +0x32 supplies the texture cache index. Always
 * returns 1. NOTE: `actor` here dereferences +8 AS A POINTER, which
 * conflicts with game/Actor.h's own `unk08` (a confirmed real s32
 * SCALAR elsewhere, forwarded to an ActorEventRecord's own `result`) -
 * `actor` is likely NOT a genuine base `Actor*` here (or the unk08
 * finding needs re-examination); kept as raw offset casts, not
 * converted to `Actor*`, pending that investigation.
 */
s32 BindTextureFromNestedActorExtraDataField0x32_1(void *actor) {
    void *sub = *(void **) ((u8 *) actor + 8);
    void *extraData = *(void **) ((u8 *) sub + 0x74);
    SetTexObjByIndex(0, *(s16 *) ((u8 *) extraData + 0x32));
    return 1;
}

/**
 * @note Address: 0x8004EFE8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of BindTextureFromNestedActorExtraDataField0x32_1 above
 * (retail-contiguous, immediately following it): same
 * bind-slot-0-from-a-nested-extraData-+0x32-field shape, but reaching
 * the nested sub-object through one extra level of indirection -
 * `actor`'s own extra-data, then that buffer's own +0x90 pointer, then
 * that object's own extra-data supplies the +0x32 texture cache index.
 * Always returns 1. No decompiled `bl` caller found yet.
 */
s32 BindTextureFromNestedActorExtraDataField0x32_2(void *actor) {
    void *extraData = ((Actor *) actor)->extraData;
    void *sub = *(void **) ((u8 *) extraData + 0x90);
    void *subExtraData = *(void **) ((u8 *) sub + 0x74);
    SetTexObjByIndex(0, *(s16 *) ((u8 *) subExtraData + 0x32));
    return 1;
}
