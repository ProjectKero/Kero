#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800BCB44(void *actor, f32 *vec6, f32 angle);

/**
 * @note Address: 0x80028290
 * @note Size: 0x64
 *
 * Entry 379 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a 6-float array from `list[-6..-1]`
 * and forwards it plus `list[-7]` and g_actorManager's own +0xC actor
 * pointer to fn_800BCB44 (real 3-arg signature confirmed via its own
 * disasm at build/GKREB2/asm/auto_01_800BC168_text.s - not
 * independently landed). NonMatching: correct control flow/values, but
 * a residual register-allocation/scheduling gap remains (retail
 * computes a dead intermediate pointer to the array's own +0xC offset
 * that we couldn't reproduce the exact effect of).
 */
void fn_80028290(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    f32 vec[6];
    void *mgr;
    void *actor;

    vec[0] = listF[-6];
    vec[1] = listF[-5];
    vec[2] = listF[-4];
    vec[3] = listF[-3];
    vec[4] = listF[-2];
    vec[5] = listF[-1];

    mgr = g_actorManager;
    actor = *(void **) ((u8 *) mgr + 0xC);
    fn_800BCB44(actor, vec, listF[-7]);
}
