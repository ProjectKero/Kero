#include <dolphin/types.h>
#include "game/fn_800BCB44.h"
#include "game/fn_80141AB8.h"
#include "game/fn_80142CB4.h"

extern const f32 kZeroInitDefault;
extern u8 lbl_80166450[]; /* real backing storage/size unconfirmed - indexed as a 0xC-byte-stride table, see game/ActorEventHandlerCluster_800295B8.c's own &lbl_80166450[1] usage */

/**
 * @note Address: 0x800BCB44
 * @note Size: 0xB0
 * @note Match: 99.5%
 *
 * `vec3` (4th argument) is never read by this function's own body -
 * it's forwarded untouched straight into the fn_80141AB8 call below.
 * Its real value is NOT a mystery, though: this function's own sole
 * known caller, game/ActorEventHandlerCluster_80028138.c's own
 * OpForwardActorSixFloatArray1, builds a 6-float local array and
 * passes its FIRST 3 floats as `vec6` and its LAST 3 floats (`&vec[3]`)
 * as this `vec3` - confirmed via that function's own ground-truth
 * disasm (a real `addi r5, r1, 0x14` computing that exact sub-array
 * address).
 *
 * Copies `vec6`'s own 3 words into `actor`'s own +0x350/+0x354/+0x358,
 * then self-copies `actor`'s own +0x0/+0x4/+0x8 into its own
 * +0x35c/+0x360/+0x364. Calls fn_80141AB8(stack-local 0x30-byte
 * buffer, vec6, vec3, &lbl_80166450[1]) - same real callee/table-entry
 * game/ActorEventHandlerCluster_800295B8.c's own confirmed call uses -
 * then fn_80142CB4(actor+0x380, that stack-local buffer) and
 * fn_80142CB4(actor+0x370, actor+0xc). Finally sets actor's own
 * +0x390=0.0f, +0x394=`angle`, +0x2f0=0xe, +0x2f1=0 - the same large
 * "actor init" struct game/fn_800BCBF8.c's own sibling setter touches
 * (a different +0x2f0 mode value, 0x11 there vs 0xe here).
 *
 * NonMatching, 4 raw diffs, all pure store-instruction-order swaps
 * (values/registers both correct - r7/r0 hold the same operands as
 * retail at every site, only which store executes first differs).
 * Retail's real local isn't just 3 floats: its stack frame is 0x20
 * bytes bigger than a naive `f32[3]` produces, matching a real 0x30-
 * byte (`f32[12]`) buffer instead - fn_80141AB8 must write more than
 * the 3 floats this caller reads back out of it. Fixing that closed
 * 85.6% to 99.0%; further declaration/store-order permutations closed
 * the interleaved-load half of the remaining gap but couldn't
 * simultaneously fix the store order without regressing the loads -
 * not chased further.
 */
void fn_800BCB44(void *actor, f32 *vec6, f32 angle, f32 *vec3) {
    s32 v1 = *(s32 *) ((u8 *) vec6 + 4);
    u8 *a = (u8 *) actor;
    s32 v0 = *(s32 *) vec6;
    u8 *table = lbl_80166450;
    f32 stack[12];
    s32 s0, s1;

    *(s32 *) (a + 0x354) = v1;
    table = table + 0xC;
    *(s32 *) (a + 0x350) = v0;
    *(s32 *) (a + 0x358) = *(s32 *) ((u8 *) vec6 + 8);

    s0 = *(s32 *) (a + 0);
    s1 = *(s32 *) (a + 4);
    *(s32 *) (a + 0x360) = s1;
    *(s32 *) (a + 0x35C) = s0;
    *(s32 *) (a + 0x364) = *(s32 *) (a + 8);

    fn_80141AB8(stack, vec6, vec3, (f32 *) table);
    fn_80142CB4(a + 0x380, stack);
    fn_80142CB4(a + 0x370, a + 0xC);

    *(f32 *) (a + 0x390) = kZeroInitDefault;
    *(f32 *) (a + 0x394) = angle;
    a[0x2F0] = 0xE;
    a[0x2F1] = 0;
}
