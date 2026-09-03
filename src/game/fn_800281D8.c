#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void *fn_801421E8(Mtx44 dst, f32 angle1, f32 angle2, f32 angle3);
extern f32 lbl_8029CFAC;
extern f32 lbl_8029CFB0;

/**
 * @note Address: 0x800281D8
 * @note Size: 0xB8
 *
 * Entry 441 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: builds a 3-Euler-angle rotation matrix via
 * fn_801421E8 (real 4-arg signature confirmed via its own disasm at
 * build/GKREB2/asm/auto_01_801421E8_text.s - 3 SinCosPoly calls, same
 * family as game/BuildRotationMatrices.c's 1/2-angle siblings) from
 * `list[-3]`/`list[-2]`/`list[-1]` each scaled by a shared
 * const-over-const ratio, then scatters the resulting 3x3 rotation
 * submatrix into g_actorManager's own +0xC nested struct's own
 * +0xC..+0x2C fields - the exact same scatter shape
 * game/ForwardAxisAngleToActorManagerRotation.c uses. NonMatching:
 * correct control flow/values throughout, but a residual instruction-
 * scheduling gap remains in the constant-load/divide setup.
 */
void fn_800281D8(ActorEventRecord *record, void *list) {
    f32 *listF = (f32 *) list;
    Mtx44 mtx __attribute__((aligned(16)));
    f32 c1 = lbl_8029CFAC;
    f32 c2 = lbl_8029CFB0;
    u8 *rot = *(u8 **) ((u8 *) g_actorManager + 0xC);

    fn_801421E8(mtx, (c1 * listF[-3]) / c2, (c1 * listF[-2]) / c2, (c1 * listF[-1]) / c2);

    *(f32 *) (rot + 0xC) = mtx[0][0];
    *(f32 *) (rot + 0x10) = mtx[1][0];
    *(f32 *) (rot + 0x14) = mtx[2][0];
    *(f32 *) (rot + 0x18) = mtx[0][1];
    *(f32 *) (rot + 0x1C) = mtx[1][1];
    *(f32 *) (rot + 0x20) = mtx[2][1];
    *(f32 *) (rot + 0x24) = mtx[0][2];
    *(f32 *) (rot + 0x28) = mtx[1][2];
    *(f32 *) (rot + 0x2C) = mtx[2][2];
}
