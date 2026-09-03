#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800BDC60(void *actor, void *srcVec, f32 f1, f32 f2, f32 f3);
extern f32 lbl_8029CF98;

/**
 * @note Address: 0x8002840C
 * @note Size: 0x3C
 *
 * Entry 182 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: forwards g_actorManager's own +0xC actor
 * pointer (same field game/ForwardAxisAngleToActorManagerRotation.c
 * uses), `list[-2]` (as a pointer), a shared float constant, `list[-1]`
 * (as a float), and the same constant again to fn_800BDC60 (real 5-arg
 * signature confirmed via its own disasm at build/GKREB2/asm/auto_01_
 * 800BDC60_text.s - stores srcVec + 3 floats into the actor's own
 * +0x300/+0x2F4/+0x2F8/+0x2FC fields, then derives +0x304/+0x30C from
 * them). NonMatching: 5-byte instruction-scheduling residual only (the
 * shared float constant's single lfs+fmr pair lands one instruction
 * later than retail); all operands/calls verified correct.
 */
void fn_8002840C(ActorEventRecord *record, void *list) {
    fn_800BDC60(*(void **) ((u8 *) g_actorManager + 0xC),
                *(void **) ((u8 *) list - 8),
                lbl_8029CF98,
                *(f32 *) ((u8 *) list - 4),
                lbl_8029CF98);
}
