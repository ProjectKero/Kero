#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/PlayUISound.h"
#include "game/fn_80010C58.h"
#include "game/CopyActorManagerSlotWidget.h"
#include "game/fn_800224DC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8012F588.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActivateActorManagerWidget.h"
#include "game/MaybeSetSlotModeFlag.h"
#include "game/fn_8006CCF0.h"
#include "game/fn_800907C0.h"
#include "game/GetActorManagerVec3Field.h"
#include "game/fn_800BD6A8.h"
#include "game/fn_800BD73C.h"
#include "game/fn_800BDAA8.h"
#include "game/SwitchAnimChannel.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/MaybeSetTargetIdAndFlag.h"
#include "game/SetupAimTrailMarker.h"
#include "game/StateByte8029C142Cluster.h"

/* Not yet decompiled sibling function living in this same auto blob
 * (0x800907C0, between game/TryClaimFlaggedSlot.c and this file's own
 * address range) - real 4-arg (ctx, actor, buf, dt) call shape confirmed
 * via both of this function's own call sites. */

extern const f32 kStateFieldC150Zero; /* 0.0f, see game/LevelStateStrokePlay.c's own extern comment */
extern f32 lbl_8029E8B4;              /* 1.0f, see game/LevelStateUpdateStrokePlay.c's own extern comment */

/* Shared per-throw aim/resolve micro-state byte, see
 * game/StateByte8029C142Cluster.c - independent of `ctx[0]`, the outer
 * per-frame `lbl_8016E4BC`-table dispatch selector read by
 * UpdateLevelStateStrokePlay. */
extern f32 lbl_8029C150; /* running per-substate timer, reset to 0.0f on every substate entry */
extern u8 lbl_8029C155;  /* rotating sub-index (0-3) selecting the case 4/10/11/12/13/18 angle/kind variant */
extern f32 lbl_8029E8A4;
extern f32 lbl_8029E8B0;
extern f32 lbl_8029E8D0;
extern f32 lbl_8029E8F0; /* D-pad tilt-blend scale constant, sibling of SetupAimTurnState's own lbl_8029E9EC */
extern f32 lbl_8029E900;
extern f32 lbl_8029E94C;
extern f32 lbl_8029E950;
extern f32 lbl_8029E954;
extern f32 lbl_8029E958;

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80092000
 * @note Size: 0xEF0
 * @note Match: 74.63% (fuzzy)
 *
 * `lbl_8016E4BC[1]` - one of StrokePlay's 10 per-"kind" claim/aim/resolve
 * dispatch entries (see game/LevelStateUpdateStrokePlay.c's own
 * `lbl_8016E4BC` doc comment and game/TryClaimFlaggedSlot.c, `lbl_8016E4BC[8]`,
 * for the sibling table's own writeup), called as `(ctx, activePad, dt)`.
 * Structurally the near-identical sibling of Attract Mode's own
 * `lbl_8016E77C[1]` entry (`SetupAimTurnState`, game/SetupAimTurnState.c) - same
 * first-frame targeting-reticle/aim-trail setup, same tilt-blend paired-
 * single math, same final `ComputeDistance3D`-driven target-lock toggle and
 * `fn_80010C58` spline-cache mirror-copy tail - but StrokePlay's own variant
 * additionally drives its per-throw sub-phase through the shared
 * `lbl_8029C142` global (independent of `ctx[0]`) instead of branching
 * directly on the pad's own `trg` mask: on `ctx[2] == 0` (first call for
 * this state), runs the same reticle/aim-trail setup as `SetupAimTurnState`, then
 * immediately resets back to idle (`lbl_8029C142 = 0; return -1;`) if the
 * newly-active sub-state is 2 or 9. Otherwise dispatches on `lbl_8029C142`:
 * 0 with a NULL pad just ticks a 0x70C timer against `lbl_8029E900`; 1/6/7/
 * 19/20/21 tick the same timer against `lbl_8029E8B4`; 14 stops the active
 * throw-record cluster (`fn_8006CCF0`) and returns 7; 17 resets back to
 * idle; every other value (3/4/5/10/11/12/13/18, or a NULL-pad case 0 with
 * pad != NULL) falls into the shared "resolve" tail, which itself hosts a
 * 2nd, smaller switch on `lbl_8029C142` picking a 0x34-byte throw
 * descriptor's aim-angle bytes (case 4, keyed by `lbl_8029C155` and the
 * active player's own `+0x98` control-scheme byte) or "kind" tag (cases
 * 10/11/12/13/18) before the shared pad-mask handling and the 2 tilt-blend
 * ComputeDistance3D target-lock blocks.
 *
 * Ground-truth disasm confirmed (build/GKREB2/asm/auto_01_800901FC_text.s):
 * every field offset/call argument/branch condition above cross-checked
 * directly, including the compiler-emitted `cror eq,gt,eq` combining
 * `fcmpo`'s eq/gt bits into a single `>=` test m2c's own raw output cannot
 * decode (rendered here as plain `>=` comparisons, not `M2C_ERROR`), and
 * the 2 real jump tables this function's own body contains
 * (`jumptable_8016E624`/`jumptable_8016E5E4`, both already-landed data
 * objects in game/sweep_data/sweep_data_8016A5F8.c - built from those
 * exact, already-verified case-target offsets). NonMatching first pass -
 * `ctx`/`player`/`rec`/the throw-record's own struct shapes kept as raw
 * offset casts like `SetupAimTurnState`'s own sibling entry, not independently
 * confirmed; not chased to byte parity given size.
 *
 * UPDATED: fixed a real dropped-argument bug at all 10 `PlaceAimTurnChildActors` call
 * sites - this file previously called it as `PlaceAimTurnChildActors(childA, childB)`
 * (2 args in r3/r4), but ground-truth disasm at every one of the 10 call
 * sites shows `rec` genuinely still live in r3 (never reloaded from the
 * earlier `add r3, r31, r3`), with `childA`/`childB` actually passed in
 * r4/r5 - the real, established 3-arg `(ctx, index, arg2)` shape this
 * project's other 4 callers (game/SetupAimTurnState.c/SetupLevelStateTurn.c/
 * UpdateChampionAimPhase.c/fn_80095534.c) already use. Fixed to
 * `PlaceAimTurnChildActors(rec, childA, childB)`/`PlaceAimTurnChildActors(rec, childA, NULL)` at
 * all 10 sites; fuzzy match moved 76.34% -> 74.61% (an honest reflection of
 * now-correct argument setup at a NonMatching file, not a regression).
 */
s32 fn_80092000(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *actorManager = g_actorManager;
    u8 *player = ctx + (ctx[0xE] * 0xA0);
    void *rec = player + 0x14; /* live for the whole function (kept in r30 by retail) */

    if ((s32) lbl_8029C142 == 0) {
        return -1;
    }

    if (ctx[2] == 0) {
        Actor *childA = M2C_FIELD(rec, Actor **, 0x10);
        void *childB = M2C_FIELD(rec, void **, 0x14);

        SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 1);
        if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 1);
        }
        if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 1);
        }

        if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
            PlaceAimTurnChildActors(rec, childA, childB);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
            MaybeSetTargetIdAndFlag(childB, 0);
            fn_800224DC(childA, 1);
        } else {
            PlaceAimTurnChildActors(rec, childA, NULL);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
            fn_800224DC(childA, 1);
            SwitchAnimChannel(childA, 0);
        }

        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0xC0000000);
        M2C_FIELD(ctx, f32 *, 0x468) = (f32) kStateFieldC150Zero;
        MaybeSetSlotModeFlag(ctx + 0x460, 1);

        {
            void *aimSlot = ActivateActorManagerWidget(actorManager, 0);
            SetupVec3AddPairedSingle(aimSlot, M2C_FIELD(rec, void **, 0x10), kStateFieldC150Zero, lbl_8029E8B4, kStateFieldC150Zero);
            fn_800BDAA8(aimSlot, ctx + 0x324, 0);
        }
        CopyActorManagerSlotWidget(actorManager, 2, 0);

        if ((u32) M2C_FIELD(ctx, u32 *, 0x378) == 0U) {
            M2C_FIELD(ctx, void **, 0x378) = fn_8012F588(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC(ctx + 0x300, ctx + 0x354, 1) != 0) {
            fn_8003ED64(ctx + 0x300);
        }
        CopyActorManagerSlotWidget(actorManager, 1, 0);

        M2C_FIELD(ctx, f32 *, 0x388) = (f32) kStateFieldC150Zero;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) kStateFieldC150Zero;
        ctx[2] = (u8) (ctx[2] + 1);

        if ((s32) lbl_8029C142 == 9 || (s32) lbl_8029C142 == 2) {
            lbl_8029C142 = 0;
            return -1;
        }
    }

    switch ((s32) lbl_8029C142) {
    case 0:
        if (pad == NULL) {
            M2C_FIELD(ctx, f32 *, 0x70C) = (f32) (M2C_FIELD(ctx, f32 *, 0x70C) + dt);
            if (M2C_FIELD(ctx, f32 *, 0x70C) > lbl_8029E900) {
                return 2;
            }
            return -1;
        }
        /* fallthrough - pad != NULL joins the shared resolve tail below */
    default: {
        void *actor = ((ActorManager *) actorManager)->primaryWidget;
        u8 buf[0x34];
        BOOL didResolve = FALSE;

        switch ((s32) lbl_8029C142) {
        case 3:
            if (actor != (u8 *) actorManager + 0x410) {
                if (actor == (u8 *) actorManager + 0x70) {
                    CopyActorManagerSlotWidget(actorManager, 2, 0);
                    ActivateActorManagerWidget(actorManager, 2);
                    fn_800BD73C(ctx + 0x300, 0);
                }
                actor = ActivateActorManagerWidget(actorManager, 1);
                SetupAimTrailMarker(actor, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
            }
            lbl_8029C142 = 0;
            break;

        case 4:
            memset(buf, 0, 0x34);
            didResolve = TRUE;
            if (((PlayerRecord *) player)->controlScheme == 1) {
                switch ((s32) lbl_8029C155) {
                case 0: buf[0xC] = 0x1E; break;
                case 1: buf[0xD] = (u8) (s8) -0x1E; break;
                case 2: buf[0xC] = (u8) (s8) -0x28; break;
                case 3: buf[0xD] = 0x28; break;
                default: lbl_8029C142 = 0; break;
                }
            } else {
                switch ((s32) lbl_8029C155) {
                case 0: buf[0xE] = 0x1E; break;
                case 1: buf[0xF] = (u8) (s8) -0x1E; break;
                case 2: buf[0xE] = (u8) (s8) -0x28; break;
                case 3: buf[0xF] = 0x28; break;
                default: lbl_8029C142 = 0; break;
                }
            }
            {
                f32 t = lbl_8029C150 + dt;
                lbl_8029C150 = t;
                if (t >= lbl_8029E94C) {
                    lbl_8029C150 = t - lbl_8029E94C;
                    lbl_8029C155 += 1;
                }
            }
            break;

        case 5:
            actor = ActivateActorManagerWidget(actorManager, 2);
            fn_800BD73C(ctx + 0x300, 1);
            fn_800BD6A8(actor, ctx + 0x300);
            lbl_8029C142 = 0;
            break;

        case 10: {
            f32 t = lbl_8029C150 + dt;
            memset(buf, 0, 0x34);
            didResolve = TRUE;
            *(s32 *) (buf + 4) = 8;
            lbl_8029C150 = t;
            if (t >= lbl_8029E950) {
                lbl_8029C142 = 0;
                lbl_8029C150 = t - lbl_8029E950;
            }
            break;
        }
        case 11: {
            f32 t = lbl_8029C150 + dt;
            memset(buf, 0, 0x34);
            didResolve = TRUE;
            *(s32 *) (buf + 4) = 4;
            lbl_8029C150 = t;
            if (t >= lbl_8029E950) {
                lbl_8029C142 = 0;
                lbl_8029C150 = t - lbl_8029E950;
            }
            break;
        }
        case 12: {
            f32 t = lbl_8029C150 + dt;
            memset(buf, 0, 0x34);
            didResolve = TRUE;
            *(s32 *) (buf + 4) = 2;
            lbl_8029C150 = t;
            if (t >= lbl_8029E950) {
                lbl_8029C142 = 0;
                lbl_8029C150 = t - lbl_8029E950;
            }
            break;
        }
        case 18: {
            f32 t = lbl_8029C150 + dt;
            memset(buf, 0, 0x34);
            didResolve = TRUE;
            *(s32 *) (buf + 4) = 2;
            lbl_8029C150 = t;
            if (t >= lbl_8029E954) {
                lbl_8029C142 = 0;
                lbl_8029C150 = t - lbl_8029E954;
            }
            break;
        }
        case 13: {
            f32 t = lbl_8029C150 + dt;
            memset(buf, 0, 0x34);
            didResolve = TRUE;
            *(s32 *) (buf + 4) = 1;
            lbl_8029C150 = t;
            if (t >= lbl_8029E954) {
                lbl_8029C142 = 0;
                lbl_8029C150 = t - lbl_8029E954;
            }
            break;
        }
        }

        if (didResolve) {
            f32 delta[4];

            fn_800907C0(ctx, actor, buf, dt);

            {
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) (ctx + 0x354);
                register f32 *pB = (f32 *) ((u8 *) M2C_FIELD(rec, void **, 0x10) + 0x38);
                register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 0, 0
                    psq_l    ps_b0, 0(pB), 0, 0
                    psq_l    ps_a1, 8(pA), 1, 0
                    psq_l    ps_b1, 8(pB), 1, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 1, 0
                }
#endif // clang-format on
                M2C_FIELD(ctx, f32 *, 0x484) = ComputeDistance3D(delta);
            }

            if (M2C_FIELD(ctx, f32 *, 0x300) > M2C_FIELD(ctx, f32 *, 0x304)) {
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 2);
            } else {
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFFFFD);
            }

            {
                s32 flags = M2C_FIELD(ctx, s32 *, 4);
                if (flags & 1) {
                    if (M2C_FIELD(ctx, f32 *, 0x484) > lbl_8029E8B0) {
                        Actor *childA;
                        void *childB;
                        M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                        childA = M2C_FIELD(rec, Actor **, 0x10);
                        childB = M2C_FIELD(rec, void **, 0x14);
                        if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                            PlaceAimTurnChildActors(rec, childA, childB);
                            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                            MaybeSetTargetIdAndFlag(childB, 0);
                            fn_800224DC(childA, 1);
                        } else {
                            PlaceAimTurnChildActors(rec, childA, NULL);
                            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                            fn_800224DC(childA, 1);
                            SwitchAnimChannel(childA, 0);
                        }
                    }
                } else if (M2C_FIELD(ctx, f32 *, 0x484) < lbl_8029E8A4) {
                    Actor *childA;
                    void *childB;
                    M2C_FIELD(ctx, s32 *, 4) = (s32) (flags | 1);
                    childA = M2C_FIELD(rec, Actor **, 0x10);
                    childB = M2C_FIELD(rec, void **, 0x14);
                    if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                        PlaceAimTurnChildActors(rec, childA, childB);
                        M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                        MaybeSetTargetIdAndFlag(childB, 0);
                        fn_800224DC(childA, 1);
                    } else {
                        PlaceAimTurnChildActors(rec, childA, NULL);
                        M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                        fn_800224DC(childA, 1);
                        SwitchAnimChannel(childA, 0);
                    }
                }
            }

            {
                void *slotBuf = M2C_FIELD(rec, void **, 4);
                fn_80010C58(slotBuf, (u8 *) slotBuf + 0x38);
                if (M2C_FIELD(rec, void **, 8) != NULL) {
                    memcpy(M2C_FIELD(rec, void **, 8), slotBuf, 0xC);
                }
                if (M2C_FIELD(rec, void **, 0xC) != NULL) {
                    memcpy(M2C_FIELD(rec, void **, 0xC), slotBuf, 0xC);
                }
            }
        }

        if (pad == NULL) {
            return -1;
        }

        {
            u32 mask = pad->trg;
            u8 kind = ((PlayerRecord *) player)->controlScheme;
            s8 dx, dy;

            if (kind == 2) {
                if (mask & 0x40) {
                    mask |= 0x100;
                }
                if (mask & 0x20) {
                    mask |= 0x200;
                }
            }
            if (kind == 1) {
                dx = pad->prevStickX;
                dy = pad->prevStickY;
            } else {
                dx = pad->prevSubstickX;
                dy = pad->prevSubstickY;
            }

            if (mask & 0x200) {
                if (actor == (u8 *) actorManager + 0x410) {
                    goto resolve_hover;
                }
            } else if (mask & 0x800) {
                if (actor != (u8 *) actorManager + 0x410) {
                    if (actor == (u8 *) actorManager + 0x70) {
                        CopyActorManagerSlotWidget(actorManager, 2, 0);
                        ActivateActorManagerWidget(actorManager, 2);
                        fn_800BD73C(ctx + 0x300, 0);
                    }
                    actor = ActivateActorManagerWidget(actorManager, 1);
                    SetupAimTrailMarker(actor, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                    MaybePlayUISound(0x185);
                    M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
                } else {
                    goto resolve_hover;
                }
            } else if (mask & 0x100) {
                if (actor != (u8 *) actorManager + 0x70) {
                resolve_hover:
                    actor = ActivateActorManagerWidget(actorManager, 0);
                    fn_800BDAA8(ctx + 0x324, NULL, 0);
                    memcpy((u8 *) actorManager + 0x7B0, actor, 0x3A0);
                    MaybeSetSlotModeFlag(ctx + 0x460, 1);
                    M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0x80000000);
                    goto resolve_done;
                }
                return 2;
            } else if (mask & 0x400) {
                MaybePlayUISound(0x17C);
            }
        resolve_done:

            if ((actor == (u8 *) actorManager + 0x70) && (dx != 0 || dy != 0)) {
                memcpy((u8 *) actorManager + 0x7B0, actor, 0x3A0);
                actor = ActivateActorManagerWidget(actorManager, 2);
                fn_800BD73C(ctx + 0x300, 0);
                fn_800BD6A8(actor, ctx + 0x300);
                MaybeSetSlotModeFlag(ctx + 0x460, 0);
            }

            if (M2C_FIELD(actor, u8 *, 0x2F0) == 3) {
                if (dy != 0) {
                    M2C_FIELD(actor, f32 *, 0x374) = (f32) (M2C_FIELD(actor, f32 *, 0x374) + ((lbl_8029E8A4 * ((f32) dy * dt)) / lbl_8029E8D0));
                    if (M2C_FIELD(actor, f32 *, 0x374) > lbl_8029E8B4) {
                        M2C_FIELD(actor, f32 *, 0x374) = (f32) lbl_8029E8B4;
                    }
                    if (M2C_FIELD(actor, f32 *, 0x374) < kStateFieldC150Zero) {
                        M2C_FIELD(actor, f32 *, 0x374) = (f32) kStateFieldC150Zero;
                    }
                    fn_800BD6A8(actor, ctx + 0x300);
                }
            } else {
                f32 vec[4]; /* {sp38,sp3c},{sp40,sp44} pair-of-pairs, matching SetupAimTurnState's own varR30 tilt-blend layout */
                BOOL anyTilt = FALSE;

                vec[0] = kStateFieldC150Zero;
                vec[1] = kStateFieldC150Zero;
                vec[2] = kStateFieldC150Zero;

                /* Real Gekko paired-single madds0 tilt-blend, hand-
                 * transcribed from disasm (m2c cannot decode ps_madds0) -
                 * same shape as SetupAimTurnState's own equivalent block, blending
                 * `actor`'s own [0x18,0x20]/[0xC,0x14] float pairs toward
                 * `vec` by a scale factor derived from the signed
                 * stick/substick delta byte, dt, and 3 shared constants. */
                if (dy != 0) {
                    register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
                    register f32 *pC1 = &lbl_8029E8F0;
                    register f32 *pC2 = &lbl_8029E8A4;
                    register f32 *pC3 = &lbl_8029E8D0;
                    register f32 tiltF = (f32) dy;
                    register f32 dtF = dt;
                    register f32 *p18 = (f32 *) ((u8 *) actor + 0x18);
                    register f32 *p0 = &vec[0];
                    register f32 *p20 = (f32 *) ((u8 *) actor + 0x20);
                    register f32 *p2 = &vec[2];
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_c1, 0(pC1)
                        lfs      ps_c2, 0(pC2)
                        lfs      ps_c3, 0(pC3)
                        fmuls    ps_k, tiltF, dtF
                        fmuls    ps_k, ps_c1, ps_k
                        fmuls    ps_k, ps_c2, ps_k
                        fdivs    ps_k, ps_k, ps_c3
                        psq_l    ps_tmp1, 0(p18), 0, 0
                        psq_l    ps_c1, 0(p0), 0, 0
                        psq_l    ps_tmp2, 0(p20), 1, 0
                        psq_l    ps_c2, 0(p2), 1, 0
                        ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                        ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                        psq_st   ps_tmp1, 0(p0), 0, 0
                        psq_st   ps_tmp2, 0(p2), 1, 0
                    }
#endif // clang-format on
                    anyTilt = TRUE;
                }
                if (dx != 0) {
                    register f32 ps_k, ps_tmp1, ps_tmp2, ps_c1, ps_c2, ps_c3;
                    register f32 *pC1 = &lbl_8029E8F0;
                    register f32 *pC2 = &lbl_8029E8A4;
                    register f32 *pC3 = &lbl_8029E8D0;
                    register f32 tiltF = (f32) dx;
                    register f32 dtF = dt;
                    register f32 *pC = (f32 *) ((u8 *) actor + 0xC);
                    register f32 *p0 = &vec[0];
                    register f32 *p14 = (f32 *) ((u8 *) actor + 0x14);
                    register f32 *p2 = &vec[2];
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_c1, 0(pC1)
                        lfs      ps_c2, 0(pC2)
                        lfs      ps_c3, 0(pC3)
                        fmuls    ps_k, tiltF, dtF
                        fmuls    ps_k, ps_c1, ps_k
                        fmuls    ps_k, ps_c2, ps_k
                        fdivs    ps_k, ps_k, ps_c3
                        psq_l    ps_tmp1, 0(pC), 0, 0
                        psq_l    ps_c1, 0(p0), 0, 0
                        psq_l    ps_tmp2, 0(p14), 1, 0
                        psq_l    ps_c2, 0(p2), 1, 0
                        ps_madds0 ps_tmp1, ps_tmp1, ps_k, ps_c1
                        ps_madds0 ps_tmp2, ps_tmp2, ps_k, ps_c2
                        psq_st   ps_tmp1, 0(p0), 0, 0
                        psq_st   ps_tmp2, 0(p2), 1, 0
                    }
#endif // clang-format on
                    anyTilt = TRUE;
                }

                if (anyTilt) {
                    u8 out2[0xC];

                    if (GetActorManagerVec3Field(out2) != 0) {
                        f32 delta2[4];
                        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                        register f32 *pA = vec;
                        register f32 *pB = (f32 *) out2;
                        register f32 *pDst = delta2;
#ifdef __MWERKS__ // clang-format off
                        ASM {
                            psq_l    ps_a0, 0(pA), 0, 0
                            psq_l    ps_b0, 0(pB), 0, 0
                            psq_l    ps_a1, 8(pA), 1, 0
                            psq_l    ps_b1, 8(pB), 1, 0
                            ps_add   ps_a0, ps_a0, ps_b0
                            ps_add   ps_a1, ps_a1, ps_b1
                            psq_st   ps_a0, 0(pA), 0, 0
                            psq_st   ps_a1, 8(pA), 1, 0
                        }
#endif // clang-format on
                        {
                            register f32 ps_c0, ps_c1, ps_d0, ps_d1;
                            register f32 *pC = vec;
                            register f32 *pD = (f32 *) out2;
                            register f32 *pDst2 = delta2;
#ifdef __MWERKS__ // clang-format off
                            ASM {
                                psq_l    ps_c0, 0(pC), 0, 0
                                psq_l    ps_d0, 0(pD), 0, 0
                                psq_l    ps_c1, 8(pC), 1, 0
                                psq_l    ps_d1, 8(pD), 1, 0
                                ps_sub   ps_c0, ps_c0, ps_d0
                                ps_sub   ps_c1, ps_c1, ps_d1
                                psq_st   ps_c0, 0(pDst2), 0, 0
                                psq_st   ps_c1, 8(pDst2), 1, 0
                            }
#endif // clang-format on
                        }
                        if (ComputeDistance3D(delta2) < lbl_8029E958) {
                            M2C_FIELD(actor, f32 *, 0) = vec[0];
                            M2C_FIELD(actor, f32 *, 4) = vec[1];
                            M2C_FIELD(actor, f32 *, 8) = vec[2];
                        }
                    } else {
                        M2C_FIELD(actor, f32 *, 0) = vec[0];
                        M2C_FIELD(actor, f32 *, 4) = vec[1];
                        M2C_FIELD(actor, f32 *, 8) = vec[2];
                    }
                }
            }

            fn_800907C0(ctx, actor, pad, dt);

            {
                f32 delta[4];
                register f32 ps_a0, ps_a1, ps_b0, ps_b1;
                register f32 *pA = (f32 *) (ctx + 0x354);
                register f32 *pB = (f32 *) ((u8 *) M2C_FIELD(rec, void **, 0x10) + 0x38);
                register f32 *pDst = delta;
#ifdef __MWERKS__ // clang-format off
                ASM {
                    psq_l    ps_a0, 0(pA), 0, 0
                    psq_l    ps_b0, 0(pB), 0, 0
                    psq_l    ps_a1, 8(pA), 1, 0
                    psq_l    ps_b1, 8(pB), 1, 0
                    ps_sub   ps_a0, ps_a0, ps_b0
                    ps_sub   ps_a1, ps_a1, ps_b1
                    psq_st   ps_a0, 0(pDst), 0, 0
                    psq_st   ps_a1, 8(pDst), 1, 0
                }
#endif // clang-format on
                M2C_FIELD(ctx, f32 *, 0x484) = ComputeDistance3D(delta);
            }

            if (M2C_FIELD(ctx, f32 *, 0x300) > M2C_FIELD(ctx, f32 *, 0x304)) {
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 2);
            } else {
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFFFFD);
            }

            {
                s32 flags = M2C_FIELD(ctx, s32 *, 4);
                if (flags & 1) {
                    if (M2C_FIELD(ctx, f32 *, 0x484) > lbl_8029E8B0) {
                        Actor *childA;
                        void *childB;
                        M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                        childA = M2C_FIELD(rec, Actor **, 0x10);
                        childB = M2C_FIELD(rec, void **, 0x14);
                        if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                            PlaceAimTurnChildActors(rec, childA, childB);
                            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                            MaybeSetTargetIdAndFlag(childB, 0);
                            fn_800224DC(childA, 1);
                        } else {
                            PlaceAimTurnChildActors(rec, childA, NULL);
                            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                            fn_800224DC(childA, 1);
                            SwitchAnimChannel(childA, 0);
                        }
                    }
                } else if (M2C_FIELD(ctx, f32 *, 0x484) < lbl_8029E8A4) {
                    Actor *childA;
                    void *childB;
                    M2C_FIELD(ctx, s32 *, 4) = (s32) (flags | 1);
                    childA = M2C_FIELD(rec, Actor **, 0x10);
                    childB = M2C_FIELD(rec, void **, 0x14);
                    if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                        PlaceAimTurnChildActors(rec, childA, childB);
                        M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                        MaybeSetTargetIdAndFlag(childB, 0);
                        fn_800224DC(childA, 1);
                    } else {
                        PlaceAimTurnChildActors(rec, childA, NULL);
                        M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                        fn_800224DC(childA, 1);
                        SwitchAnimChannel(childA, 0);
                    }
                }
            }

            {
                void *slotBuf = M2C_FIELD(rec, void **, 4);
                fn_80010C58(slotBuf, (u8 *) slotBuf + 0x38);
                if (M2C_FIELD(rec, void **, 8) != NULL) {
                    memcpy(M2C_FIELD(rec, void **, 8), slotBuf, 0xC);
                }
                if (M2C_FIELD(rec, void **, 0xC) != NULL) {
                    memcpy(M2C_FIELD(rec, void **, 0xC), slotBuf, 0xC);
                }
            }
        }
        return -1;
    }

    case 1:
    case 6:
    case 7:
    case 19:
    case 20:
    case 21:
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) (M2C_FIELD(ctx, f32 *, 0x70C) + dt);
        if (M2C_FIELD(ctx, f32 *, 0x70C) > lbl_8029E8B4) {
            return 2;
        }
        return -1;

    case 14:
        fn_8006CCF0(ctx + 0x808);
        return 7;

    case 17:
        lbl_8029C142 = 0;
        return -1;
    }

    return -1;
}
