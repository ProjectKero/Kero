#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/OpForwardExtraDataStateByte0x7A.h"

/**
 * @note Address: 0x80025B60
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable - `dest`/`stack` are
 * the real record/argSlots pair. Reads `stack[-1]`'s own extra-data
 * buffer (`+0x74`, same field game/AllocExtraBuffer.c manages) and
 * forwards its `+0x7A` byte (the same offset game/SetTargetIdAndFlag.c
 * writes) into `dest->result`.
 */
void OpForwardExtraDataStateByte0x7A(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = *((u8 *) extraData + 0x7A);
}
