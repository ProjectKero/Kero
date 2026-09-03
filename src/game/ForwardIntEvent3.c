#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(s32 a);
extern void fn_80067514(s32 a, s32 b);

/**
 * @note Address: 0x8002DDBC
 * @note Size: 0x24
 *
 * Same list-node-back-link convention as MaybeQueueActorSpawnA/B: `owner`
 * (r3) is a real argument at the call site but never read here; forwards
 * `list`'s own field -4 to
 * game/CheckAndSetActorExtraDataFields0x1C0x1E0x1F.c's
 * MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete (formerly
 * fn_800627BC). True 100%.
 */
void MaybeForwardIntEvent3(void *owner, void *list) {
    MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(*(s32 *) ((u8 *) list - 4));
}

/**
 * @note Address: 0x8002DDE0
 * @note Size: 0x1C
 *
 * true 100% - byte-exact match required reproducing retail's own real
 * bitfield struct layout (a 7-bit `field` followed by a 1-bit
 * reserved/flag bit sharing the same byte), confirming retail's own
 * source really did declare +0x1F this way rather than using raw
 * pointer/mask arithmetic (same class of evidence as
 * kero_indexed_load_store_plateau's struct-array-subscript fix, but
 * for bitfields instead of array strides). Event-forwarder shape
 * (owner, list) - only uses list-4 (the actor), the event's own value
 * is never read (a hardcoded constant is inserted instead). Sets
 * actor's extra-data buffer (+0x74)'s own +0x1F byte's 7-bit `field`
 * sub-field to 1. Struct/field name still unconfirmed.
 */
typedef struct {
    u8 field : 7;
    u8 bit0 : 1;
} FlagByte;

void MaybeForwardSetExtraDataFlagBits0x1F(void *owner, void *list) {
    void *actor = *(void **) ((u8 *) list - 4);
    FlagByte *extraData = *(void **) ((u8 *) actor + 0x74);

    extraData[0x1F].field = 1;
}

/**
 * @note Address: 0x8002DDFC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void MaybeForwardTwoValues18(ActorEventRecord *dest, s32 *list) {
    fn_80067514(list[-2], list[-1]);
}
