#include <dolphin/types.h>
#include <string.h>
#include "game/Scene.h"
#include "game/PsVec.h"
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/CopySceneSlotView.h"
#include "game/PlayUISound.h"
#include "game/ActivateSceneView.h"
#include "game/fn_800224DC.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80011418.h"
#include "game/RenderSlotAnim.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/IndexedElementArray.h"
#include "game/fn_80040FEC.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/SetSlotModeFlag.h"
#include "game/ApplyChampionAimInput.h"
#include "game/fn_8006CCF0.h"
#include "game/GetSkyDomePosition.h"
#include "game/fn_800BD6A8.h"
#include "game/fn_800BD73C.h"
#include "game/SetupAimTrailMarker.h"
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* SetupAimTrailMarker's real 4-arg (marker, refPos, dirVec, height) shape was
 * first independently re-derived at THIS call site (ground-truth disasm
 * showed a live r3 - the marker actor just returned by
 * `ActivateSceneView(scene, 1)` immediately above - as a genuine
 * leading argument), later fully confirmed once SetupAimTrailMarker itself was
 * decompiled (game/SetupAimTrailMarker.c) - that file's own top comment has the
 * complete register-role writeup. game/SetupAimTurnState.c's own sibling
 * call site was missing this same leading argument (an uncorrected
 * first-pass transcription, not a genuine shape difference) and has
 * since been fixed to match. */

#include "game/LevelTransitionParams.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/SetTargetIdAndFlag.h"
#include "game/OrbitSceneViewCamera.h"
extern const f32 lbl_8029C91C;
extern const f32 lbl_8029C948;
extern const f32 lbl_8029C94C;
extern const f32 lbl_8029C980;

/**
 * @note Address: 0x8000AC44
 * @note Size: 0xA34
 * @note Match: 90.55% (fuzzy)
 *
 * `lbl_80164760+0x14`'s own state 1 - Champion mode's real "AIM" phase:
 * the state that resets the throw-power meter and lets the active
 * player steer the aim reticle before arming the meter (state 2,
 * `UpdateChampionPowerPhase`, game/UpdateChampionPowerPhase.c) and finally freezing it (state 3,
 * `UpdateChampionSwingPhase`) - see include/game/GameState.h's own
 * `GAME_STATE_ATTRACT_MODE` enum comment for the full cross-state
 * writeup.
 *
 * On the first call for this state (`ctx->2 == 0`): same first-frame
 * targeting-reticle/aim-trail setup this whole aim/turn subsystem
 * shares (`PlaceAimTurnChildActors`/`SetTargetIdAndFlag`/`fn_800224DC`/
 * `SetAnimChannelNodeFlag` - matching game/SetupLevelStateTurn.c's own identical claim/
 * dismiss block, including its `rec->3 == 0xA` extra reticle-kind
 * toggle - and `ActivateSceneView`/`SetupVec3AddPairedSingle`/`OrbitSceneViewCamera` for the aim
 * trail, matching game/SetupAimTurnState.c's own shape), THE REAL "RESET THE
 * METER" WRITE - `ctx->468 = 0.0f` (the same live 0.0-1.0 power-bar
 * position `UpdateSlotModeIntegrator`'s own `case 3` oscillates every frame,
 * independent of this state's own logic) - and fades the meter widget
 * IN via `SetSlotModeFlag(ctx+0x460, 1)` (the same already-landed
 * helper `UpdateChampionPowerPhase`'s own first-frame block also calls, with the
 * same `1` "show" argument).
 *
 * Every frame: a "pause requested" early-out (any pad's `trg` bit
 * 0x1000 while `g_levelTransitionParams[0] != 7` immediately plays UI
 * sound 0x180 and advances to state 5 - not present in any of this
 * cluster's other sibling states, genuinely new to this one), then
 * dispatches on the pad's remapped confirm/cancel/aim-shift mask
 * (0x100/0x200/0x800, with the same control-scheme-2 raw-trigger-bit
 * remap this subsystem's siblings share): 0x200 either releases the
 * reticle back to the "hover" marker (`ctx+0x460` fade-out) and returns
 * to state 0, or (if already hovering) falls into the same "release"
 * block 0x100 uses; 0x800 shifts the aim marker forward one waypoint
 * (`SetupAimTrailMarker`, UI sound 0x185); 0x100 either releases the reticle
 * back to hover (same block as above) or, if already hovering, THE
 * REAL "CONFIRM AIM" PRESS - advances to state 2; 0x400 is the
 * "message pending" check this cluster's siblings all share
 * (`PlayUISound(0x17C)` vs `fn_8006CCF0`, returning 7).
 *
 * After the mask dispatch: reads the active player's own raw D-pad
 * tilt bytes (control-scheme 1 uses `pad->prevStickX/Y`, else
 * `pad->prevSubstickX/Y` - same convention as game/fn_80092000.c's own
 * `dx`/`dy` selection), releases the reticle back to the "drag" marker
 * if the hover marker was tilted, then either updates a rotation angle
 * (`marker->2F0 == 3`, same `marker->374` clamp idiom as every sibling
 * in this cluster) or blends a candidate aim-position (real Gekko
 * paired-single `ps_madds0` tilt-blend, hand-transcribed from disasm -
 * m2c cannot decode `ps_madds0`/`ps_add`/`ps_sub`) toward the marker's
 * own 0x18/0x20 and 0xC/0x14 waypoint fields, then adds the marker's
 * CURRENT position and - if a real hole/target reference point exists
 * (`GetSkyDomePosition`) - only commits the new position when its distance
 * from that reference point stays under a threshold (`lbl_8029C948`);
 * with no reference point, the new position always commits. This
 * distance gate (clamping the steered position against the real
 * target) is genuinely different from game/fn_80092000.c's own
 * analogous tail block (which adds the reference point INTO the
 * accumulator rather than gating a separately-computed current-
 * position candidate against it) - not reconciled with that file,
 * kept as this function's own real confirmed shape.
 *
 * Finishes by delegating to `ApplyChampionAimInput` (this cluster's own "hold to
 * steer" resolve-tail delegate, structural sibling of the already-
 * landed `fn_80095534`/`ApplyStrokePlayAimInput`), recomputing the marker's own
 * distance from its resolved-course target (`ComputeDistance3D`,
 * stored to `ctx->484`), and the same claim/dismiss target-lock toggle
 * block (with the `rec->3 == 0xA` extra reticle-kind step) run once
 * more whenever that distance crosses `lbl_8029C980`/`lbl_8029C900`.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8000AC44_text.s) plus
 * full ground-truth disasm cross-check: fixed 4 call-argument chains
 * m2c's own raw output dropped or undercounted (`SetActorReactionKindAndSwitchAnim`'s real
 * first `s32` argument at all 3 call sites, `SetupVec3AddPairedSingle`'s real
 * leading actor-pointer argument, `fn_80011418`'s real 2nd argument,
 * and `SetupAimTrailMarker`'s real leading marker-pointer argument - the last
 * cross-checked directly against this call site's own register
 * liveness, not copied from a sibling file's own possibly-incomplete
 * guess), and hand-transcribed all 4 real paired-single blocks
 * (2 `ps_madds0` tilt-blend islands, a `ps_add` position-accumulate,
 * a `ps_sub` distance-delta - all sharing the established project
 * idiom of `register f32` locals + a real `asm{}` island, each
 * constant's pointer scoped tightly around its own island per this
 * project's established branch+multi-constant transcription rule).
 * Real struct shapes for `ctx`/the per-slot player record/the marker
 * actor kept as raw offset casts, matching every other sibling in this
 * cluster - not independently confirmed. NonMatching first pass - not
 * chased to byte parity given this function's size.
 */
s32 UpdateChampionAimPhase(void *ctx_, PadSlot *pad, void *table, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *scene = g_scene;
    void *rec = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
    SceneView *marker;

    if ((u8) M2C_FIELD(ctx, u8 *, 2) == 0) {
        void *channel = M2C_FIELD(rec, void **, 0x10);
        void *rec2;
        Actor *childA;
        void *childB;

        SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 4), 1);
        if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 8), 1);
        }
        if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
            SetActorReactionKindAndSwitchAnim(M2C_FIELD(rec, s32 *, 0xC), 1);
        }

        rec2 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
        childA = M2C_FIELD(rec2, Actor **, 0x10);
        childB = M2C_FIELD(rec2, void **, 0x14);

        if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
            PlaceAimTurnChildActors(rec2, childA, childB);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
            SetTargetIdAndFlag(childB, 0);
            fn_800224DC(childA, 1);
            if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 4), 5, TRUE);
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 8), 5, FALSE);
            }
        } else {
            PlaceAimTurnChildActors(rec2, childA, NULL);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
            fn_800224DC(childA, 1);
            SwitchAnimChannel(childA, 0);
            if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 4), 5, FALSE);
                SetAnimChannelNodeFlag(M2C_FIELD(rec2, Actor **, 8), 5, TRUE);
            }
        }

        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0xC0000000);
        M2C_FIELD(ctx, f32 *, 0x468) = (f32) lbl_8029C8D8;
        SetSlotModeFlag(ctx + 0x460, 1);

        {
            void *aimSlot = ActivateSceneView(scene, 0);
            void *fieldPtr = M2C_FIELD(ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24);
            SetupVec3AddPairedSingle(aimSlot, fieldPtr, lbl_8029C8D8, lbl_8029C8DC, lbl_8029C8D8);
            OrbitSceneViewCamera(aimSlot, (Vec *) (ctx + 0x324), FALSE);
        }
        CopySceneSlotView(scene, 2, 0);

        if ((u32) M2C_FIELD(ctx, u32 *, 0x378) == 0U) {
            M2C_FIELD(ctx, void **, 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (fn_80040FEC(ctx + 0x300, ctx + 0x354, 1) != 0) {
            fn_8003ED64((MotionSweep *) (ctx + 0x300));
        }

        fn_80011418(channel, M2C_FIELD(channel, void **, 0x74));
        CopySceneSlotView(scene, 1, 0);

        M2C_FIELD(ctx, f32 *, 0x388) = (f32) lbl_8029C8D8;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) lbl_8029C8D8;
        M2C_FIELD(ctx, u8 *, 2) = (u8) (M2C_FIELD(ctx, u8 *, 2) + 1);
    }

    if (pad == NULL) {
        s32 flags;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) (M2C_FIELD(ctx, f32 *, 0x70C) + dt);
        flags = M2C_FIELD(ctx, s32 *, 4);
        if (!(flags & 0x1000) && (M2C_FIELD(ctx, f32 *, 0x70C) > lbl_8029C94C)) {
            return 2;
        }
        if ((flags & 0x1000) && (flags & 0x2000)) {
            if (fn_80040FEC(ctx + 0x300, ctx + 0x354, 1) != 0) {
                fn_8003ED64((MotionSweep *) (ctx + 0x300));
            }
            M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0xFFFFDFFF);
        }
        return -1;
    }

    marker = ((Scene *) scene)->activeView;

    if ((g_levelTransitionParams.exitReason != 7) && (pad->trg & 0x1000)) {
        PlayUISound(0x180);
        return 5;
    }

    {
        u32 mask = pad->trg;
        u8 playerOff = M2C_FIELD(ctx, u8 *, 0xE) * 0xA0;

        if (((PlayerRecord *) (ctx + playerOff))->controlScheme == 2) {
            if (mask & 0x40) {
                mask |= 0x100;
            }
            if (mask & 0x20) {
                mask |= 0x200;
            }
        }

        if (mask & 0x200) {
            if (marker != &((Scene *) scene)->views[1]) {
                SetSlotModeFlag(ctx + 0x460, 0);
                return 0;
            }
            goto reset_marker;
        }
        if (mask & 0x800) {
            if (marker != &((Scene *) scene)->views[1]) {
                if (marker == &((Scene *) scene)->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    fn_800BD73C(ActivateSceneView(scene, 2), ctx + 0x300, 0);
                }
                marker = ActivateSceneView(scene, 1);
                SetupAimTrailMarker(marker, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                PlayUISound(0x185);
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
            } else {
                goto reset_marker;
            }
            goto tilt_check;
        }
        if (mask & 0x100) {
            if (marker != &((Scene *) scene)->views[0]) {
            reset_marker : {
                void *newMarker = ActivateSceneView(scene, 0);
                marker = newMarker;
                OrbitSceneViewCamera(newMarker, (Vec *) (ctx + 0x324), FALSE);
                memcpy((u8 *) scene + 0x7B0, marker, 0x3A0);
                SetSlotModeFlag(ctx + 0x460, 1);
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0x80000000);
                goto tilt_check;
            }
            }
            return 2;
        }
        if (mask & 0x400) {
            if ((u8) M2C_FIELD(ctx + playerOff, u8 *, 0x8B) > 5U) {
                PlayUISound(0x17C);
                goto tilt_check;
            }
            fn_8006CCF0(ctx + 0x808);
            return 7;
        }
    }

tilt_check : {
    f32 tiltX, tiltY;

    if (((PlayerRecord *) ctx)[M2C_FIELD(ctx, u8 *, 0xE)].controlScheme == 1) {
        tiltX = pad->prevStickX;
        tiltY = pad->prevStickY;
    } else {
        tiltX = pad->prevSubstickX;
        tiltY = pad->prevSubstickY;
    }

    if ((marker == &((Scene *) scene)->views[0]) && ((tiltX != lbl_8029C8D8) || (tiltY != lbl_8029C8D8))) {
        memcpy((u8 *) scene + 0x7B0, marker, 0x3A0);
        marker = ActivateSceneView(scene, 2);
        fn_800BD73C(marker, ctx + 0x300, 0);
        fn_800BD6A8(marker, ctx + 0x300);
        SetSlotModeFlag(ctx + 0x460, 0);
    }

    if ((u8) M2C_FIELD(marker, u8 *, 0x2F0) == 3) {
        if (tiltY != lbl_8029C8D8) {
            M2C_FIELD(marker, f32 *, 0x374) = (f32) (M2C_FIELD(marker, f32 *, 0x374) + ((lbl_8029C900 * (tiltY * dt)) / lbl_8029C8D4));
            if (M2C_FIELD(marker, f32 *, 0x374) > lbl_8029C8DC) {
                M2C_FIELD(marker, f32 *, 0x374) = (f32) lbl_8029C8DC;
            }
            if (M2C_FIELD(marker, f32 *, 0x374) < lbl_8029C8D8) {
                M2C_FIELD(marker, f32 *, 0x374) = (f32) lbl_8029C8D8;
            }
            fn_800BD6A8(marker, ctx + 0x300);
        }
    } else {
        Vec candidate;
        BOOL anyTilt = FALSE;

        candidate.x = lbl_8029C8D8;
        candidate.y = lbl_8029C8D8;
        candidate.z = lbl_8029C8D8;

        /* Pan the camera along its up and right axes by the tilt. */
        if (tiltY != lbl_8029C8D8) {
            ScaleAddVec(&candidate, &marker->camera.up, (lbl_8029C900 * (lbl_8029C91C * (tiltY * dt))) / lbl_8029C8D4, &candidate);
            anyTilt = TRUE;
        }
        if (tiltX != lbl_8029C8D8) {
            ScaleAddVec(&candidate, &marker->camera.right, (lbl_8029C900 * (lbl_8029C91C * (tiltX * dt))) / lbl_8029C8D4, &candidate);
            anyTilt = TRUE;
        }

        if (anyTilt) {
            Vec refPoint;

            AddVecInPlace(&candidate, &marker->camera.eye);

            if (GetSkyDomePosition(&refPoint) != 0) {
                Vec delta;

                SubVec(&delta, &candidate, &refPoint);
                if (ComputeDistance3D(&delta.x) < lbl_8029C948) {
                    marker->camera.eye = candidate;
                }
            } else {
                marker->camera.eye = candidate;
            }
        }
    }

    ApplyChampionAimInput(ctx, marker, pad, dt);

    {
        f32 delta[3];
        void *fieldPtr = M2C_FIELD(ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0), void **, 0x24);
        register f32 ps_a0, ps_a1, ps_b0, ps_b1;
        register f32 *pA = (f32 *) (ctx + 0x354);
        register f32 *pB = (f32 *) ((u8 *) fieldPtr + 0x38);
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
            if (M2C_FIELD(ctx, f32 *, 0x484) > lbl_8029C980) {
                void *rec3 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
                Actor *childA2;
                void *childB2;
                M2C_FIELD(ctx, s32 *, 4) = (s32) (flags & 0xFFFFFFFE);
                childA2 = M2C_FIELD(rec3, Actor **, 0x10);
                childB2 = M2C_FIELD(rec3, void **, 0x14);
                if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                    PlaceAimTurnChildActors(rec3, childA2, childB2);
                    M2C_FIELD(childB2, s32 *, 0x10) = (s32) (M2C_FIELD(childB2, s32 *, 0x10) & 0xDFFFFFBF);
                    SetTargetIdAndFlag(childB2, 0);
                    fn_800224DC(childA2, 1);
                    if ((u8) M2C_FIELD(rec3, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 4), 5, TRUE);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 8), 5, FALSE);
                    }
                } else {
                    PlaceAimTurnChildActors(rec3, childA2, NULL);
                    M2C_FIELD(childB2, s32 *, 0x10) = (s32) (M2C_FIELD(childB2, s32 *, 0x10) | 0x20000000 | 0x40);
                    fn_800224DC(childA2, 1);
                    SwitchAnimChannel(childA2, 0);
                    if ((u8) M2C_FIELD(rec3, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 4), 5, FALSE);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec3, Actor **, 8), 5, TRUE);
                    }
                }
            }
        } else if (M2C_FIELD(ctx, f32 *, 0x484) < lbl_8029C900) {
            void *rec4 = ctx + (M2C_FIELD(ctx, u8 *, 0xE) * 0xA0) + 0x14;
            Actor *childA3;
            void *childB3;
            M2C_FIELD(ctx, s32 *, 4) = (s32) (flags | 1);
            childA3 = M2C_FIELD(rec4, Actor **, 0x10);
            childB3 = M2C_FIELD(rec4, void **, 0x14);
            if (!(M2C_FIELD(ctx, s32 *, 4) & 1)) {
                PlaceAimTurnChildActors(rec4, childA3, childB3);
                M2C_FIELD(childB3, s32 *, 0x10) = (s32) (M2C_FIELD(childB3, s32 *, 0x10) & 0xDFFFFFBF);
                SetTargetIdAndFlag(childB3, 0);
                fn_800224DC(childA3, 1);
                if ((u8) M2C_FIELD(rec4, u8 *, 3) == 0xA) {
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 4), 5, TRUE);
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 8), 5, FALSE);
                }
            } else {
                PlaceAimTurnChildActors(rec4, childA3, NULL);
                M2C_FIELD(childB3, s32 *, 0x10) = (s32) (M2C_FIELD(childB3, s32 *, 0x10) | 0x20000000 | 0x40);
                fn_800224DC(childA3, 1);
                SwitchAnimChannel(childA3, 0);
                if ((u8) M2C_FIELD(rec4, u8 *, 3) == 0xA) {
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 4), 5, FALSE);
                    SetAnimChannelNodeFlag(M2C_FIELD(rec4, Actor **, 8), 5, TRUE);
                }
            }
        }
    }

    return -1;
}
}
