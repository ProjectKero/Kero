#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_8012D2B4(void *actor);
extern f32 lbl_8029CFAC;
extern f32 lbl_8029CFC0;

/**
 * @note Address: 0x80028398
 * @note Size: 0x48
 *
 * Entry 184 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: sets g_actorManager's own +0xC actor
 * pointer's own +0x164 field to `(c1 * (actor->0x160 * list[-1])) /
 * c2`, then calls fn_8012D2B4(actor) (not independently landed).
 * NonMatching: correct control flow/values, but a residual instruction-
 * scheduling gap remains in the constant/global-load ordering.
 */
void fn_80028398(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 c1 = lbl_8029CFAC;
    f32 c2 = lbl_8029CFC0;
    void *mgr = g_actorManager;
    f32 arg = listF[-1];
    void *actor = *(void **) ((u8 *) mgr + 0xC);
    f32 val = c1 * (*(f32 *) ((u8 *) actor + 0x160) * arg);

    *(f32 *) ((u8 *) actor + 0x164) = val / c2;
    fn_8012D2B4(actor);
}
