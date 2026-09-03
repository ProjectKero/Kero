#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* Real function only reads its first 2 params (u16 flags16, void *pos)
 * per game/InvokeMarkerCallbackA.c (this exact call site, 0x8002B26C,
 * is listed there among its confirmed callers) - the extra 2 args here
 * match the retail call site's own register setup (r5/f1 genuinely
 * loaded before the `bl`) but are dead at the callee. */
extern void MaybeInvokeMarkerCallbackA(s32 a, void *pos, s32 c, f32 d);

/**
 * @note Address: 0x8002B200
 * @note Size: 0x80
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Builds a Vec3 from
 * list[-5]/list[-4]/list[-3], then walks a singly-linked list starting
 * at list[-6] (next pointer at each node's own +0x0), accumulating
 * each node's own Vec3 at +0x38/+0x3C/+0x40 into it (real Gekko
 * paired-single add: xy as one pair, z alone - m2c can't decode ps_*
 * math, see kero_ps_math_asm_blocks memory - hand-transcribed directly
 * from disasm). Finally forwards the accumulated Vec3 (plus list[-7],
 * list[-1], list[-2]) to MaybeInvokeMarkerCallbackA.
 *
 * NOT byte-matched (4/33 words differ): retail keeps the saved `list`
 * copy in r5 (this file's compile picks r6) and loads the final
 * list[-2]/list[-1] pair in the opposite order - both pure MWCC -O4
 * register-allocation/scheduling tie-breaks, not logic differences;
 * every other instruction (including the hand-transcribed ps_add loop)
 * matches byte-for-byte.
 */
void fn_8002B200(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *iter = (void *) args[-6];
    f32 vec[3];

    vec[0] = *(f32 *) &args[-5];
    vec[1] = *(f32 *) &args[-4];
    vec[2] = *(f32 *) &args[-3];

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

    MaybeInvokeMarkerCallbackA(args[-7], vec, args[-1], *(f32 *) &args[-2]);
}
