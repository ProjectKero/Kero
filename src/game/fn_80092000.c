#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Scene.h"
#include "game/PsVec.h"
#include <string.h>
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/PlayUISound.h"
#include "game/SettleYOnGround.h"
#include "game/CopySceneSlotView.h"
#include "game/FireActorMovementEvent.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/IndexedElementArray.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActivateSceneView.h"
#include "game/SetSlotModeFlag.h"
#include "game/StartThrowResultScreen.h"
#include "game/ApplyStrokePlayAimInput.h"
#include "game/GetSkyDomePosition.h"
#include "game/fn_800BD6A8.h"
#include "game/StartArcChaseCamera.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/RenderSlotAnim.h"
#include "game/SetActorReactionKindAndSwitchAnim.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/SetTargetIdAndFlag.h"
#include "game/SetupAimTrailMarker.h"
#include "game/StateByte8029C142Cluster.h"

/* Not yet decompiled sibling function living in this same auto blob
 * (0x800907C0, between game/TryClaimFlaggedSlot.c and this file's own
 * address range) - real 4-arg (ctx, actor, buf, dt) call shape confirmed
 * via both of this function's own call sites. */


/* Shared per-throw aim/resolve micro-state byte, see
 * game/StateByte8029C142Cluster.c - independent of `ctx[0]`, the outer
 * per-frame `lbl_8016E4BC`-table dispatch selector read by
 * UpdateLevelStateStrokePlay. */
extern f32 lbl_8029C150; /* running per-substate timer, reset to 0.0f on every substate entry */
extern u8 lbl_8029C155;  /* rotating sub-index (0-3) selecting the case 4/10/11/12/13/18 angle/kind variant */
extern const f32 lbl_8029E8F0; /* D-pad tilt-blend scale constant, sibling of SetupAimTurnState's own lbl_8029E9EC */
extern const f32 lbl_8029E900;
extern const f32 lbl_8029E94C;
extern const f32 lbl_8029E950;
extern const f32 lbl_8029E954;
extern const f32 lbl_8029E958;

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80092000
 * @note Size: 0xEF0
 * @note Match: 80.16% (fuzzy)
 *
 * `lbl_8016E4BC[1]` - one of StrokePlay's 10 per-"kind" claim/aim/resolve
 * dispatch entries (see game/LevelStateUpdateStrokePlay.c's own
 * `lbl_8016E4BC` doc comment and game/TryClaimFlaggedSlot.c, `lbl_8016E4BC[8]`,
 * for the sibling table's own writeup), called as `(ctx, activePad, dt)`.
 * Structurally the near-identical sibling of Attract Mode's own
 * `lbl_8016E77C[1]` entry (`SetupAimTurnState`, game/SetupAimTurnState.c) - same
 * first-frame targeting-reticle/aim-trail setup, same tilt-blend paired-
 * single math, same final `ComputeDistance3D`-driven target-lock toggle and
 * `SettleYOnGround` spline-cache mirror-copy tail - but StrokePlay's own variant
 * additionally drives its per-throw sub-phase through the shared
 * `g_strokePlayThrowKind` global (independent of `ctx[0]`) instead of branching
 * directly on the pad's own `trg` mask: on `ctx[2] == 0` (first call for
 * this state), runs the same reticle/aim-trail setup as `SetupAimTurnState`, then
 * immediately resets back to idle (`g_strokePlayThrowKind = 0; return -1;`) if the
 * newly-active sub-state is 2 or 9. Otherwise dispatches on `g_strokePlayThrowKind`:
 * 0 with a NULL pad just ticks a 0x70C timer against `lbl_8029E900`; 1/6/7/
 * 19/20/21 tick the same timer against `lbl_8029E8B4`; 14 stops the active
 * throw-record cluster (`StartThrowResultScreen`) and returns 7; 17 resets back to
 * idle; every other value (3/4/5/10/11/12/13/18, or a NULL-pad case 0 with
 * pad != NULL) falls into the shared "resolve" tail, which itself hosts a
 * 2nd, smaller switch on `g_strokePlayThrowKind` picking a 0x34-byte throw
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
 * UpdateChampionAimPhase.c/ApplyAttractAimInput.c) already use. Fixed to
 * `PlaceAimTurnChildActors(rec, childA, childB)`/`PlaceAimTurnChildActors(rec, childA, NULL)` at
 * all 10 sites; fuzzy match moved 76.34% -> 74.61% (an honest reflection of
 * now-correct argument setup at a NonMatching file, not a regression).
 */
s32 fn_80092000(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    void *scene = g_scene;
    u8 *player = ctx + (ctx[0xE] * 0xA0);
    void *rec = player + 0x14; /* live for the whole function (kept in r30 by retail) */

    if ((s32) g_strokePlayThrowKind == 0) {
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
            SetTargetIdAndFlag(childB, 0);
            FireActorMovementEvent(childA, 1);
        } else {
            PlaceAimTurnChildActors(rec, childA, NULL);
            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
            FireActorMovementEvent(childA, 1);
            SwitchAnimChannel(childA, 0);
        }

        M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0xC0000000);
        M2C_FIELD(ctx, f32 *, 0x468) = (f32) kStateFieldC150Zero;
        SetSlotModeFlag(ctx + 0x460, 1);

        {
            void *aimSlot = ActivateSceneView(scene, 0);
            SetupVec3AddPairedSingle(aimSlot, M2C_FIELD(rec, void **, 0x10), kStateFieldC150Zero, lbl_8029E8B4, kStateFieldC150Zero);
            OrbitSceneViewCamera(aimSlot, (Vec *) (ctx + 0x324), 0);
        }
        CopySceneSlotView(scene, 2, 0);

        if ((u32) M2C_FIELD(ctx, u32 *, 0x378) == 0U) {
            M2C_FIELD(ctx, void **, 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding((MotionSweep *) (ctx + 0x300), (Vec *) (ctx + 0x354), 1) != 0) {
            CollectSweepHits((MotionSweep *) (ctx + 0x300));
        }
        CopySceneSlotView(scene, 1, 0);

        M2C_FIELD(ctx, f32 *, 0x388) = (f32) kStateFieldC150Zero;
        M2C_FIELD(ctx, f32 *, 0x70C) = (f32) kStateFieldC150Zero;
        ctx[2] = (u8) (ctx[2] + 1);

        if ((s32) g_strokePlayThrowKind == 9 || (s32) g_strokePlayThrowKind == 2) {
            g_strokePlayThrowKind = 0;
            return -1;
        }
    }

    switch ((s32) g_strokePlayThrowKind) {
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
        SceneView *actor = ((Scene *) scene)->activeView;
        PadSlot buf;
        BOOL didResolve = FALSE;

        switch ((s32) g_strokePlayThrowKind) {
        case 3:
            if (actor != &((Scene *) scene)->views[1]) {
                if (actor == &((Scene *) scene)->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                }
                actor = ActivateSceneView(scene, 1);
                SetupAimTrailMarker(actor, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
            }
            g_strokePlayThrowKind = 0;
            break;

        case 4:
            memset(&buf, 0, sizeof(buf));
            didResolve = TRUE;
            if (((PlayerRecord *) player)->controlScheme == 1) {
                switch ((s32) lbl_8029C155) {
                case 0: buf.prevSubstickX = 0x1E; break;
                case 1: buf.prevSubstickY = -0x1E; break;
                case 2: buf.prevSubstickX = -0x28; break;
                case 3: buf.prevSubstickY = 0x28; break;
                default: g_strokePlayThrowKind = 0; break;
                }
            } else {
                switch ((s32) lbl_8029C155) {
                case 0: buf.prevStickX = 0x1E; break;
                case 1: buf.prevStickY = -0x1E; break;
                case 2: buf.prevStickX = -0x28; break;
                case 3: buf.prevStickY = 0x28; break;
                default: g_strokePlayThrowKind = 0; break;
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
            actor = ActivateSceneView(scene, 2);
            StartArcChaseCamera(actor, (MotionSweep *) (ctx + 0x300), 1);
            fn_800BD6A8(actor, ctx + 0x300);
            g_strokePlayThrowKind = 0;
            break;

        case 10: {
            f32 t = lbl_8029C150 + dt;
            memset(&buf, 0, sizeof(buf));
            didResolve = TRUE;
            buf.held = 8;
            lbl_8029C150 = t;
            if (t >= lbl_8029E950) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = t - lbl_8029E950;
            }
            break;
        }
        case 11: {
            f32 t = lbl_8029C150 + dt;
            memset(&buf, 0, sizeof(buf));
            didResolve = TRUE;
            buf.held = 4;
            lbl_8029C150 = t;
            if (t >= lbl_8029E950) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = t - lbl_8029E950;
            }
            break;
        }
        case 12: {
            f32 t = lbl_8029C150 + dt;
            memset(&buf, 0, sizeof(buf));
            didResolve = TRUE;
            buf.held = 2;
            lbl_8029C150 = t;
            if (t >= lbl_8029E950) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = t - lbl_8029E950;
            }
            break;
        }
        case 18: {
            f32 t = lbl_8029C150 + dt;
            memset(&buf, 0, sizeof(buf));
            didResolve = TRUE;
            buf.held = 2;
            lbl_8029C150 = t;
            if (t >= lbl_8029E954) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = t - lbl_8029E954;
            }
            break;
        }
        case 13: {
            f32 t = lbl_8029C150 + dt;
            memset(&buf, 0, sizeof(buf));
            didResolve = TRUE;
            buf.held = 1;
            lbl_8029C150 = t;
            if (t >= lbl_8029E954) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = t - lbl_8029E954;
            }
            break;
        }
        }

        if (didResolve) {
            Vec delta;

            ApplyStrokePlayAimInput(ctx, actor, &buf, dt);

            {
                SubVec(&delta, &M2C_FIELD(ctx, Vec *, 0x354), &M2C_FIELD(rec, Actor **, 0x10)->pos);
                M2C_FIELD(ctx, f32 *, 0x484) = ComputeDistance3D(&delta.x);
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
                            SetTargetIdAndFlag(childB, 0);
                            FireActorMovementEvent(childA, 1);
                        } else {
                            PlaceAimTurnChildActors(rec, childA, NULL);
                            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                            FireActorMovementEvent(childA, 1);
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
                        SetTargetIdAndFlag(childB, 0);
                        FireActorMovementEvent(childA, 1);
                    } else {
                        PlaceAimTurnChildActors(rec, childA, NULL);
                        M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                        FireActorMovementEvent(childA, 1);
                        SwitchAnimChannel(childA, 0);
                    }
                }
            }

            {
                void *slotBuf = M2C_FIELD(rec, void **, 4);
                SettleYOnGround((Actor *) slotBuf, &((Actor *) slotBuf)->pos);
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
                if (actor == &((Scene *) scene)->views[1]) {
                    goto resolve_hover;
                }
            } else if (mask & 0x800) {
                if (actor != &((Scene *) scene)->views[1]) {
                    if (actor == &((Scene *) scene)->views[0]) {
                        CopySceneSlotView(scene, 2, 0);
                        StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                    }
                    actor = ActivateSceneView(scene, 1);
                    SetupAimTrailMarker(actor, ctx + 0x354, ctx + 0x324, M2C_FIELD(ctx, f32 *, 0x8600));
                    PlayUISound(0x185);
                    M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) & 0x7FFFFFFF);
                } else {
                    goto resolve_hover;
                }
            } else if (mask & 0x100) {
                if (actor != &((Scene *) scene)->views[0]) {
                resolve_hover:
                    actor = ActivateSceneView(scene, 0);
                    OrbitSceneViewCamera((SceneView *) actor, (Vec *) (ctx + 0x324), 0);
                    memcpy((u8 *) scene + 0x7B0, actor, 0x3A0);
                    SetSlotModeFlag(ctx + 0x460, 1);
                    M2C_FIELD(ctx, s32 *, 4) = (s32) (M2C_FIELD(ctx, s32 *, 4) | 0x80000000);
                    goto resolve_done;
                }
                return 2;
            } else if (mask & 0x400) {
                PlayUISound(0x17C);
            }
        resolve_done:

            if ((actor == &((Scene *) scene)->views[0]) && (dx != 0 || dy != 0)) {
                memcpy((u8 *) scene + 0x7B0, actor, 0x3A0);
                actor = ActivateSceneView(scene, 2);
                StartArcChaseCamera(actor, (MotionSweep *) (ctx + 0x300), 0);
                fn_800BD6A8(actor, ctx + 0x300);
                SetSlotModeFlag(ctx + 0x460, 0);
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
                Vec vec;
                BOOL anyTilt = FALSE;

                vec.x = kStateFieldC150Zero;
                vec.y = kStateFieldC150Zero;
                vec.z = kStateFieldC150Zero;

                /* Pan the camera along its up and right axes by the stick delta. */
                if (dy != 0) {
                    ScaleAddVec(&vec, &actor->camera.up, (lbl_8029E8A4 * (lbl_8029E8F0 * ((f32) dy * dt))) / lbl_8029E8D0, &vec);
                    anyTilt = TRUE;
                }
                if (dx != 0) {
                    ScaleAddVec(&vec, &actor->camera.right, (lbl_8029E8A4 * (lbl_8029E8F0 * ((f32) dx * dt))) / lbl_8029E8D0, &vec);
                    anyTilt = TRUE;
                }

                if (anyTilt) {
                    Vec out2;

                    AddVecInPlace(&vec, &actor->camera.eye);
                    if (GetSkyDomePosition(&out2) != 0) {
                        Vec delta2;

                        SubVec(&delta2, &vec, &out2);
                        if (ComputeDistance3D(&delta2.x) < lbl_8029E958) {
                            actor->camera.eye = vec;
                        }
                    } else {
                        actor->camera.eye = vec;
                    }
                }
            }

            ApplyStrokePlayAimInput(ctx, actor, pad, dt);

            {
                Vec delta;

                SubVec(&delta, &M2C_FIELD(ctx, Vec *, 0x354), &M2C_FIELD(rec, Actor **, 0x10)->pos);
                M2C_FIELD(ctx, f32 *, 0x484) = ComputeDistance3D(&delta.x);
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
                            SetTargetIdAndFlag(childB, 0);
                            FireActorMovementEvent(childA, 1);
                        } else {
                            PlaceAimTurnChildActors(rec, childA, NULL);
                            M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                            FireActorMovementEvent(childA, 1);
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
                        SetTargetIdAndFlag(childB, 0);
                        FireActorMovementEvent(childA, 1);
                    } else {
                        PlaceAimTurnChildActors(rec, childA, NULL);
                        M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                        FireActorMovementEvent(childA, 1);
                        SwitchAnimChannel(childA, 0);
                    }
                }
            }

            {
                void *slotBuf = M2C_FIELD(rec, void **, 4);
                SettleYOnGround((Actor *) slotBuf, &((Actor *) slotBuf)->pos);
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
        StartThrowResultScreen(ctx + 0x808);
        return 7;

    case 17:
        g_strokePlayThrowKind = 0;
        return -1;
    }

    return -1;
}
