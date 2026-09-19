#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ActorManager.h"
#include "game/GroundProbeAsm.h"
#include "game/fn_80041A14.h"
#include "game/fn_80141044.h"
#include "game/RotatePoint.h"
#include "game/BuildRotationMatrices.h"
#include "game/fn_800224DC.h"
#include "game/fn_80040FEC.h"
#include "game/fn_8003ED64.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/fn_8004F6A4.h"
#include "game/fn_80006F3C.h"
#include "game/fn_80134D70.h"
#include "game/ResolvedCourseHandle.h"
#include "game/InitRumbleChannelPattern.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/fn_80018320.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_levelData;
extern s32 lbl_8029C068;
extern f32 lbl_8029CAD0;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CAF4;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB38;
extern f32 lbl_8029CB64;
extern f32 lbl_8029CB6C;
extern f32 lbl_8029CB78;
extern f32 lbl_8029CB7C;
extern f32 lbl_8029CB80;
extern u8 lbl_80166450[0x28]; /* shared row-table blob, see game/UpdateYWindowMovementState.c's own use */

/* game/Vec3NormalizeH.c's own real canonical body - normalizes a 3-float
 * vector in place (no-op if magnitude < kNormalizeEpsilon). Several
 * already-landed callers (game/MaybeUpdateCourseSelectIdle.c/
 * game/OpSpawnActorFromDirectionVector.c/game/ResolveSweepVsCapsuleNode.c)
 * confirm the real return type is f32, not void - the pre-normalize
 * magnitude survives in f1 as a genuine leftover the caller may read.
 * This file's own call sites use exactly that leftover to branch. */
extern f32 fn_80140E6C(void *dir);

/* fn_800AFFB4's own real body (0x800AFFB4-0x800B0380, still
 * undecompiled, out of this pass's scope) immediately overwrites its
 * incoming r4 with g_actorManager without ever reading it - confirmed
 * via this project's own ground-truth disasm of fn_800AFFB4 itself,
 * not just inferred from a call site. The 2nd parameter is therefore a
 * real but functionally-unused formal parameter whose exact value
 * still has to match retail's own register content at each individual
 * call site (same class as game/UpdateYWindowMovementState.c's own
 * `fn_800AFFB4(st, *(s32 *) (self + 0x38))`) - this file's 2 call
 * sites pass genuinely different real expressions (`obj` itself at the
 * first, `self->0x38`'s raw bits at the second, matching
 * UpdateYWindowMovementState.c's own identical shape). Kept `s32` to
 * match that established sibling convention; the pointer argument at
 * the first call site is passed via a same-width cast. */
extern s32 fn_800AFFB4(void *out, s32 x);

/**
 * @note Address: 0x80018320
 * @note Size: 0x52C
 * @note Match: 84.42% (fuzzy)
 *
 * Swing-corridor cluster's shared "commit a hit reaction, maybe spawn a
 * swing-trail marker or hand off to UpdateSwingRotationMovementState"
 * helper (game/UpdateGroundLedgeProbeMovementState.c/
 * game/UpdateHoleCompletionMovementState.c/
 * game/UpdateSwingCorridorMovementState.c's own real caller). Runs
 * fn_800AFFB4 (out of scope, still undecompiled) against `self`'s own
 * position to classify it against the level's lean-node graph; if bit
 * 0x2 isn't set in the result, does nothing further and returns 0.
 *
 * Otherwise re-derives `self`'s own cached tangent vector
 * (`self->0x5c/0x60/0x64`) via the shared GROUND_PROBE_TANGENT_ROTATE
 * idiom (game/GroundProbeAsm.h). If the self-to-obj heading's own
 * normalized magnitude (fn_80140E6C's leftover return) is large
 * enough, rebuilds the tangent fresh from a fixed `lbl_80166450` row;
 * otherwise reuses (optionally negated, when `obj->0x7a==0x17` and
 * `obj->0` bit 0x10 are both set) `self`'s OWN pre-existing tangent
 * through 2 more chained rotate steps against that same fixed row.
 *
 * Then, if the hit node fn_800AFFB4 found has its own 0x1000 flag set
 * and the companion object's own linked node (`obj->0x118`) doesn't
 * already have flag 0x2 set (and the level isn't in the final-hole
 * "sunk" dispatch state), either bumps the "no-progress" shot counter
 * (`obj->0x7e`) toward a give-up bailout (event 0xe, once it exceeds
 * 4) or fires 2 hazard marker callbacks plus a fade-out trail-marker
 * re-aim (`fn_8004F6A4`/`fn_80006F3C`, falling back to a fixed-angle
 * `fn_801420F8`/`RotatePoint` re-aim when that fails) before
 * re-deriving a swing-duration bound (fn_800AFFB4's 2nd, differently-
 * shaped call, same case-1/2/3/default bound select as
 * game/UpdateYWindowMovementState.c's own sibling block) and spawning
 * a splash/impact hit-reaction node into `obj->0x110` (fn_80041A14
 * duration, fn_80040FEC probe, fn_8003ED64 spawn, fn_800224DC event
 * 0xB, InitRumbleChannelPattern) - same shared shape as
 * game/UpdateGroundProbeMovementState.c's own sibling block. Returns 2.
 *
 * If that whole condition is false, instead fires event 0x13 and hands
 * off entirely to UpdateSwingRotationMovementState, returning 1.
 *
 * NonMatching first pass: control flow/field offsets/call arguments
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_80018320_text.s). All Gekko paired-single
 * math hand-transcribed as inline asm (m2c cannot decode ps_* math) -
 * every GROUND_PROBE_TANGENT_ROTATE call site's own math instructions
 * verified byte-identical against retail. Remaining gap (84.42% fuzzy)
 * is register-allocation/instruction-scheduling noise around the 2
 * local `hp`-shaped out-buffers passed to fn_800AFFB4 and the
 * tangent-rebuild preambles - a genetic-mode permuter run (~350
 * candidates, best isolated score 5030) found one candidate that
 * improved the permuter's OWN isolated scorer but did NOT reduce the
 * real in-project instruction-mismatch count when reapplied and
 * rebuilt (kero-permuter-workflow's documented isolated-vs-real-build
 * divergence) - not chased further this pass. The 3 real
 * MaybeInvokeMarkerCallbackB call sites in this function each pass a
 * genuine 3rd float argument (100.0f, confirmed via ground-truth
 * disasm at each site - all load the same literal sda2 constant).
 */
s32 fn_80018320(void *actor, void *obj, f32 farg0) {
    u8 *companion = (u8 *) obj;
    u8 *self = (u8 *) actor;
    s32 flags;
    u8 hp[0x44];

    *(s32 *) (hp + 4) = *(s32 *) (self + 0x38);
    *(s32 *) (hp + 8) = *(s32 *) (self + 0x3c);
    *(s32 *) (hp + 0xc) = *(s32 *) (self + 0x40);
    flags = fn_800AFFB4(hp, (s32) companion);

    if (!(flags & 2)) {
        return 0;
    }

    {
        f32 delta[3];
        register void *a = self + 0x38;
        register void *b = companion + 0xec;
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

        if (fn_80140E6C(delta) >= lbl_8029CB08) {
            *(s32 *) (self + 0x5c) = *(s32 *) (delta + 0);
            *(s32 *) (self + 0x60) = *(s32 *) (delta + 1);
            *(s32 *) (self + 0x64) = *(s32 *) (delta + 2);
            *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xc);
            *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
            *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
            {
                register void *pSelf = self + 0x5c;
                register void *pRow = self + 0x50;
                register void *dst2 = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst2, f30, f29)
                }
            }
            fn_80140E6C(self + 0x44);
        } else {
            if ((*(u8 *) (companion + 0x7a) == 0x17) && (*(s32 *) (companion + 0) & 0x10)) {
                *(f32 *) (self + 0x5c) = -*(f32 *) (self + 0x5c);
                *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x64);
            }
            {
                register void *pSelf = self + 0x5c;
                register void *pRow = lbl_80166450 + 0xc;
                register void *dst2 = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst2, f29, f30)
                }
            }
            fn_80140E6C(self + 0x44);

            *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xc);
            *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
            *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
            {
                register void *pSelf = lbl_80166450 + 0xc;
                register void *pRow = self + 0x44;
                register void *dst2 = self + 0x5c;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst2, f28, f27)
                }
            }
            fn_80140E6C(self + 0x5c);
        }
    }

    if ((*(u32 *) (*(u8 **) (hp + 0x30) + 0x10) & 0x1000) && !(*(u8 *) (*(u8 **) (companion + 0x118) + 0x26) & 2)) {
        s32 dispatch;

        if (*(u32 *) ((u8 *) g_levelData + 4) & 0x08000000) {
            dispatch = -1;
        } else {
            dispatch = *(s32 *) ((u8 *) g_levelData + 0x29c);
        }

        if (dispatch != 0xa) {
            u8 shotCount = *(u8 *) (companion + 0x7e) + 1;
            *(u8 *) (companion + 0x7e) = shotCount;

            if (shotCount > 4) {
                *(u32 *) ((u8 *) g_levelData + 4) &= ~0x04000000;
                *(u32 *) ((u8 *) g_levelData + 4) |= 0x20;
                MaybeInvokeMarkerCallbackB(0x118, self + 0x38, 100.0f);
                fn_800224DC((Actor *) self, 0xe);
            } else {
                s32 band;
                f32 bound;
                u8 *marker;
                f32 dur;

                MaybeInvokeMarkerCallbackB(0x14d, self + 0x38, 100.0f);
                MaybeInvokeMarkerCallbackB(0xf4, self + 0x38, 100.0f);
                *(u32 *) ((u8 *) g_levelData + 4) |= 0x04000000;
                fn_8004F6A4(self + 0x38, self, g_levelData, lbl_8029CB78);

                {
                    s32 aim[3];
                    if (fn_80006F3C(aim) != 0) {
                        *(s32 *) (companion + 0xf8) = aim[0];
                        *(s32 *) (companion + 0xfc) = aim[1];
                        *(s32 *) (companion + 0x100) = aim[2];
                    } else {
                        Mtx44 mtx;
                        fn_801420F8(mtx, lbl_8029CB7C * (fn_80141044() - lbl_8029CAE8));
                        RotatePoint(companion + 0xf8, companion + 0xf8, mtx);
                    }
                }

                {
                    u8 hp2[0x44];
                    *(s32 *) (hp2 + 4) = *(s32 *) (self + 0x38);
                    *(s32 *) (hp2 + 8) = *(s32 *) (self + 0x3c);
                    *(s32 *) (hp2 + 0xc) = *(s32 *) (self + 0x40);
                    band = fn_800AFFB4(hp2, *(s32 *) (self + 0x38));

                    switch (band) {
                    case 1:
                        bound = *(f32 *) (hp2 + 0x24);
                        break;
                    case 2:
                        bound = *(f32 *) (hp2 + 0x1c);
                        break;
                    case 3:
                        bound = *(f32 *) (hp2 + 0x1c);
                        if (!((bound - *(f32 *) (self + 0x3c)) < lbl_8029CAF4)) {
                            bound = *(f32 *) (hp2 + 0x24);
                        }
                        break;
                    default:
                        bound = *(f32 *) (self + 0x3c);
                        break;
                    }
                }

                if (*(f32 *) (self + 0x3c) < bound) {
                    *(f32 *) (self + 0x3c) = bound;
                }

                dur = fn_80041A14(lbl_8029CAD0 + fn_80141044(), lbl_8029CB38, *(f32 *) (companion + 0x18));
                marker = *(u8 **) (companion + 0x110);
                *(f32 *) (marker + 0xc) = lbl_8029CB38;
                *(f32 *) (marker + 0) = dur;
                *(s32 *) (marker + 0x24) = *(s32 *) (companion + 0xf8);
                *(s32 *) (marker + 0x28) = *(s32 *) (companion + 0xfc);
                *(s32 *) (marker + 0x2c) = *(s32 *) (companion + 0x100);
                *(s32 *) (marker + 0x18) = *(s32 *) (self + 0x38);
                *(s32 *) (marker + 0x1c) = *(s32 *) (self + 0x3c);
                *(s32 *) (marker + 0x20) = *(s32 *) (self + 0x40);
                *(f32 *) (marker + 0x8c) = lbl_8029CAD4;

                if (fn_80040FEC(marker, marker + 0x54, 0) != 0) {
                    fn_8003ED64(marker);
                    *(u16 *) (marker + 0x7e) = 0;

                    fn_800224DC((Actor *) self, 0xb);
                    if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                        fn_80134D70((s32) g_actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, (void *) 8, 0);
                    }
                    {
                        u8 *slot = (u8 *) g_levelData + *(u8 *) ((u8 *) g_levelData + 0xe) * 0xa0;
                        s8 rumbleIdx = *(s8 *) (slot + 0x91);
                        if (rumbleIdx >= 0) {
                            InitRumbleChannelPattern((void *) lbl_8029C068, rumbleIdx, lbl_8029CB64, lbl_8029CB80, lbl_8029CB6C, lbl_8029CAD4);
                        }
                    }
                }
            }

            return 2;
        }
    }

    fn_800224DC((Actor *) self, 0x13);
    UpdateSwingRotationMovementState(self, companion, farg0);
    return 1;
}
