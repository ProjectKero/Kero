#include <dolphin/types.h>
#include "game/GetActorExtraDataIntField0x28.h"
#include "game/Actor.h"

/* Real .sdata2 float constant, value 9.0f - threshold unconfirmed. */
extern const f32 kSlotHeightThreshold;

/**
 * @note Address: 0x800785E4
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly,
 * including the real `fcmpo`+`cror` unordered-safe `<=` comparison).
 * `ctx` is a real `Actor *`, not an unconfirmed "slot" pointer as an
 * earlier pass here guessed: its sole caller (game/
 * ActorEventHandlerCluster_8002D488.c's `OpForwardValueToDestField0x10_5`,
 * 0x8002D7E8) passes the exact same VM-stack `stack[-1]` value its
 * immediately-adjacent sibling `OpForwardValueToDestField0x10_4`
 * (identical shape) passes to `MaybeGetActorExtraDataIntField0x28`
 * below - an independently-confirmed `Actor *` consumer. Reaches into
 * the actor's own extra-data buffer and returns 1 if its float field at
 * +0x2C is <= 9.0f, else 2. Real extraData field meaning and the 9.0f
 * threshold's significance are unconfirmed.
 */
s32 MaybeClassifySlotHeight(void *ctx) {
    void *extraData = ((Actor *) ctx)->extraData;

    if (*(f32 *) ((u8 *) extraData + 0x2C) <= kSlotHeightThreshold) {
        return 1;
    }
    return 2;
}

/**
 * @note Address: 0x8007860C
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Reads a s32 from the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x28. Confirmed caller is
 * OpForwardValueToDestField0x10_4
 * (game/ActorEventHandlerCluster_8002D488.c), reached only through
 * g_actorEventOpcodeTable.
 */
s32 MaybeGetActorExtraDataIntField0x28(void *actor) {
    void *extraData = ((Actor *) actor)->extraData;
    return *(s32 *) ((u8 *) extraData + 0x28);
}

/**
 * @note Address: 0x80078618
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sibling of MaybeGetActorExtraDataIntField0x28 above
 * (retail-contiguous, immediately following it): stores 2 values into
 * the actor's own extra-data buffer at once - a s16 at +0x34 and a f32
 * at +0x38.
 */
void MaybeSetActorExtraDataFields0x34And0x38(void *actor, s32 shortValue, f32 floatValue) {
    void *extraData = ((Actor *) actor)->extraData;
    *(s16 *) ((u8 *) extraData + 0x34) = shortValue;
    *(f32 *) ((u8 *) extraData + 0x38) = floatValue;
}
