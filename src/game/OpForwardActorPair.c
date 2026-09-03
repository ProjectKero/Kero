#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_8012CEC0(void *a, void *b, void *c, void *d);
extern u8 lbl_80166450[];

/**
 * @note Address: 0x80028448
 * @note Size: 0x3C
 *
 * Entry 181 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: both `record`/`list` are genuinely unused
 * (classic dead-K&R-argument shape, cf. game/ForwardGlobalTwoValues1.c's
 * MaybeForwardActorPoolValue). Forwards g_actorManager's own +0xC actor
 * pointer (twice) plus that actor+0x304 and a fixed table entry
 * (lbl_80166450+0xC) to fn_8012CEC0 - same 4-arg call shape used in
 * game/fn_80025B9C.c's alloc path.
 */
void OpForwardActorPair(ActorEventRecord *record, void *list) {
    void *actor = *(void **) ((u8 *) g_actorManager + 0xC);

    fn_8012CEC0(actor, actor, (u8 *) actor + 0x304, lbl_80166450 + 0xC);
}
