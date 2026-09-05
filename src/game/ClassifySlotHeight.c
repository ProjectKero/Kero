#include <dolphin/types.h>
#include "game/GetActorExtraDataIntField0x28.h"

/* Real .sdata2 float constant, value 9.0f - threshold unconfirmed. */
extern const f32 kSlotHeightThreshold;

/**
 * @note Address: 0x800785E4
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly,
 * including the real `fcmpo`+`cror` unordered-safe `<=` comparison).
 * Reaches into a nested struct at ctx+0x74 (same offset pattern as
 * MaybeSetSlotVec3Field, game/SetSlotVec3Field.c - likely the same
 * "slot" struct family) and returns 1 if its float field at +0x2C is
 * <= 9.0f, else 2. Only one direct `bl` caller found (0x8002D800),
 * itself not yet identified. Real struct/field meaning and the 9.0f
 * threshold's significance are unconfirmed.
 */
s32 MaybeClassifySlotHeight(void *ctx) {
    void *slot = *(void **) ((u8 *) ctx + 0x74);

    if (*(f32 *) ((u8 *) slot + 0x2C) <= kSlotHeightThreshold) {
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x8007860C
 * @note Size: 0xC
 *
 * Reads a s32 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x28. Confirmed caller is
 * MaybeForwardValueToDestField0x10_4 (game/ActorEventHandlerCluster_8002D488.c),
 * reached only through g_actorInitValueHandlers. True 100%. Graduated
 * out of the sweep pile.
 */
s32 MaybeGetActorExtraDataIntField0x28(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    return *(s32 *) ((u8 *) extraData + 0x28);
}

/**
 * @note Address: 0x80078618
 * @note Size: 0x10
 *
 * Sibling of MaybeGetActorExtraDataIntField0x28 above
 * (retail-contiguous, immediately following it): stores 2 values into
 * the actor's own extra-data buffer at once - a s16 at +0x34 and a f32
 * at +0x38. No decompiled `bl` caller found yet. True 100%.
 */
void MaybeSetActorExtraDataFields0x34And0x38(void *actor, s32 shortValue, f32 floatValue) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(s16 *) ((u8 *) extraData + 0x34) = shortValue;
    *(f32 *) ((u8 *) extraData + 0x38) = floatValue;
}
