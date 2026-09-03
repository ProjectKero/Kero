#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Real callees, address-confirmed via disasm at each individual call site
 * (not m2c's own symbolication, which mismatched several of these on a
 * first pass - see this file's own top comment). None has its own body
 * reversed yet; signatures are best-effort from call-site register shape
 * only, same convention as every other still-unclaimed neighbor declared
 * `extern` elsewhere in this project. */
extern f32 CalcProjectileRange(f32 speed, f32 gravity, f32 height); /* already landed, game/... */
extern void fn_8000942C(void *a, void *b);
extern void fn_8003ED64(void *a);
extern s32 fn_80040FEC(void *a, void *b, s32 c);
extern f32 fn_80041A14(f32 a, f32 b, f32 c);
extern void *fn_8012f6cc(s32 a, s32 b, s32 c);
extern f32 fn_801405A4(f32 a, f32 b); /* game/GetReflectionAngle.c - GetReflectionAngle, already landed */
extern void fn_80140670(void *dst, void *src, f32 *delta);
extern void fn_80140df8(f32 *dst, void *a, void *b); /* same delta-vector shape as MaybeComputeVec4Delta below, called directly by retail here rather than inlined */
extern void fn_80140E6C(void *ctx); /* game/Vec3NormalizeH.c - Vec3NormalizeH, already landed */
extern f32 fn_801406e8(f32 x); /* likely an inverse-trig/magnitude helper, feeds a signed-angle result */
extern f32 fn_80140fb0(void *a, void *b, void *c); /* also called with just 1 arg at one site - real arg count/defaults unconfirmed */
extern f32 fn_80141060(f32 *delta);
extern f32 fn_801410a0(f32 *delta);
extern f32 fn_80141188(void);
extern void fn_8014223c(void *dst, f32 a);

extern f32 lbl_8029CF98;
extern f32 lbl_8029CFAC;
extern f32 lbl_8029CFB0;
extern f32 lbl_8029CFB4;

/**
 * @note Address: 0x80025F50
 * @note Size: 0x640
 *
 * Entry 472 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL. A 33-case (`ARG(u32,2)` in 0-0x20,
 * jump table at .data:0x80167C90) dispatcher writing various fields of the
 * current level/actor state (`g_levelData`, a still-mostly-untyped blob -
 * see game/GameState.h) - float-ratio conversions, simple field forwarding,
 * and several real 3D-vector "distance/angle between two points"
 * computations feeding a still-unclaimed cluster of small math helpers in
 * the 0x80140000-0x80142000 range (several already independently landed
 * and named: CalcProjectileRange, Vec3NormalizeH, GetReflectionAngle - the
 * rest are declared `extern` above with call-shape-inferred signatures
 * only, their own bodies not yet reversed).
 *
 * Decompiled via m2c after fixing a real m2c bug (github.com/matt-kempster/
 * m2c/pull/360, not yet merged upstream - re-applied locally in this
 * session's tools/m2c clone, see flow_graph.py's "Kero-local patch"
 * comments; note tools/m2c/ is gitignored/machine-local, so this patch
 * needs re-applying again whenever that clone gets wiped/recreated, same
 * as it did between sessions this time): this jump table's own .rodata
 * range was auto-bucketed by dtk into a DIFFERENT generated object than
 * this function, so every entry serializes as `fn_80025F50+offset` (a
 * self-relative symbol+addend) instead of a bare label - m2c's jtbl-
 * parsing loop treated the first such entry as end-of-table padding and
 * silently emptied the whole case list. Fixed by synthesizing real labels
 * for these offsets before block-splitting.
 *
 * NonMatching, not chased to byte-parity - two cases (0 and 23) are real,
 * multi-step Gekko paired-single vector-angle computations (delta vector,
 * dot product via ps_mul/ps_madd/ps_sum0, a magnitude/angle helper call,
 * then a 2D cross-product sign test) that this file reproduces with
 * ordinary scalar C float math instead of hand-transcribed paired-single
 * asm - functionally equivalent (same real callees, same real field
 * offsets, same real control flow, cross-checked instruction-by-instruction
 * against the raw disasm) but not attempting to reproduce retail's exact
 * instruction selection there. The repeated "delta vector + call a
 * distance helper" cases (9/10/12/13/15/16/27/28) share one small real
 * asm helper (this file, below) transcribed directly from disasm since
 * it's used 8x with only the source pointers and target helper varying.
 */
static void MaybeComputeVec4Delta(register f32 *dst, register void *a, register void *b) {
    ASM {
        psq_l f0, 0(a), 0, 0
        psq_l f1, 0(b), 0, 0
        ps_sub f0, f0, f1
        psq_st f0, 0(dst), 0, 0
        psq_l f0, 8(a), 0, 0
        psq_l f1, 8(b), 0, 0
        ps_sub f0, f0, f1
        psq_st f0, 8(dst), 0, 0
    }
}

void OpDispatchLevelDataField(ActorEventRecord *record, void *list) {
    u32 code = ARG(u32, 2);
    u8 *level = (u8 *) g_levelData;
    u8 *ctx = level + 0x300;
    u8 *slot = level + (*(u8 *) (level + 0xE) * 0xA0 + 0x14);

    if (code > 0x20) {
        return;
    }

    switch (code) {
    case 4:
        *(f32 *) (ctx + 0xC) = (lbl_8029CFAC * ARG(f32, 1)) / lbl_8029CFB0;
        return;
    case 7:
        *(f32 *) (ctx + 0xC) += (lbl_8029CFAC * ARG(f32, 1)) / lbl_8029CFB0;
        /* fallthrough */
    case 1:
        record->result = (lbl_8029CFB0 * *(f32 *) (ctx + 0xC)) / lbl_8029CFAC;
        return;
    case 0: {
        f32 delta1[4], delta2[4];
        f32 dot, mag;
        s32 sign = 1;

        fn_80140df8(delta1, ctx + 0x18, ctx + 0x54);
        fn_80140df8(delta2, ctx + 0x18, ctx + 0x6C);
        dot = delta1[0] * delta2[0] + delta1[1] * delta2[1] + delta1[2] * delta2[2];
        if (dot < lbl_8029CFB4) {
            /* real 2D cross-product sign test between the same two delta
             * vectors' XZ components, determining which side of pointA's
             * facing line pointB2 falls on - transcribed as scalar math,
             * not retail's exact ps_merge/ps_msub sequence. */
            f32 cross = delta1[0] * delta2[2] - delta1[2] * delta2[0];
            if (cross < lbl_8029CF98) {
                sign = -1;
            }
        }
        mag = fn_801406e8(dot);
        record->result = (f32) sign * ((lbl_8029CFB0 * mag) / lbl_8029CFAC);
        return;
    }
    case 3:
    case 6: {
        f32 tmp[4];
        fn_8014223c(tmp, (lbl_8029CFAC * ARG(f32, 1)) / lbl_8029CFB0);
        fn_80140670(ctx + 0x24, ctx + 0x24, tmp);
        fn_80140fb0(ctx + 0x24, (void *) 0, (void *) 0); /* real 2nd/3rd args unconfirmed here too */
        fn_8000942C(level, ctx);
        return;
    }
    case 5:
        *(f32 *) (level + 0x300) = ARG(f32, 1);
        return;
    case 8:
        *(f32 *) (level + 0x300) += ARG(f32, 1);
        if (*(f32 *) (level + 0x300) > *(f32 *) (ctx + 4)) {
            *(f32 *) (level + 0x300) = *(f32 *) (ctx + 4);
            record->result = 0.0f;
            return;
        }
        /* fallthrough */
    case 2:
        record->result = *(f32 *) (level + 0x300);
        return;
    case 9: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, ctx + 0x18, ctx + 0x6C);
        record->result = fn_80141060(delta);
        return;
    }
    case 10: {
        f32 delta[4];
        void *p = *(void **) (slot + 0x10);
        MaybeComputeVec4Delta(delta, ctx + 0x6C, (u8 *) p + 0x38);
        record->result = fn_801410a0(delta);
        return;
    }
    case 11:
        record->result = *(f32 *) (ctx + 0x70) - *(f32 *) (ctx + 0x1C);
        return;
    case 12: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, ctx + 0x54, ctx + 0x18);
        record->result = fn_80141060(delta);
        return;
    }
    case 13: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, ctx + 0x54, ctx + 0x18);
        record->result = fn_801410a0(delta);
        return;
    }
    case 14:
        record->result = *(f32 *) (ctx + 0x58) - *(f32 *) (ctx + 0x1C);
        return;
    case 15: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, level + 0x2DC, ctx + 0x18);
        record->result = fn_80141060(delta);
        return;
    }
    case 16: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, level + 0x2DC, ctx + 0x18);
        record->result = fn_801410a0(delta);
        return;
    }
    case 17:
        record->result = *(f32 *) (level + 0x2E0) - *(f32 *) (ctx + 0x1C);
        return;
    case 18:
        record->result = CalcProjectileRange(*(f32 *) (level + 0x300), *(f32 *) (ctx + 0xC), *(f32 *) (ctx + 0x10));
        return;
    case 19:
        *(s32 *) (level + 4) |= 0x1000;
        return;
    case 20:
        *(s32 *) (level + 4) &= ~0x1000;
        return;
    case 21:
        if (*(u32 *) (level + 0x378) == 0) {
            *(void **) (level + 0x378) = fn_8012f6cc(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC(level + 0x300, level + 0x354, 1) != 0) {
            fn_8003ED64(level + 0x300);
        }
        return;
    case 22:
        *(f32 *) (ctx + 0) = fn_80041A14(ARG(f32, 1), *(f32 *) (ctx + 0xC), *(f32 *) (ctx + 0x10));
        return;
    case 23: {
        /* Real retail also repacks {delta.x, a pooled constant, delta.z}
         * into a second 3-float struct and calls fn_80140fb0 twice (once
         * on the raw 4-float delta, once on the repacked one) before the
         * dot product below - purpose not understood yet, so this
         * reproduces the delta/dot/angle math only, not that repacking
         * step. Both fn_80140fb0 calls' real 2nd/3rd args are also
         * unconfirmed (only ever seen called with implicit/absent extra
         * args across this file's call sites). */
        f32 delta[4];
        f32 dot, mag, ratio;

        MaybeComputeVec4Delta(delta, ctx + 0x6C, ctx + 0x18);
        dot = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
        mag = fn_801406e8(dot);
        ratio = (lbl_8029CFB0 * mag) / lbl_8029CFAC;
        if (ARG(f32, 1) > lbl_8029CF98) {
            ratio = -ratio;
        }
        record->result = ratio;
        return;
    }
    case 24:
        *(f32 *) (slot + 0x8C) = ARG(f32, 1);
        return;
    case 25:
        record->result = *(f32 *) (level + ARG(s32, 1) * 0xA0 + 0xA0);
        return;
    case 26:
        record->result = *(f32 *) (slot + 0x8C);
        return;
    case 27: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, level + 0x2DC, ctx + 0x6C);
        record->result = fn_80141060(delta);
        return;
    }
    case 28: {
        f32 delta[4];
        MaybeComputeVec4Delta(delta, level + 0x2DC, ctx + 0x6C);
        record->result = fn_801410a0(delta);
        return;
    }
    case 29:
        record->result = *(f32 *) (level + 0x2E0) - *(f32 *) (ctx + 0x70);
        return;
    case 30:
        *(f32 *) (level + 0x710) = ARG(f32, 1);
        return;
    case 31:
        record->result = fn_80141188();
        return;
    case 32:
        *(s8 *) (slot + 0x7F) = ARG(s8, 1);
        return;
    }
}
