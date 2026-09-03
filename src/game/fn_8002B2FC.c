#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>

extern Vec lbl_80144574;

/* Real function only reads its first 2 params (u16 flags16, void *pos)
 * per game/InvokeMarkerCallbackA.c - the extra 2 args here match the
 * retail call site's own register setup (r5/f1 genuinely loaded before
 * the `bl`) but are dead at the callee. */
extern void MaybeInvokeMarkerCallbackA(s32 a, void *pos, s32 c, f32 d);

/**
 * @note Address: 0x8002B2FC
 * @note Size: 0x88
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Same shape as
 * game/fn_8002B200.c, except the starting Vec3 is a fixed constant
 * (lbl_80144574) rather than argSlots values: walks a singly-linked
 * list starting at list[-3] (next pointer at each node's own +0x0),
 * accumulating each node's own Vec3 at +0x38/+0x3C/+0x40 into it (real
 * Gekko paired-single add - see kero_ps_math_asm_blocks memory - hand-
 * transcribed directly from disasm). Finally forwards the accumulated
 * Vec3 (plus list[-4], list[-1], list[-2]) to
 * MaybeInvokeMarkerCallbackA.
 *
 * NOT byte-matched (2/35 words differ): retail loads the final
 * list[-2]/list[-1] pair in the opposite order (float before int) -
 * a pure MWCC -O4 scheduling tie-break, not a logic difference; every
 * other instruction (including the whole-struct constant copy and the
 * hand-transcribed ps_add loop) matches byte-for-byte.
 */
void fn_8002B2FC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *iter = (void *) args[-3];
    Vec vec = lbl_80144574;

    while (iter != NULL) {
        register f32 ps0, ps1, ps2, ps3;
        register u8 *node = iter;
        register f32 *out = (f32 *) &vec;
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

    MaybeInvokeMarkerCallbackA(args[-4], &vec, args[-1], *(f32 *) &args[-2]);
}
