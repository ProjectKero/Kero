#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/fn_800065CC.h"


/**
 * @note Address: 0x800265D8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Entry 471 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a Vec3 on the stack from
 * `stack[-3]`/`stack[-2]`/`stack[-1]` and forwards it to fn_800065CC (not
 * independently landed).
 */
void OpForwardVec3(ActorEventRecord *record, void *stack) {
    f32 vec[3];

    vec[0] = ((f32 *) stack)[-3];
    vec[1] = ((f32 *) stack)[-2];
    vec[2] = ((f32 *) stack)[-1];
    fn_800065CC(vec);
}
