#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/OpForwardExtraDataClearFlags0x6.h"
#include "game/OpForwardExtraDataSetFlags0x6.h"
#include "game/OpSetActorSubStateByte0x4.h"
#include "game/OpSetActorSubStateByte0x5.h"
#include "game/Actor.h"

/**
 * @note Address: 0x80029138
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed.
 * Event-forwarder shape, but with owner/list roles swapped versus the
 * usual convention - list-8 is the actor, list-4 is the mask. Clears
 * `mask` bits out of actor's extra-data buffer (+0x74)'s own +6 u16
 * field. Sibling of OpForwardExtraDataSetFlags0x6 (sets instead of
 * clears). Reached only through g_actorEventOpcodeTable, entry 42 (no
 * direct `bl` callers found anywhere else in the project).
 */
void OpForwardExtraDataClearFlags0x6(ActorEventRecord *owner, void *stack) {
    Actor *actor = *(Actor **) ((u8 *) stack - 8);
    s32 mask = *(s32 *) ((u8 *) stack - 4);
    u16 *extraData = actor->extraData;

    *(u16 *) ((u8 *) extraData + 6) &= ~mask;
}

/**
 * @note Address: 0x80029154
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; field name unconfirmed.
 * Sibling of OpForwardExtraDataClearFlags0x6 immediately above it in
 * retail - same shape (list-8 actor, list-4 mask), but ORs the mask
 * into actor's extra-data buffer (+0x74)'s own +6 u16 field instead of
 * clearing. Reached only through g_actorEventOpcodeTable, entry 41 (no
 * direct `bl` callers found anywhere else in the project).
 */
void OpForwardExtraDataSetFlags0x6(ActorEventRecord *owner, void *stack) {
    Actor *actor = *(Actor **) ((u8 *) stack - 8);
    s32 mask = *(s32 *) ((u8 *) stack - 4);
    u16 *extraData = actor->extraData;

    *(u16 *) ((u8 *) extraData + 6) |= mask;
}

/**
 * @note Address: 0x80029170
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Real first arg (r3) is dead. Writes the s32 at `end`-4, truncated to
 * a byte, into `*(void**)(end-8)`'s own +0x74 field's own +5 byte.
 * Same +0x74 indirection as game/GetActorSubStateFlagByte.c. Reached
 * only through g_actorEventOpcodeTable, entry 40 (no direct `bl`
 * callers found anywhere else in the project).
 */
void OpSetActorSubStateByte0x5(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    Actor *actor = *(Actor **) (end - 8);
    *(u8 *) ((u8 *) actor->extraData + 5) = *(s32 *) (end - 4);
}

/**
 * @note Address: 0x80029184
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Byte-identical shape to OpSetActorSubStateByte0x5
 * (game/SetActorSubStateByte0x5.c), offset +4 instead (also a dead
 * first arg). Reached only through g_actorEventOpcodeTable, entry 29
 * (no direct `bl` callers found anywhere else in the project).
 */
void OpSetActorSubStateByte0x4(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    Actor *actor = *(Actor **) (end - 8);
    *(u8 *) ((u8 *) actor->extraData + 4) = *(s32 *) (end - 4);
}
