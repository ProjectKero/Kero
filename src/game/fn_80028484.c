#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_8012CEC0(void *a, void *b, void *c, void *d);
extern u8 lbl_80166450[];

/**
 * @note Address: 0x80028484
 * @note Size: 0x54
 *
 * Entry 180 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same 4-arg
 * fn_8012CEC0 forwarding shape as game/fn_80025B9C.c/game/fn_80028448.c,
 * but the 3rd argument is a fresh Vec3 built from `list[-3..-1]` instead
 * of an actor+offset pointer: forwards g_actorManager's own +0xC actor
 * pointer (twice), that Vec3, and the fixed table entry
 * (lbl_80166450+0xC). NonMatching: correct control flow/values, but a
 * residual instruction-scheduling gap remains (table-address and
 * g_actorManager load ordering).
 */
void fn_80028484(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    void *mgr = g_actorManager;
    f32 vec[3];
    void *actor;

    vec[0] = listF[-3];
    actor = *(void **) ((u8 *) mgr + 0xC);
    vec[1] = listF[-2];
    vec[2] = listF[-1];

    fn_8012CEC0(actor, actor, vec, lbl_80166450 + 0xC);
}
