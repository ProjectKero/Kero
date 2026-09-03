#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800BD57C(void *actor, f32 a, f32 b, f32 c);
extern f32 lbl_8029CFAC;
extern f32 lbl_8029CFB0;

/**
 * @note Address: 0x800282F4
 * @note Size: 0x4C
 *
 * Entry 187 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: forwards g_actorManager's own +0xC actor
 * pointer, `(list[-3]*c1)/c2`, `(list[-2]*c1)/c2` and `list[-1]`
 * directly (unscaled) to fn_800BD57C (not independently landed).
 * NonMatching: correct control flow/values, but a residual instruction-
 * scheduling gap remains in the constant/global-load ordering.
 */
void fn_800282F4(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 c1 = lbl_8029CFAC;
    f32 c2 = lbl_8029CFB0;
    f32 mulA = c1 * listF[-3];
    f32 mulB = c1 * listF[-2];
    f32 arg = listF[-1];
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);

    fn_800BD57C(actor, mulA / c2, mulB / c2, arg);
}
