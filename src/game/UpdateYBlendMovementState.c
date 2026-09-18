#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/fn_800224DC.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/Vec3NormalizeH.h"
#include "game/BuildRotationMatrices.h"
/* fn_80140DE4's shared header (game/fn_80140DE4.h) types its 2nd param
 * f32* - this call site passes a u8*-typed pointer expression
 * (`obj + 0xf8`), which MWCC refuses to implicitly convert to f32*
 * (verified: "illegal implicit conversion from 'unsigned char *' to
 * 'float *'"). Kept local with the wider void* param instead. */
extern void fn_80140DE4(void *heading, void *out);
#include "game/fn_80141044.h"
#include "game/fn_80134D70.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/fn_80041A14.h"
#include "game/UpdateSwingCorridorMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/fn_80006F3C.h"
#include "game/fn_80011DD0.h"
#include "game/fn_8001211C.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_8004F6A4.h"
#include "game/fn_8004FA08.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/ResolvedCourseHandle.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_levelData;
extern const f32 kHalf; /* 0.5f */
extern u8 lbl_80166450[];
extern u8 lbl_80168EE0[];
/* Real type is a pointer (see game/InitRumbleChannelPattern.h's own doc
 * comment) - was wrongly `extern f32` here, which would pass it through
 * a float register instead of r3; fixed. */
extern void *lbl_8029C068;
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CAF0;
extern f32 lbl_8029CAF4;
extern f32 lbl_8029CAFC;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB18;
extern f32 lbl_8029CB38;
extern f32 lbl_8029CB64;
extern f32 lbl_8029CB6C;
extern f32 lbl_8029CB78;
extern f32 lbl_8029CB7C;
extern f32 lbl_8029CB80;

/* Still-undecompiled callees out of this pass's scope - signatures
 * inferred strictly from this function's own real disasm at each call
 * site, not chased transitively. */
extern void fn_8004F678(void *levelData);
/* fn_8001C3B8's real arity is genuinely ambiguous across this cluster's
 * own call sites (UpdateSwingRotationMovementState calls it with just 3
 * args; here a 4th word is also live at the real `bl`) - kept as the
 * richest confirmed shape for THIS file's own call, not reconciled
 * against UpdateSwingRotationMovementState.c's simpler one. A prior
 * version of this comment claimed that 4th value was "the pre-update Y
 * position, resident in f2" - re-verified against real disasm and both
 * halves were wrong: by the actual `bl`, the live register is r5 (a
 * GPR, not f2/any FPR), and its value is the raw bits of the
 * already-updated (post `posY += obj->0x9c`) NEW posY - the exact same
 * word `self->0x3c` gets set to immediately before this call, reloaded
 * from the same stack slot (`lwz r5, ...` right after `stfs f0, ...`),
 * not a fresh subtraction back to the pre-blend value. Declared s32 (a
 * raw-bits GPR forward, not a real float register argument), matching
 * this cluster's established fn_800AFFB4 idiom below. */
extern s32 fn_8001C3B8(void *actor, void *obj, f32 dt, s32 newPosYBits);
/* fn_800AFFB4's own `out` argument is a pointer into the MIDDLE of a
 * caller-owned scratch record (see game/UpdateCorridorFollowMovementState.c's own doc
 * comment for the full writeup of this cluster-wide idiom). Some call
 * sites in this function additionally leave a 2nd word live in a
 * register beyond `out`/`y` - not confirmed as a real 3rd argument
 * (same unresolved ambiguity noted in game/UpdateCorridorFollowMovementState.c), so kept at
 * this cluster's already-established 2-arg shape for consistency. */
extern s32 fn_800AFFB4(void *out, s32 y);
#include "game/InitRumbleChannelPattern.h"
#include "game/fn_8003E43C.h"

/**
 * @note Address: 0x8001B718
 * @note Size: 0xCA0
 * @note Match: 70.05%
 *
 * Largest sibling of the actor movement/collision cluster filling this
 * whole 0x800114F4-0x80021000 span (UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/
 * UpdateSwingRotationMovementState/UpdateYWindowMovementState). Shares UpdateSwingRotationMovementState's own entry dispatch
 * shape (bit 0x80000000 forwards to UpdateSwingCorridorMovementState or UpdateSwingRotationMovementState; bit
 * 0x800 clears and re-derives a fixed local frame from `self->0x5c` via
 * a Gekko cross-product against `lbl_80166450`'s row, then tries
 * fn_80011DD0/fn_8001211C against the shared `lbl_80168EE0` per-segment
 * table) and its own tail (fixed-axis cross-product/rotation, then the
 * standard collision-dispatch block).
 *
 * The middle section blends `self`'s cached Y toward `obj->0x9c` (a
 * target), scaled by `obj->0xa4*obj->0x10` when clamped by
 * `lbl_8029CB08`, classifies the blended position against the movement
 * band (fn_800AFFB4, out of scope) twice (once to decide whether to
 * spawn a trail-marker record when the actor is moving the "wrong way"
 * relative to `obj->0xa8`'s sign, matching game/UpdateCorridorFollowMovementState.c's own
 * spawn block; once more - only when NOT spawning - to nudge the
 * blended Y toward one of 3 band-boundary candidates before committing
 * it and calling fn_8001C3B8), then runs the same normalized-delta /
 * negate-if-wrong-way mirroring and swing-counter position-nudge blocks
 * as UpdateSwingRotationMovementState.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_8001B718_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math).
 */
void UpdateYBlendMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;

    if (*(u32 *) (obj + 0) & 0x80000000U) {
        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~0x4211) | 0x20;
        *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
        fn_8004F678(g_levelData);
        if (*(s32 *) (obj + 0) & 0x1000) {
            fn_800224DC((s32) arg0, 0x14);
            UpdateSwingCorridorMovementState(arg0, arg1, farg0);
            return;
        }
        fn_800224DC((s32) arg0, 0x13);
        UpdateSwingRotationMovementState(arg0, arg1, farg0);
        return;
    }

    if (*(s32 *) (obj + 0) & 0x800) {
        *(s32 *) (obj + 0) &= ~0x811;
        fn_80140DE4(self + 0x5c, obj + 0xf8);

        {
            register void *pSelf = self + 0x5c;
            register void *pRow = lbl_80166450 + 0xc;
            register void *dst = self + 0x44;
            ASM {
                psq_l f1, 0x0(pSelf), 0, 0
                lfs f25, 0x8(pRow)
                psq_l f2, 0x0(pRow), 0, 0
                ps_merge10 f0, f1, f1
                ps_mul f25, f1, f25
                lfs f26, 0x8(pSelf)
                ps_muls0 f1, f1, f2
                ps_msub f25, f2, f26, f25
                ps_msub f2, f2, f0, f1
                ps_merge11 f1, f25, f25
                ps_merge01 f2, f25, f2
                psq_st f1, 0x0(dst), 1, 0
                ps_neg f2, f2
                psq_st f2, 0x4(dst), 0, 0
            }
        }
        *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xc);
        *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
        *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);

        {
            u8 *seg = lbl_80168EE0 + *(u16 *) (obj + 0x78) * 0x14;
            if (fn_80011DD0(arg0, arg1, obj + 0x10, *(f32 *) seg) != 0 ||
                fn_8001211C(arg0, *(f32 *) seg) != 0) {
                *(s32 *) (obj + 0) |= 0x1000;
            }
        }

        *(u8 *) (obj + 0x47) = (u8) ((MTRandomSmall() & 3) + 3);
        if (!(*(s32 *) (obj + 0) & 0x10)) {
            *(s32 *) (obj + 0) |= 0x10;
            fn_8004FA08(arg0);
            MaybeInvokeMarkerCallbackB(0x150, self + 0x38, 100.0f);
        }
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    {
        f32 posX = *(f32 *) (self + 0x38);
        f32 posY = *(f32 *) (self + 0x3c);
        s32 posZ = *(s32 *) (self + 0x40);

        posY -= *(f32 *) (obj + 0x9c);
        {
            f32 rate = *(f32 *) (obj + 0xa4);
            f32 absRate = rate < 0.0f ? -rate : rate;
            if (absRate > lbl_8029CB08) {
                register void *pPos;
                register f32 scale = rate * *(f32 *) (obj + 0x10);
                f32 tmp[3];

                tmp[0] = posX;
                tmp[1] = posY;
                *(s32 *) &tmp[2] = posZ;
                pPos = tmp;
                {
                    register void *pVel = self + 0x5c;
                    ASM {
                        psq_l f3, 0x0(pVel), 0, 0
                        psq_l f1, 0x0(pPos), 0, 0
                        psq_l f2, 0x8(pVel), 1, 0
                        psq_l f0, 0x8(pPos), 1, 0
                        ps_madds0 f3, f3, scale, f1
                        ps_madds0 f2, f2, scale, f0
                        psq_st f3, 0x0(pPos), 0, 0
                        psq_st f2, 0x8(pPos), 1, 0
                    }
                }
                posX = tmp[0];
                posY = tmp[1];
                posZ = *(s32 *) &tmp[2];
            }
        }

        {
            s32 band;
            f32 bound;
            u8 st[0x30];

            band = fn_800AFFB4(st, *(s32 *) &posY);
            switch (band) {
            case 1:
                bound = *(f32 *) (st + 0x24);
                break;
            case 2:
                bound = *(f32 *) (st + 0x1c);
                break;
            case 3:
                bound = *(f32 *) (st + 0x1c);
                if (!((bound - posY) < lbl_8029CAF4)) {
                    bound = *(f32 *) (st + 0x24);
                }
                break;
            default:
                bound = posY;
                break;
            }

            if ((*(f32 *) (obj + 0xa8) > lbl_8029CAD4 && bound < posY) ||
                (*(f32 *) (obj + 0xa8) < lbl_8029CAD4 && bound > posY)) {
                if (!(*(u8 *) ((u8 *) *(void **) (obj + 0x118) + 0x26) & 2)) {
                    s32 zone;
                    if (*(s32 *) ((u8 *) g_levelData + 4) & 0x08000000) {
                        zone = -1;
                    } else {
                        zone = *(s32 *) ((u8 *) g_levelData + 0x29C);
                    }

                    if (zone != 0xA) {
                        s32 band2 = fn_800AFFB4(st, *(s32 *) &posX);

                        if (band2 != 0 && (*(s32 *) ((u8 *) *(void **) (st + 0x2c) + 0x10) & 0x1000)) {
                            /* Both sub-paths below fall through into the
                             * SAME "build and spawn the trail marker" tail
                             * (real disasm: the counter>4 path's
                             * fn_800224DC(0xE) is immediately followed by
                             * an unconditional branch INTO the
                             * fn_80141044/marker-build code, not a
                             * separate exit) - only the extra 0x14D/0xF4
                             * events and the fn_80006F3C-vs-fn_801420F8
                             * reflect step are skipped when the counter
                             * overflows. The whole spawn (either sub-path)
                             * then returns immediately - real disasm
                             * branches straight to this function's own
                             * epilogue, skipping the collision-dispatch
                             * tail below entirely for this frame. */
                            u8 counter = *(u8 *) (obj + 0x7e) + 1;
                            Mtx44 rotMtx;
                            f32 angle;
                            void *marker;

                            *(u8 *) (obj + 0x7e) = counter;

                            if (counter > 4U) {
                                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                                *(s32 *) ((u8 *) g_levelData + 4) |= 0x20;
                                MaybeInvokeMarkerCallbackB(0x118, self + 0x38, 100.0f);
                                fn_800224DC((s32) arg0, 0xE);
                            } else {
                                s32 vecOut[3];

                                MaybeInvokeMarkerCallbackB(0x14D, self + 0x38, 100.0f);
                                MaybeInvokeMarkerCallbackB(0xF4, self + 0x38, 100.0f);
                                *(s32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                                fn_8004F6A4(self + 0x38, arg0, g_levelData, lbl_8029CB78);

                                if (fn_80006F3C(vecOut) != 0) {
                                    *(s32 *) (obj + 0xf8) = vecOut[0];
                                    *(s32 *) (obj + 0xfc) = vecOut[1];
                                    *(s32 *) (obj + 0x100) = vecOut[2];
                                } else {
                                    fn_801420F8(rotMtx, lbl_8029CB7C * (fn_80141044() - lbl_8029CAE8));
                                    RotatePoint(obj + 0xf8, obj + 0xf8, rotMtx);
                                }
                            }

                            angle = fn_80141044();
                            marker = *(void **) (obj + 0x110);
                            *(f32 *) ((u8 *) marker + 0xc) = lbl_8029CB38;
                            *(f32 *) ((u8 *) marker + 0x0) = fn_80041A14(lbl_8029CAD0 + angle, lbl_8029CB38, *(f32 *) (obj + 0x18));
                            *(s32 *) ((u8 *) marker + 0x24) = *(s32 *) (obj + 0xf8);
                            *(s32 *) ((u8 *) marker + 0x28) = *(s32 *) (obj + 0xfc);
                            *(s32 *) ((u8 *) marker + 0x2c) = *(s32 *) (obj + 0x100);
                            *(s32 *) ((u8 *) marker + 0x18) = *(s32 *) &posX;
                            *(s32 *) ((u8 *) marker + 0x1c) = *(s32 *) &posY;
                            *(s32 *) ((u8 *) marker + 0x20) = posZ;
                            *(f32 *) ((u8 *) marker + 0x8c) = lbl_8029CAD4;

                            if (fn_80040FEC(marker, (u8 *) marker + 0x54, 0) != 0) {
                                fn_8003ED64(marker);
                                *(u16 *) ((u8 *) marker + 0x7e) = 0;

                                fn_800224DC((s32) arg0, 0xB);
                                if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                                    fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                                }
                                {
                                    u8 *slot = (u8 *) g_levelData + (*(u8 *) ((u8 *) g_levelData + 0xE) * 0xA0);
                                    s8 idx = *(s8 *) (slot + 0x91);
                                    if (idx >= 0) {
                                        InitRumbleChannelPattern(lbl_8029C068, idx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                                    }
                                }
                            }
                            return;
                        }
                    }
                }
            }

            /* not spawning this frame - nudge the blended Y toward a
             * 2nd band-boundary classification before committing it */
            if ((u32) *(u32 *) (obj + 0xB8) >= 0x31FU) {
                s32 band3 = fn_800AFFB4(st, *(s32 *) &posX);
                switch (band3) {
                case 1:
                    if ((posY - *(f32 *) (st + 0x24)) > lbl_8029CB08) {
                        posY += (*(f32 *) (st + 0x24) - posY) * lbl_8029CAF0;
                    }
                    break;
                case 2: {
                    f32 d = *(f32 *) (st + 0x1c) - posY;
                    if (d > lbl_8029CB08) {
                        posY += d * lbl_8029CAF0;
                    }
                    break;
                }
                case 3: {
                    f32 d = *(f32 *) (st + 0x1c) - posY;
                    if (d < lbl_8029CAF4) {
                        posY += d * lbl_8029CAF0;
                    } else {
                        posY += (*(f32 *) (st + 0x24) - posY) * lbl_8029CAF0;
                    }
                    break;
                }
                }
            }

            *(s32 *) (self + 0x38) = *(s32 *) &posX;
            posY += *(f32 *) (obj + 0x9c);
            *(s32 *) (self + 0x3c) = *(s32 *) &posY;
            *(s32 *) (self + 0x40) = posZ;

            {
                s32 noRotate = fn_8001C3B8(arg0, arg1, farg0, *(s32 *) &posY) == 0;
                f32 delta[3];
                f32 magSq;

                {
                    register void *a = self + 0x38;
                    register void *b = obj + 0xec;
                    register void *dst = delta;
                    ASM {
                        psq_l f3, 0x0(a), 1, 0
                        psq_l f1, 0x0(b), 1, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
                magSq = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + 1.0f;
                fn_80140E6C(delta);
                if (magSq > lbl_8029CB08) {
                    f32 dot = delta[0] * *(f32 *) (self + 0x5c) + delta[2] * *(f32 *) (self + 0x64);
                    if (dot < lbl_8029CAD4 && *(f32 *) (obj + 0xA4) < lbl_8029CAD4) {
                        *(f32 *) (obj + 0xF8) = -delta[0];
                        *(f32 *) (obj + 0xFC) = -delta[1];
                        *(f32 *) (obj + 0x100) = -delta[2];
                    } else {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                    }
                }

                if (*(u8 *) (obj + 0x47) != 0) {
                    u8 *p2;
                    f32 mid[3];
                    f32 bound2;
                    s32 band4;

                    *(u8 *) (obj + 0x47) -= 1;

                    p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);
                    {
                        register void *p = p2;
                        register void *out = mid;
                        register const f32 *pHalf = &kHalf;
                        ASM {
                            psq_l f4, 0x0(p), 0, 0
                            psq_l f2, 0x10(p), 0, 0
                            psq_l f3, 0x8(p), 1, 0
                            psq_l f1, 0x18(p), 1, 0
                            ps_add f4, f4, f2
                            lfs f2, 0(pHalf)
                            ps_add f3, f3, f1
                            ps_mul f4, f4, f2
                            ps_mul f3, f3, f2
                            psq_st f4, 0x0(out), 0, 0
                            psq_st f3, 0x8(out), 1, 0
                        }
                    }
                    mid[2] = (mid[2] + *(f32 *) (p2 + 0x18)) * kHalf;

                    {
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        TransformPoint(mid, mid, mtx);
                    }

                    band4 = fn_800AFFB4(st, *(s32 *) &mid[1]);
                    switch (band4) {
                    case 1:
                        bound2 = *(f32 *) (st + 0x24);
                        break;
                    case 2:
                        bound2 = *(f32 *) (st + 0x1c);
                        break;
                    case 3:
                        bound2 = *(f32 *) (st + 0x1c);
                        if (!((bound2 - mid[1]) < lbl_8029CAF4)) {
                            bound2 = *(f32 *) (st + 0x24);
                        }
                        break;
                    default:
                        bound2 = mid[1];
                        break;
                    }
                    mid[1] = bound2;
                    fn_80050470(mid);
                }

                if (noRotate) {
                    f32 rowDot = *(f32 *) (self + 0x54) * *(f32 *) (lbl_80166450 + 0x10) +
                                 *(f32 *) (self + 0x58) * *(f32 *) (lbl_80166450 + 0x14);
                    if (rowDot < lbl_8029CB18) {
                        f32 axis[3];

                        {
                            register void *pSelf = self + 0x50;
                            register void *pRow = lbl_80166450 + 0xc;
                            register void *dst = axis;
                            ASM {
                                psq_l f2, 0x0(pSelf), 0, 0
                                lfs f30, 0x8(pRow)
                                psq_l f3, 0x0(pRow), 0, 0
                                ps_merge10 f0, f2, f2
                                ps_mul f30, f2, f30
                                lfs f31, 0x8(pSelf)
                                ps_muls0 f1, f2, f3
                                ps_msub f30, f3, f31, f30
                                ps_msub f3, f3, f0, f1
                                ps_merge11 f1, f30, f30
                                ps_merge01 f3, f30, f3
                                psq_st f1, 0x0(dst), 1, 0
                                ps_neg f3, f3
                                psq_st f3, 0x4(dst), 0, 0
                            }
                        }
                        fn_80140E6C(axis);
                        if (axis[1] > lbl_8029CB08) {
                            Mtx44 rotMtx;
                            f32 angle = -GetReflectionAngle(rowDot) * lbl_8029CAF0;
                            AxisAngleToMtx44(rotMtx, axis, angle);
                            TransformAndNormalizeVectors(rotMtx, self + 0x44, self + 0x44, 3);
                        }
                    }
                }
            }

            if ((u32) *(u32 *) (obj + 0xB8) >= 0x3E7U) {
                if (*(s32 *) (obj + 0) & 0x1000) {
                    fn_800224DC((s32) arg0, 0x15);
                } else {
                    *(f32 *) (obj + 0xC4) = lbl_8029CAFC;
                }
            }

            if (!(*(s32 *) (obj + 0) & 0x2000)) {
                u8 *p2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

                *(s32 *) (obj + 0) |= 0x2000;

                {
                    register void *p = p2;
                    register void *out = obj + 0x104;
                    register const f32 *pHalf = &kHalf;
                    ASM {
                        psq_l f3, 0x0(p), 0, 0
                        psq_l f1, 0x10(p), 0, 0
                        psq_l f2, 0x8(p), 1, 0
                        ps_add f3, f3, f1
                        psq_l f0, 0x18(p), 1, 0
                        lfs f1, 0(pHalf)
                        ps_add f2, f2, f0
                        ps_mul f3, f3, f1
                        ps_mul f2, f2, f1
                        psq_st f3, 0x0(out), 0, 0
                        psq_st f2, 0x8(out), 1, 0
                    }
                }
                {
                    Mtx44 selfMtx;
                    BuildNodeLocalToWorldMtx(selfMtx, arg0);
                    RotatePoint(obj + 0x104, obj + 0x104, selfMtx);
                }
            }

            {
                u8 *hitNode = NULL;
                f32 vecB[3];

                {
                    register void *a = obj + 0x104;
                    register void *b = self + 0x38;
                    register void *dst = st + 0x10;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_add f3, f3, f1
                        ps_add f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
                {
                    register void *a = obj + 0xec;
                    register void *b = obj + 0x104;
                    register void *dst = st + 0x1c;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_add f3, f3, f1
                        ps_add f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
                vecB[0] = *(f32 *) (st + 0x1c);
                vecB[1] = *(f32 *) (st + 0x20);
                vecB[2] = *(f32 *) (st + 0x24);

                if (fn_800B7328(arg0, st + 0x8, st + 0x1c, st + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
                    u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(arg0, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = *(u8 **) (st + 0x8);
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(arg0, self + 0x38);
                        hitNode = *(u8 **) (st + 0x8);
                        break;
                    default:
                        hitNode = *(u8 **) (st + 0x8);
                        break;
                    }
                }

                if (hitNode != NULL) {
                    u8 state = *(u8 *) (obj + 0x7a);
                    s32 skip = (state == 8 || state == 7);

                    if (!skip && ((*(s32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                        *(void **) (obj + 4) = hitNode;

                        if (!(*(s32 *) (obj + 0) & 0x2000)) {
                            u8 *p2b = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

                            *(s32 *) (obj + 0) |= 0x2000;

                            {
                                register void *p = p2b;
                                register void *out = obj + 0x104;
                                register const f32 *pHalf = &kHalf;
                                ASM {
                                    psq_l f3, 0x0(p), 0, 0
                                    psq_l f1, 0x10(p), 0, 0
                                    psq_l f2, 0x8(p), 1, 0
                                    ps_add f3, f3, f1
                                    psq_l f0, 0x18(p), 1, 0
                                    lfs f1, 0(pHalf)
                                    ps_add f2, f2, f0
                                    ps_mul f3, f3, f1
                                    ps_mul f2, f2, f1
                                    psq_st f3, 0x0(out), 0, 0
                                    psq_st f2, 0x8(out), 1, 0
                                }
                            }
                            {
                                Mtx44 selfMtx2;
                                BuildNodeLocalToWorldMtx(selfMtx2, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, selfMtx2);
                            }
                        }

                        {
                            register void *a = obj + 0x104;
                            register void *b = self + 0x38;
                            register void *dst = st + 0x28;
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                psq_l f0, 0x8(b), 1, 0
                                ps_add f3, f3, f1
                                ps_add f2, f2, f0
                                psq_st f3, 0x0(dst), 0, 0
                                psq_st f2, 0x8(dst), 1, 0
                            }
                        }
                        {
                            f32 vecC[3];
                            register void *a = obj + 0xec;
                            register void *b = obj + 0x104;
                            register void *dst = &vecC[0];
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                psq_l f0, 0x8(b), 1, 0
                                ps_add f3, f3, f1
                                ps_add f2, f2, f0
                                psq_st f3, 0x0(dst), 0, 0
                                psq_st f2, 0x8(dst), 1, 0
                            }
                            fn_800B32D0(hitNode, arg0, vecC, st + 0x28, *(f32 *) (obj + 0x80), vecC[2], vecC[0]);
                        }

                        fn_800224DC((s32) arg0, 0x17);
                    }
                }
            }
        }
    }
}
