#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern u8 lbl_80166450[];
extern void fn_8012CEC0(void *a, void *b, void *c, void *d);

/**
 * @note Address: 0x80028484
 * @note Size: 0x54
 *
 * Entry 180 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Another g_actorManager->0xC cluster sibling
 * (see game/fn_800282F4.c/fn_80028398.c). Builds a local Vec3 from
 * `list[-3..-1]` and forwards the actor pointer (twice), that vec, and
 * `lbl_80166450 + 0xC` to fn_8012CEC0 (same 4-pointer helper as
 * game/fn_80025B9C.c's tail call, not independently landed).
 */
void fn_80028484(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 vec[3];
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);

    vec[0] = listF[-3];
    vec[1] = listF[-2];
    vec[2] = listF[-1];
    fn_8012CEC0(actor, actor, vec, lbl_80166450 + 0xC);
}
