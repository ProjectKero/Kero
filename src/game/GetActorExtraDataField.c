#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029784
 * @note Size: 0x28
 *
 * A getter: reads `list[-1]`'s own extra-data buffer (`+0x74`, same
 * field game/AllocExtraBuffer.c manages) and writes its first word
 * into `dest->result`, or 0 if the extra-data pointer is NULL. Part of
 * the same 0x800296E8-0x800298B8 function cluster as
 * MaybeForwardActorPoolValue's own dispatch table (see
 * game/ForwardActorPoolValue.c). Reached through
 * g_actorInitValueHandlers (see game/ActorEventRecord.h) - `dest`/`list`
 * are the real record/argSlots pair, not independent pointers. TRUE 100%
 * match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void MaybeGetActorExtraDataField(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) extraData;
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x800297AC
 * @note Size: 0x28
 *
 * Sibling of MaybeGetActorExtraDataField immediately above it in
 * retail: same shape, but reads the extra-data buffer's `+0xBC` field
 * instead of its first word, and falls back to -1 (not 0) when the
 * extra-data pointer is NULL. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void MaybeGetActorExtraDataField2(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 0xBC);
    } else {
        dest->result = -1;
    }
}
