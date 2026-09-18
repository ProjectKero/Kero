#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/CalcProjectileRange.h"
#include "game/SinCosPoly.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/fn_80006AA4.h"
#include "game/fn_800224DC.h"
#include "game/fn_80041A14.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A2114.h"
#include "game/fn_800ABF8C.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SwitchAnimChannel.h"
#include "game/fn_8012F588.h"
#include "game/fn_80134D70.h"
#include "game/FindNearestNodeAndStoreResult.h"
#include "game/FreeIndexedElementArray.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80008FAC.h"
#include "game/fn_80041610.h"
#include "game/fn_800BDAA8.h"
#include "game/RunTypeDispatchTableLoop.h"
#include "game/ResolvedCourseHandle.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;
extern void fn_800111F4(s32 a, s32 b);
/* Not yet decompiled (still an auto blob) - real 4-arg call shape
 * confirmed via this function's own tail call. */
extern void fn_80010F90(s32 a, s32 b, s32 c, s32 d);

extern f32 kRoundDataField0x3CZero; /* 0.0f */
extern u8 lbl_8016E7B0[]; /* real array shape unconfirmed */
extern u8 lbl_8016E850[]; /* per-entry 0x2C-byte record table, real shape unconfirmed */
extern void *g_renderSlotHandleTable;
extern void *lbl_8029A810;
extern u8 lbl_8029BD80; /* signed slot index, -1..3 */
extern u8 lbl_8029C15C[]; /* per-slot index-remap table, real shape unconfirmed */
extern f32 lbl_8029E9D8;
extern f32 lbl_8029E9E4;
extern f32 lbl_8029E9F4;
extern f32 lbl_8029E9F8;
extern f32 lbl_8029EA00;
extern f32 lbl_8029EA04;
extern f32 lbl_8029EA08;

/**
 * @note Address: 0x80096EE4
 * @note Size: 0x8C4
 * @note Match: 70.45%
 *
 * Level-state per-turn setup helper, sibling of game/SetupLevelStateTurn.c/
 * game/SetupAimTurnState.c (same aim/turn subsystem shape). Differs from
 * those 2 in its opening section: looks up an optional per-slot config
 * record (`var_r24`, from `lbl_8016E850` indexed via `lbl_8029C15C`
 * remapped by the current `lbl_8029BD80` slot, valid only for slot
 * indices 0-3) and, when present, overrides several of the newly
 * active slot's own position/velocity/max-power fields from it instead
 * of the defaults. Computes the ballistic power value the same way as
 * game/SetupLevelStateTurn.c (`CalcProjectileRange`/`ComputeXZDistance`/
 * `SinCosPoly` plus the same hand-transcribed 3-iteration paired-single
 * rsqrt refine m2c can't decode). Finishes with an extra tail block
 * (not present in the 2 siblings) that clamps `arg1`'s own signed
 * 0xE/0xF stick-tilt bytes to a `-4`-biased magnitude and forwards
 * them to `fn_80010F90`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_80096EE4_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode.
 * NonMatching first pass - real struct shapes for `arg0`/the per-slot
 * player record/`var_r24`'s own config record kept as raw M2C_FIELD
 * offset casts, not independently confirmed. UPDATED 2026-09-10: fixed a
 * real `lbl_80262718` extern-type bug (stray `void *` instead of the real
 * `u8[0x3C0]` array), same bug found and fixed across 5 files this pass -
 * see game/MaybeUpdateCourseSelectHintSubmenu.c for the full writeup.
 * 69.63% -> 70.41% fuzzy; not chased further.
 */
s32 SetupBallisticPowerTurnState(void *arg0, void *arg1) {
    void *actorManager = g_actorManager;
    void *cfg = NULL;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *tmp;

        if ((s8) lbl_8029BD80 >= 0 && (s8) lbl_8029BD80 < 4) {
            cfg = lbl_8016E850 + (lbl_8029C15C[(s8) lbl_8029BD80 * 2] * 0x2C);
        }

        tmp = M2C_FIELD(arg0, void **, 0x7B0);
        if (tmp != NULL) {
            GameHeapFree(tmp);
            M2C_FIELD(arg0, void **, 0x7B0) = NULL;
        }

        if (M2C_FIELD(arg0, s32 *, 4) & 0x10400000) {
            fn_800A2114(M2C_FIELD(arg0, ScaleRecord **, 0x85F4), 0, 0);
            M2C_FIELD(arg0, s8 *, 0x778) = 6;
            M2C_FIELD(arg0, f32 *, 0x8604) = (f32) kRoundDataField0x3CZero;
            if (!(M2C_FIELD(arg0, s32 *, 4) & 0x400000)) {
                M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
                if ((u8) M2C_FIELD(arg0, u8 *, 0xC) > 1U) {
                    s32 i = 0;
                    s32 slot = M2C_FIELD(arg0, u8 *, 0xE) + 1;
                    M2C_FIELD(arg0, u8 *, 0x77A) = 0U;
                    for (;;) {
                        u8 count = M2C_FIELD(arg0, u8 *, 0xC);
                        if (i >= (s32) count) {
                            slot = 0;
                            break;
                        }
                        if (slot >= (s32) count) {
                            slot -= count;
                            M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                        }
                        if ((u8) M2C_FIELD((u8 *) arg0 + (slot * 0xA0), u8 *, 0x16) != 0) {
                            break;
                        }
                        i += 1;
                        slot += 1;
                    }
                    M2C_FIELD(arg0, u8 *, 0xE) = (u8) slot;
                } else {
                    M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                    M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                }
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xED9FC11F);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x77A) != 0) {
                if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == 0) {
                    M2C_FIELD(arg0, u16 *, 0x2CC) = 0x3E8U;
                } else {
                    u16 t = M2C_FIELD(arg0, u16 *, 0x2CC);
                    if (t > 0x3E8U) {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = 0x384U;
                    } else {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = (u16) (t - 0x64);
                    }
                    M2C_FIELD(arg0, u8 *, 0x803) = (u8) (M2C_FIELD(arg0, u8 *, 0x803) + 1);
                }
            }
            M2C_FIELD(arg0, s8 *, 0x77B) = 0;
            {
                void *slotRec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                u8 anim = M2C_FIELD(slotRec, u8 *, 0x80);
                if ((s8) anim > 0) {
                    M2C_FIELD(slotRec, u8 *, 0x80) = 0U;
                    M2C_FIELD(slotRec, s8 *, 0x76) = (s8) anim;
                    M2C_FIELD(slotRec, s8 *, 0x77) = 6;
                    fn_80006AA4(0);
                }
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, M2C_FIELD(arg0, u8 *, 0xF));
            }
        }

        {
            void *cur = (u8 *) arg0 + 0x14;
            s32 i = 0;
            M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), s8 *, 0x84) = 3;
            while (i < (s32) M2C_FIELD(arg0, u8 *, 0xC)) {
                s32 mask = (i == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0xDFFFFFBF : (0x20000000 | 0x40);
                s32 apply = (i == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0 : 1;
                void *c1 = M2C_FIELD(cur, void **, 4);
                void *c2 = M2C_FIELD(cur, void **, 8);
                void *c3 = M2C_FIELD(cur, void **, 0xC);
                void *c4 = M2C_FIELD(cur, void **, 0x10);
                void *c5 = M2C_FIELD(cur, void **, 0x14);

                if (apply) {
                    M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) | mask);
                    if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) | mask);
                    if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) | mask);
                    M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) | mask);
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) | mask);
                } else {
                    M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) & mask);
                    if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) & mask);
                    if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) & mask);
                    M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) & mask);
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) & mask);
                }
                i += 1;
                cur = (u8 *) cur + 0xA0;
            }
        }

        {
            void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            void *anim;
            void *newActor;
            f32 velY;

            M2C_FIELD(rec, u8 *, 0) = (u8) M2C_FIELD(rec, u8 *, 1);
            anim = M2C_FIELD(rec, void **, 0x10);
            velY = M2C_FIELD(rec, f32 *, 4);
            M2C_FIELD(M2C_FIELD(anim, void **, 0x74), void **, 0x118) = (u8 *) rec + 0x40;

            {
                u8 slot8 = M2C_FIELD(arg0, u8 *, 0x803);
                if (M2C_FIELD(g_renderSlotHandleTable, void **, 0x18) != NULL) {
                    void *entry = M2C_FIELD(g_renderSlotHandleTable, void **, 0x18);
                    void *base = M2C_FIELD((u8 *) ((ActorManager *) actorManager)->shapeTable + (M2C_FIELD(entry, u16 *, 0x14) * 8), void **, 8);
                    s32 slot5 = slot8;
                    void *cursor = (u8 *) base + 0x20;
                    s32 j = 0;
                    u8 *src;

                    if (slot5 > 7) {
                        slot5 = 7;
                    }
                    src = lbl_8016E7B0 + (slot5 * 4);
                    while (j < (s32) M2C_FIELD(base, u16 *, 0xE)) {
                        void *slotTex = GetMessageTexCacheSlot(M2C_FIELD(lbl_8029A810, void **, 0x1168), M2C_FIELD(cursor, u16 *, 0xE));
                        j += 1;
                        M2C_FIELD(slotTex, u8 *, 0) = src[0];
                        M2C_FIELD(slotTex, u8 *, 1) = src[1];
                        M2C_FIELD(slotTex, u8 *, 2) = src[2];
                        cursor = (u8 *) cursor + M2C_FIELD(cursor, s32 *, 0x20);
                    }
                }
            }

            fn_800111F4(M2C_FIELD(rec, s32 *, 4), 0);
            if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                fn_800111F4(M2C_FIELD(rec, s32 *, 8), 0);
            }
            if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                fn_800111F4(M2C_FIELD(rec, s32 *, 0xC), 0);
            }
            fn_800224DC((s32) anim, 0);
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xBFFFFFFC);

            newActor = fn_800ABF8C(actorManager, 0);
            M2C_FIELD(newActor, s8 *, 0x2F0) = 1;
            fn_800BDA6C(newActor);
            SetupVec3AddPairedSingle(newActor, M2C_FIELD(rec, void **, 4), kRoundDataField0x3CZero, lbl_8029E9F4, kRoundDataField0x3CZero);
            fn_800BDAA8(newActor, (u8 *) M2C_FIELD(rec, void **, 4) + 0x5C, 1);

            M2C_FIELD(arg0, s32 *, 0x318) = M2C_FIELD(anim, s32 *, 0x38);
            M2C_FIELD(arg0, f32 *, 0x31C) = (f32) M2C_FIELD(anim, f32 *, 0x3C);
            M2C_FIELD(arg0, s32 *, 0x320) = (s32) M2C_FIELD(anim, s32 *, 0x40);

            if (cfg != NULL) {
                f32 adjusted;
                M2C_FIELD(arg0, f32 *, 0x354) = (f32) M2C_FIELD(cfg, f32 *, 0x14);
                M2C_FIELD(arg0, f32 *, 0x35C) = M2C_FIELD(cfg, f32 *, 0x18);
                M2C_FIELD(arg0, f32 *, 0x358) = (f32) kRoundDataField0x3CZero;
                FindNearestNodeAndStoreResult((s32) g_actorManager->field0x1C, (u8 *) arg0 + 0x354, &adjusted, M2C_FIELD(cfg, f32 *, 0x18));
                M2C_FIELD(arg0, f32 *, 0x358) = adjusted;
                M2C_FIELD(arg0, f32 *, 0x30C) = (f32) M2C_FIELD(cfg, f32 *, 0x20);
                M2C_FIELD(arg0, f32 *, 0x38C) = (f32) M2C_FIELD(cfg, f32 *, 0x24);
                M2C_FIELD(arg0, f32 *, 0x324) = (f32) M2C_FIELD(cfg, f32 *, 0xC);
                M2C_FIELD(arg0, f32 *, 0x32C) = (f32) M2C_FIELD(cfg, f32 *, 0x10);
                M2C_FIELD(anim, f32 *, 0x44) = (f32) M2C_FIELD(cfg, f32 *, 0x10);
                M2C_FIELD(anim, f32 *, 0x4C) = (f32) -M2C_FIELD(cfg, f32 *, 0xC);
                M2C_FIELD(anim, f32 *, 0x5C) = (f32) M2C_FIELD(cfg, f32 *, 0xC);
                M2C_FIELD(anim, f32 *, 0x64) = (f32) M2C_FIELD(cfg, f32 *, 0x10);
                M2C_FIELD(anim, f32 *, 0x54) = (f32) lbl_8029E9F4;
                M2C_FIELD(anim, f32 *, 0x60) = (f32) kRoundDataField0x3CZero;
                M2C_FIELD(anim, f32 *, 0x48) = (f32) kRoundDataField0x3CZero;
                M2C_FIELD(anim, f32 *, 0x58) = (f32) kRoundDataField0x3CZero;
                M2C_FIELD(anim, f32 *, 0x50) = (f32) kRoundDataField0x3CZero;
            }

            fn_80140E6C((u8 *) arg0 + 0x324);

            /* Real Gekko paired-single scale of 2 Vec2-shaped fields by
             * a scalar derived from `lbl_8029E9F8 * arg0->0x2F4` - same
             * class as game/SetupLevelStateTurn.c's own fn_800ABF8C-adjacent
             * block (dead store, confirmed via disasm no call consumes
             * these values as arguments here either). */
            {
                register f32 ps_scale, ps_a, ps_b;
                register f32 *pScale = &lbl_8029E9F8;
                register f32 *pF2F4 = (f32 *) ((u8 *) arg0 + 0x2F4);
                register f32 *pPair1 = (f32 *) ((u8 *) arg0 + 0x2E8);
                register f32 *pPair2 = (f32 *) ((u8 *) arg0 + 0x2F0);
                register f32 *pOut1 = (f32 *) ((u8 *) arg0 + 0x330);
                register f32 *pOut2 = (f32 *) ((u8 *) arg0 + 0x338);
#ifdef __MWERKS__ // clang-format off
                ASM {
                    lfs      ps_scale, 0(pScale)
                    lfs      ps_a, 0(pF2F4)
                    fmuls    ps_scale, ps_scale, ps_a
                    psq_l    ps_a, 0(pPair1), 0, 0
                    psq_l    ps_b, 0(pPair2), 1, 0
                    ps_muls0 ps_a, ps_a, ps_scale
                    ps_muls0 ps_b, ps_b, ps_scale
                    psq_st   ps_a, 0(pOut1), 0, 0
                    psq_st   ps_b, 0(pOut2), 1, 0
                }
#endif // clang-format on
            }

            M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), f32 *, 0x18);
            M2C_FIELD(arg0, f32 *, 0x300) = fn_80041A14(lbl_8029E9D8 * velY, M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310));
            M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
            if (cfg != NULL) {
                M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(cfg, f32 *, 0x1C);
            }
            M2C_FIELD(arg0, f32 *, 0x388) = (f32) kRoundDataField0x3CZero;
            M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(rec, f32 *, 0x4C);

            {
                register f32 dist;
                f32 delta[4];
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) ((u8 *) arg0 + 0x318);
                register f32 *pB = (f32 *) ((u8 *) arg0 + 0x2DC);
                register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 1, 0
                    psq_l    ps_b0, 0(pB), 1, 0
                    psq_l    ps_a1, 8(pA), 1, 0
                    psq_l    ps_b1, 8(pB), 1, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 1, 0
                }
#endif // clang-format on
                dist = ComputeXZDistance(delta);

                if (dist < lbl_8029E9E4) {
                    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 1);
                } else {
                    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFE);
                }

                for (;;) {
                    s32 done = 1;
                    if (CalcProjectileRange(M2C_FIELD(arg0, f32 *, 0x300), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310)) > dist) {
                        f32 sp8, spC, dz, gate;

                        SinCosPoly(&sp8, &spC, -M2C_FIELD(arg0, f32 *, 0x30C));
                        dz = M2C_FIELD(arg0, f32 *, 0x2E0) - M2C_FIELD(arg0, f32 *, 0x31C);
                        gate = lbl_8029E9E4 * ((spC * (dist * sp8)) - (spC * (dz * spC)));

                        if (gate > kRoundDataField0x3CZero) {
                            register f32 ps_dz, ps_coef, ps_num, ps_inv, ps_tmp;
                            register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                            register f32 num = (lbl_8029EA00 * M2C_FIELD(arg0, f32 *, 0x310));
                            register f32 divVal = num / gate;
                            register f32 result;
#ifdef __MWERKS__ // clang-format off
                            ASM {
                                psq_l    ps_coef, 0(pNRCoef), 0, 0
                                ps_rsqrte ps_inv, divVal
                                fmuls    ps_tmp, ps_inv, ps_inv
                                ps_muls1 ps_inv, ps_inv, ps_coef
                                fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                fmuls    ps_inv, ps_tmp, ps_inv
                                fmuls    ps_tmp, ps_inv, ps_inv
                                ps_muls1 ps_inv, ps_inv, ps_coef
                                fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                fmuls    ps_inv, ps_tmp, ps_inv
                                fmuls    ps_tmp, ps_inv, ps_inv
                                ps_muls1 ps_inv, ps_inv, ps_coef
                                fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                fmuls    ps_tmp, ps_tmp, ps_inv
                                fmuls    ps_tmp, ps_tmp, divVal
                                fmuls    ps_dz, dist, ps_tmp
                                fmr      result, ps_dz
                            }
#endif // clang-format on
                            M2C_FIELD(arg0, f32 *, 0x300) = result;

                            if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                                if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
                                    M2C_FIELD(arg0, f32 *, 0x300) = M2C_FIELD(arg0, f32 *, 0x304);
                                } else {
                                    if (M2C_FIELD(arg0, f32 *, 0x30C) < lbl_8029EA04) {
                                        u16 rank;
                                        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
                                            M2C_FIELD(arg0, void **, 0x378) = fn_8012F588(0xC, 0x100, 0x40);
                                        }
                                        if ((fn_80041610((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, &rank) > 0) && ((s32) rank < (s16) M2C_FIELD(arg0, s16 *, 0x37C))) {
                                            done = 0;
                                            M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029EA08);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (done) {
                        break;
                    }
                }
            }

            if ((u32) M2C_FIELD(arg0, u32 *, 0x378) != 0U) {
                /* real 1-arg call - was called as MaybeFreeIndexedElementArray()
                 * with zero args, silently working only because the field
                 * just tested above was still register-resident (see
                 * kero_header_consolidation extern-cleanup sweep). */
                MaybeFreeIndexedElementArray((void *) M2C_FIELD(arg0, u32 *, 0x378));
                M2C_FIELD(arg0, u32 *, 0x378) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0x36C) = (f32) M2C_FIELD(arg0, f32 *, 0x2DC);
            M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) - lbl_8029E9F4);
            M2C_FIELD(arg0, f32 *, 0x374) = (f32) M2C_FIELD(arg0, f32 *, 0x2E4);
            M2C_FIELD(arg0, s32 *, 0x294) = 0;
            M2C_FIELD(arg0, s8 *, 0x85F2) = 0;
            RunTypeDispatchTableLoop(newActor, 0x3C, (u8 *) arg0 + 0x10000, M2C_FIELD(arg0, f32 *, 0x2E0));
            M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
        }
    }

    if ((arg1 == NULL) || ((u8) M2C_FIELD(arg0, u8 *, 1) != 1) || (M2C_FIELD(arg1, s32 *, 8) & 0x100)) {
        return 1;
    }

    {
        s8 tiltX = M2C_FIELD(arg1, s8 *, 0xE);
        s8 tiltY = M2C_FIELD(arg1, s8 *, 0xF);
        s32 magX = (tiltX < 0 ? -tiltX : tiltX) - 4;
        s32 magY = (tiltY < 0 ? -tiltY : tiltY) - 4;

        if (!((magX > 0) || (magY > 0))) {
            magX = 0;
            magY = 0;
        } else {
            if (tiltX < 0) {
                magX = -magX;
            }
            if (tiltY < 0) {
                magY = -magY;
            }
        }
        fn_80010F90(M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), s32 *, 0x18), magX, magY, (s32) g_actorManager->primaryWidget);
    }
    return -1;
}
