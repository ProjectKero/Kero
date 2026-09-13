#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ActorManager.h"

extern ActorManager *g_actorManager;

/**
 * @note Address: 0x80025E44
 * @note Size: 0x2C
 *
 * Entry 485 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if g_actorManager's own +0x40 pointer field is
 * non-NULL, writes a Vec3 (`stack[-3]`/`stack[-2]`/`stack[-1]`) into its own
 * +0x78/+0x7C/+0x80 fields. Real struct/field names unconfirmed.
 */
void OpSetActorManagerVec3Field(ActorEventRecord *record, void *stack) {
    u8 *obj = (u8 *) g_actorManager->trackedVec3Obj;

    if (obj != NULL) {
        *(f32 *) (obj + 0x78) = ((f32 *) stack)[-3];
        *(f32 *) (obj + 0x7C) = ((f32 *) stack)[-2];
        *(f32 *) (obj + 0x80) = ((f32 *) stack)[-1];
    }
}
