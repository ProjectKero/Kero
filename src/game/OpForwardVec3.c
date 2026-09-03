#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800065CC(void *vec);

/**
 * @note Address: 0x800265D8
 * @note Size: 0x3C
 *
 * Entry 471 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a Vec3 on the stack from
 * `list[-3]`/`list[-2]`/`list[-1]` and forwards it to fn_800065CC (not
 * independently landed).
 */
void OpForwardVec3(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 vec[3];

    vec[0] = listF[-3];
    vec[1] = listF[-2];
    vec[2] = listF[-1];
    fn_800065CC(vec);
}
