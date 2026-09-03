#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* Real function only reads its first 2 params (u16 flags16, void *pos)
 * per game/InvokeMarkerCallbackA.c - the extra float arg here matches
 * the retail call site's own register setup (f1 genuinely loaded
 * before the `bl`) but is dead at the callee. */
extern void MaybeInvokeMarkerCallbackB(s32 a, void *pos, f32 c);

/**
 * @note Address: 0x8002B280
 * @note Size: 0x7C
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/fn_8002B200.c: builds a Vec3 from list[-4]/list[-3]/list[-2],
 * walks a singly-linked list starting at list[-5] (next pointer at
 * each node's own +0x0), accumulating each node's own Vec3 at
 * +0x38/+0x3C/+0x40 into it (real Gekko paired-single add - see
 * kero_ps_math_asm_blocks memory - hand-transcribed directly from
 * disasm). Finally forwards the accumulated Vec3 (plus list[-6],
 * list[-1]) to MaybeInvokeMarkerCallbackB.
 */
void fn_8002B280(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *iter = (void *) args[-5];
    f32 vec[3];

    vec[0] = *(f32 *) &args[-4];
    vec[1] = *(f32 *) &args[-3];
    vec[2] = *(f32 *) &args[-2];

    while (iter != NULL) {
        register f32 ps0, ps1, ps2, ps3;
        register u8 *node = iter;
        register f32 *out = vec;
        asm {
            psq_l ps3, 0(out), 0, 0
            psq_l ps1, 0x38(node), 0, 0
            psq_l ps2, 8(out), 1, 0
            psq_l ps0, 0x40(node), 1, 0
            ps_add ps3, ps3, ps1
            ps_add ps2, ps2, ps0
            psq_st ps3, 0(out), 0, 0
            psq_st ps2, 8(out), 1, 0
        }
        iter = *(void **) iter;
    }

    MaybeInvokeMarkerCallbackB(args[-6], vec, *(f32 *) &args[-1]);
}
