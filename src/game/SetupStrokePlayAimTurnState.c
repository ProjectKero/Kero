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
extern const f32 lbl_8029E94C;
extern const f32 lbl_8029E950;
extern const f32 lbl_8029E954;
extern const f32 lbl_8029E958;

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Shows or hides the active player's aim reticle (its marker part) and
 * restarts the aim animation, by whether the throw target is locked
 * (`flags` bit 0). Retail inlines this at four sites, each re-reading the
 * active player's record. */
static inline void RefreshAimReticle(u8 *ctx) {
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14;
    Actor *frog = *(Actor **) (rec + 0x10);
    Actor *marker = *(Actor **) (rec + 0x14);

    if (!(((LevelData *) ctx)->flags & 1)) {
        PlaceAimTurnChildActors(rec, frog, marker);
        marker->flags &= ~(0x20000000 | 0x40);
        SetTargetIdAndFlag(marker, 0);
        FireActorMovementEvent(frog, 1);
    } else {
        PlaceAimTurnChildActors(rec, frog, NULL);
        marker->flags |= 0x20000000 | 0x40;
        FireActorMovementEvent(frog, 1);
        SwitchAnimChannel(frog, 0);
    }
}

/* Locks the aim target once the aim is within 2 units of it and unlocks it
 * past 4, redrawing the reticle when that changes (ctx+0x484 is the distance),
 * and flags whether the launch power is above its limit (bit 1). */
static inline void UpdateAimTargetLock(u8 *ctx) {
    LevelData *lv = (LevelData *) ctx;

    if (*(f32 *) (ctx + 0x300) > *(f32 *) (ctx + 0x304)) {
        lv->flags |= 2;
    } else {
        lv->flags &= ~2;
    }
    if (lv->flags & 1) {
        if (*(f32 *) (ctx + 0x484) > lbl_8029E8B0) {
            lv->flags &= ~1;
            RefreshAimReticle(ctx);
        }
    } else if (*(f32 *) (ctx + 0x484) < lbl_8029E8A4) {
        lv->flags |= 1;
        RefreshAimReticle(ctx);
    }
}

/* Lays the active player's frog's second and third parts on the first. */
static inline void SettleAimParts(u8 *rec) {
    Actor *first = *(Actor **) (rec + 4);

    SettleYOnGround(first, &first->pos);
    if (*(Actor **) (rec + 8) != NULL) {
        (*(Actor **) (rec + 8))->pos = first->pos;
    }
    if (*(Actor **) (rec + 0xC) != NULL) {
        (*(Actor **) (rec + 0xC))->pos = first->pos;
    }
}

/**
 * @note Address: 0x80092000
 * @note Size: 0xEF0
 *
 * `lbl_8016E4BC[1]`, stroke play's aim phase and the twin of attract mode's
 * SetupAimTurnState (game/AttractMode.c). `g_strokePlayThrowKind` is the
 * throw the phase is demonstrating (kinds 4, 10 to 13 and 18 inject fake pad
 * input for the tutorial throws); with none (0) the phase does nothing.
 * The first call poses the frog's parts for aiming, sets up the aim and
 * the scene view (view 0, then a copy in slot 2) and previews the throw.
 * Then, by the kind: 0 with no pad just times out after 3 seconds (2); 1, 6,
 * 7, 19, 20 and 21 time out after 1 second; 14 shows the throw result
 * screen and ends the phase with 7; 17 resets the kind; every other kind and
 * a pad go on to the shared tail. The tail applies the (real or injected) pad
 * to the aim, refreshes the target lock and the frog's parts, and handles
 * the buttons: 0x200 cancels (returning to the aim camera), 0x800 swaps to the
 * overview, 0x100 to the throw view, 0x400 beeps; the stick pans the
 * camera.
 */
s32 SetupStrokePlayAimTurnState(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    Scene *scene = g_scene;
    u8 *rec = ctx + (ctx[0xE] * 0xA0) + 0x14; /* live for the whole function (kept in r30 by retail) */
    u8 resolve = 0;

    switch (g_strokePlayThrowKind) {
    case 0:
        return -1;
    }

    if (ctx[2] == 0) {
        SceneView *view;
        Actor *frog;
        Actor *marker;

        SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 4), 1);
        if (*(Actor **) (rec + 8) != NULL) {
            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 8), 1);
        }
        if (*(Actor **) (rec + 0xC) != NULL) {
            SetActorReactionKindAndSwitchAnim(*(s32 *) (rec + 0xC), 1);
        }
        RefreshAimReticle(ctx);

        lv->flags |= 0xC0000000;
        *(f32 *) (ctx + 0x468) = kStateFieldC150Zero;
        SetSlotModeFlag(ctx + 0x460, 1);
        view = ActivateSceneView(scene, 0);
        SetupVec3AddPairedSingle(view, lv->players[lv->activePlayer].field0x24, kStateFieldC150Zero, lbl_8029E8B4, kStateFieldC150Zero);
        OrbitSceneViewCamera(view, (Vec *) (ctx + 0x324), 0);
        CopySceneSlotView(scene, 2, 0);
        if (*(void **) (ctx + 0x378) == NULL) {
            *(void **) (ctx + 0x378) = CreateIndexedElementArray(0xC, 0x100, 0x40);
        }
        if (SimulateProjectileLanding((MotionSweep *) (ctx + 0x300), (Vec *) (ctx + 0x354), 1) != 0) {
            CollectSweepHits((MotionSweep *) (ctx + 0x300));
        }
        CopySceneSlotView(scene, 1, 0);
        *(f32 *) (ctx + 0x388) = kStateFieldC150Zero;
        *(f32 *) (ctx + 0x70C) = kStateFieldC150Zero;
        ctx[2] = ctx[2] + 1;
        switch ((s32) g_strokePlayThrowKind) {
        case 9:
        case 2:
            g_strokePlayThrowKind = 0;
            return -1;
        }
    }

    switch (g_strokePlayThrowKind) {
    case 0:
        if (pad == NULL) {
            *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
            if (*(f32 *) (ctx + 0x70C) > lbl_8029E900) {
                return 2;
            }
            return -1;
        }
        goto aimTail;
    case 1:
    case 6:
    case 7:
    case 19:
    case 20:
    case 21:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) > lbl_8029E8B4) {
            return 2;
        }
        return -1;

    case 14:
        StartThrowResultScreen(ctx + 0x808);
        return 7;

    case 17:
        g_strokePlayThrowKind = 0;
        return -1;

    default:
    aimTail: {
        SceneView *view = scene->activeView;
        PadSlot buf;

        switch (g_strokePlayThrowKind) {
        case 3:
            if (view != &scene->views[1]) {
                if (view == &scene->views[0]) {
                    CopySceneSlotView(scene, 2, 0);
                    StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                }
                view = ActivateSceneView(scene, 1);
                SetupAimTrailMarker(view, ctx + 0x354, ctx + 0x324, *(f32 *) (ctx + 0x8600));
                lv->flags &= 0x7FFFFFFF;
            }
            g_strokePlayThrowKind = 0;
            break;

        case 4:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            if (lv->players[lv->activePlayer].controlScheme == 1) {
                switch (lbl_8029C155) {
                case 0:
                    buf.prevSubstickX = 0x1E;
                    break;
                case 1:
                    buf.prevSubstickY = -0x1E;
                    break;
                case 2:
                    buf.prevSubstickX = -0x28;
                    break;
                case 3:
                    buf.prevSubstickY = 0x28;
                    break;
                default:
                    g_strokePlayThrowKind = 0;
                    break;
                }
            } else {
                switch (lbl_8029C155) {
                case 0:
                    buf.prevStickX = 0x1E;
                    break;
                case 1:
                    buf.prevStickY = -0x1E;
                    break;
                case 2:
                    buf.prevStickX = -0x28;
                    break;
                case 3:
                    buf.prevStickY = 0x28;
                    break;
                default:
                    g_strokePlayThrowKind = 0;
                    break;
                }
            }
            lbl_8029C150 = lbl_8029C150 + dt;
            if (lbl_8029C150 >= lbl_8029E94C) {
                lbl_8029C150 = lbl_8029C150 - lbl_8029E94C;
                lbl_8029C155 += 1;
            }
            break;

        case 5:
            view = ActivateSceneView(scene, 2);
            StartArcChaseCamera(view, (MotionSweep *) (ctx + 0x300), 1);
            fn_800BD6A8(view, ctx + 0x300);
            g_strokePlayThrowKind = 0;
            break;

        case 10:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 8;
            lbl_8029C150 = lbl_8029C150 + dt;
            if (lbl_8029C150 >= lbl_8029E950) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = lbl_8029C150 - lbl_8029E950;
            }
            break;
        case 11:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 4;
            lbl_8029C150 = lbl_8029C150 + dt;
            if (lbl_8029C150 >= lbl_8029E950) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = lbl_8029C150 - lbl_8029E950;
            }
            break;
        case 12:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 2;
            lbl_8029C150 = lbl_8029C150 + dt;
            if (lbl_8029C150 >= lbl_8029E950) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = lbl_8029C150 - lbl_8029E950;
            }
            break;
        case 18:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 2;
            lbl_8029C150 = lbl_8029C150 + dt;
            if (lbl_8029C150 >= lbl_8029E954) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = lbl_8029C150 - lbl_8029E954;
            }
            break;
        case 13:
            memset(&buf, 0, sizeof(PadSlot));
            resolve = 1;
            buf.held = 1;
            lbl_8029C150 = lbl_8029C150 + dt;
            if (lbl_8029C150 >= lbl_8029E954) {
                g_strokePlayThrowKind = 0;
                lbl_8029C150 = lbl_8029C150 - lbl_8029E954;
            }
            break;
        }

        if (resolve) {
            Vec delta;

            ApplyStrokePlayAimInput(ctx, view, &buf, dt);
            SubVec(&delta, (Vec *) (ctx + 0x354), &lv->players[lv->activePlayer].field0x24->pos);
            *(f32 *) (ctx + 0x484) = ComputeDistance3D(&delta.x);
            UpdateAimTargetLock(ctx);
            SettleAimParts(rec);
        }

        if (pad == NULL) {
            return -1;
        }

        {
            u32 mask = pad->trg;
            u8 scheme = lv->players[lv->activePlayer].controlScheme;
            s32 dx;
            s32 dy;

            if (scheme == 2) {
                if (mask & 0x40) {
                    mask |= 0x100;
                }
                if (mask & 0x20) {
                    mask |= 0x200;
                }
            }
            if (scheme == 1) {
                dx = pad->prevStickX;
                dy = pad->prevStickY;
            } else {
                dx = pad->prevSubstickX;
                dy = pad->prevSubstickY;
            }

            if (mask & 0x200) {
                if (view == &scene->views[1]) {
                    goto backToAim;
                }
            } else if (mask & 0x800) {
                if (view != &scene->views[1]) {
                    if (view == &scene->views[0]) {
                        CopySceneSlotView(scene, 2, 0);
                        StartArcChaseCamera(ActivateSceneView(scene, 2), (MotionSweep *) (ctx + 0x300), 0);
                    }
                    view = ActivateSceneView(scene, 1);
                    SetupAimTrailMarker(view, ctx + 0x354, ctx + 0x324, *(f32 *) (ctx + 0x8600));
                    PlayUISound(0x185);
                    lv->flags &= 0x7FFFFFFF;
                } else {
                    goto backToAim;
                }
            } else if (mask & 0x100) {
                if (view != &scene->views[0]) {
                backToAim:
                    view = ActivateSceneView(scene, 0);
                    OrbitSceneViewCamera(view, (Vec *) (ctx + 0x324), 0);
                    memcpy((u8 *) scene + 0x7B0, view, 0x3A0);
                    SetSlotModeFlag(ctx + 0x460, 1);
                    lv->flags |= 0x80000000;
                    goto buttonsDone;
                }
                return 2;
            } else if (mask & 0x400) {
                PlayUISound(0x17C);
            }
        buttonsDone:

            if (view == &scene->views[0] && (dx != 0 || dy != 0)) {
                memcpy((u8 *) scene + 0x7B0, view, 0x3A0);
                view = ActivateSceneView(scene, 2);
                StartArcChaseCamera(view, (MotionSweep *) (ctx + 0x300), 0);
                fn_800BD6A8(view, ctx + 0x300);
                SetSlotModeFlag(ctx + 0x460, 0);
            }

            if (view->status == 3) {
                if (dy != 0) {
                    view->arcProgress = view->arcProgress + lbl_8029E8A4 * ((f32) dy * dt) / lbl_8029E8D0;
                    if (view->arcProgress > lbl_8029E8B4) {
                        view->arcProgress = lbl_8029E8B4;
                    }
                    if (view->arcProgress < kStateFieldC150Zero) {
                        view->arcProgress = kStateFieldC150Zero;
                    }
                    fn_800BD6A8(view, ctx + 0x300);
                }
            } else {
                Vec vec;
                BOOL anyTilt = FALSE;

                vec.x = kStateFieldC150Zero;
                vec.y = kStateFieldC150Zero;
                vec.z = kStateFieldC150Zero;

                /* Pan the camera along its up and right axes by the stick delta. */
                if (dy != 0) {
                    ScaleAddVec(&vec, &view->camera.up, (lbl_8029E8A4 * (lbl_8029E8F0 * ((f32) dy * dt))) / lbl_8029E8D0, &vec);
                    anyTilt = TRUE;
                }
                if (dx != 0) {
                    ScaleAddVec(&vec, &view->camera.right, (lbl_8029E8A4 * (lbl_8029E8F0 * ((f32) dx * dt))) / lbl_8029E8D0, &vec);
                    anyTilt = TRUE;
                }
                if (anyTilt) {
                    Vec out2;

                    AddVecInPlace(&vec, &view->camera.eye);
                    if (GetSkyDomePosition(&out2) != 0) {
                        Vec delta2;

                        SubVec(&delta2, &vec, &out2);
                        if (ComputeDistance3D(&delta2.x) < lbl_8029E958) {
                            view->camera.eye = vec;
                        }
                    } else {
                        view->camera.eye = vec;
                    }
                }
            }

            ApplyStrokePlayAimInput(ctx, view, pad, dt);
            {
                Vec delta;

                SubVec(&delta, (Vec *) (ctx + 0x354), &lv->players[lv->activePlayer].field0x24->pos);
                *(f32 *) (ctx + 0x484) = ComputeDistance3D(&delta.x);
            }
            UpdateAimTargetLock(ctx);
            SettleAimParts(rec);
        }
        return -1;
    }
    }

    return -1;
}
