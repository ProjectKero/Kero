#include <dolphin/types.h>

/**
 * @note Address: 0x80010F80
 * @note Size: 0x10
 *
 * True 100%. Takes the actor pointer directly (not an ActorEventRecord/
 * list[-N] indirection like the g_actorInitValueHandlers-batch-mined
 * siblings in this same family - see game/InitActorExtraDataPositionFields.c/
 * game/SetActorExtraDataFloatField0xC.c) and writes 2 fields into its
 * `+0x74` extra-data buffer (the same buffer game/AllocExtraBuffer.c
 * manages, confirmed via the identical `*(void**)(actor+0x74)` access
 * pattern shared by every other function in this cluster): a 16-bit field
 * at +0x114 and an 8-bit field at +0x7E. No caller found yet project-wide -
 * graduated out of game/sweep/sweep_80010F80.c once the +0x74 pattern was
 * confirmed, real meaning of the 2 fields themselves still unconfirmed.
 */
void MaybeSetActorExtraDataFields0x114And0x7E(void *actor, s16 field0x114, s8 field0x7E) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(s16 *) ((u8 *) extraData + 0x114) = field0x114;
    *(s8 *) ((u8 *) extraData + 0x7E) = field0x7E;
}
