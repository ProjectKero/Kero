#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/FloatEpsilon.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/PlaceAimTurnChildActors.h"
#include "game/PlayUISound.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/ShotParams.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/fn_8003ED64.h"
#include "game/fn_80040FEC.h"
#include "game/fn_800BD6A8.h"
#include "game/fn_800BD73C.h"
#include "game/ApplyStrokePlayAimInput.h"

/* stroke play's own copies of the aim constants */
extern const f32 lbl_8029E8A4; /* 2.0f: overall input rate */
extern const f32 lbl_8029E8C8; /* -85 degrees: lowest pitch */
extern const f32 lbl_8029E8D0; /* 74.0f: stick deflection for full input */
extern const f32 lbl_8029E8D4; /* 0.25f: how fast holding the stick ramps up */
extern const f32 lbl_8029E8D8; /* pi */
extern const f32 lbl_8029E8DC; /* 0.125f: pi/8 per second of turn */
extern const f32 lbl_8029E8E0; /* 4 degrees per second of pitch */
extern const f32 lbl_8029E8E4; /* -10 degrees: highest pitch */
extern const f32 lbl_8029E8E8; /* 0.2f: curve per second */
extern const f32 lbl_8029E8EC; /* 1.5f: curve limit during event 5 */

/**
 * @note Address: 0x800907C0
 * @note Size: 0x8C0
 *
 * Stroke play's per-frame aim input, called by fn_80092000 with the
 * player's pad (or a scripted pad record) and the scene view. The active
 * player's control scheme picks the input: the stick (scheme 0: main stick,
 * or the D-pad bits when bit 0x40 is held; scheme 1: C-stick, or its bits
 * with 0x20; scheme 2: main stick) turns the aim and changes the power,
 * ramping up the longer it's held (ctx+0x388); bits 8/4 lower/raise the
 * pitch within -85 to -10 degrees and bits 1/2 change the curve (ctx+0x38C,
 * capped by the player's limit), each with a click sound when first
 * pressed. If anything changed, the new shot is traced on a copy of the
 * shot setup and kept only if the trace succeeds; a turn also re-aims the
 * player's actor, its aim markers and the camera.
 *
 * The same code as Champion mode's ApplyChampionAimInput with stroke play's own
 * constants.
 *
 * NonMatching: a first cut; the control flow and every call follow
 * retail, the scheduling around the stick reads does not yet.
 */
void ApplyStrokePlayAimInput(void *ctx_, SceneView *view, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    f32 pitchDelta = kStateFieldC150Zero;
    f32 turnDelta = pitchDelta;
    f32 powerDelta = turnDelta;
    BOOL changed = FALSE;
    u32 held = pad->held;
    u32 buttons = held & 0xFF0FFFFF;
    Vec stick;
    f32 tilt;

    view->unk2F1 &= ~2;

    switch (((PlayerRecord *) (ctx + ctx[0xE] * 0xA0))->controlScheme) {
    case 0:
        if (buttons & 0x40) {
            if (held & 0x100000) {
                buttons |= 8;
            }
            if (held & 0x200000) {
                buttons |= 4;
            }
            if (held & 0x400000) {
                buttons |= 1;
            }
            if (held & 0x800000) {
                buttons |= 2;
            }
            stick.x = kStateFieldC150Zero;
            stick.y = kStateFieldC150Zero;
            stick.z = kStateFieldC150Zero;
        } else {
            stick.y = pitchDelta;
            stick.x = (f32) pad->prevStickX / lbl_8029E8D0;
            stick.z = (f32) pad->prevStickY / lbl_8029E8D0;
        }
        break;
    case 1:
        if (buttons & 0x20) {
            if (held & 0x10000) {
                buttons |= 8;
            }
            if (held & 0x20000) {
                buttons |= 4;
            }
            if (held & 0x40000) {
                buttons |= 1;
            }
            if (held & 0x80000) {
                buttons |= 2;
            }
            stick.x = kStateFieldC150Zero;
            stick.y = kStateFieldC150Zero;
            stick.z = kStateFieldC150Zero;
        } else {
            stick.y = pitchDelta;
            stick.x = (f32) pad->prevSubstickX / lbl_8029E8D0;
            stick.z = (f32) pad->prevSubstickY / lbl_8029E8D0;
        }
        break;
    case 2:
        stick.y = pitchDelta;
        stick.x = (f32) pad->prevStickX / lbl_8029E8D0;
        stick.z = (f32) pad->prevStickY / lbl_8029E8D0;
        break;
    }

    tilt = ComputeDistance3D(&stick.x);
    if (tilt > kStateFieldC150Zero) {
        ShotParams *shot = (ShotParams *) (ctx + 0x300);
        f32 rate;
        f32 power;
        f32 maxPower;
        f32 newPower;

        if (*(f32 *) (ctx + 0x388) < lbl_8029E8B4) {
            *(f32 *) (ctx + 0x388) = lbl_8029E8A4 * (lbl_8029E8D4 * tilt * dt) + *(f32 *) (ctx + 0x388);
            if (*(f32 *) (ctx + 0x388) > lbl_8029E8B4) {
                *(f32 *) (ctx + 0x388) = lbl_8029E8B4;
            }
        }
        rate = *(f32 *) (ctx + 0x388) * dt;
        power = shot->power;
        maxPower = shot->maxPower;
        newPower = lbl_8029E8A4 * (lbl_8029E8B8 * (rate * stick.z)) + power;
        if (newPower >= maxPower) {
            if (power <= maxPower) {
                shot->power = maxPower;
                powerDelta = kStateFieldC150Zero;
            } else if (newPower >= power) {
                powerDelta = kStateFieldC150Zero;
            } else {
                powerDelta = newPower - power;
            }
        } else if (newPower < lbl_8029E8B4) {
            powerDelta = lbl_8029E8B4 - power;
        } else {
            powerDelta = newPower - power;
        }
        turnDelta = lbl_8029E8A4 * (lbl_8029E8D8 * (rate * stick.x) * lbl_8029E8DC);
        if (fabsf(powerDelta) > kFloatEpsilon || fabsf(turnDelta) > kFloatEpsilon) {
            changed = TRUE;
        }
    } else {
        *(f32 *) (ctx + 0x388) = kStateFieldC150Zero;
    }

    if (buttons & 0xC) {
        f32 delta = kStateFieldC150Zero;

        if (buttons & 8) {
            delta = -((lbl_8029E8A4 * (lbl_8029E8E0 * dt)) - delta);
        }
        if (buttons & 4) {
            delta += lbl_8029E8A4 * (lbl_8029E8E0 * dt);
        }
        if (kStateFieldC150Zero != delta) {
            f32 pitch;

            pitchDelta = delta;
            pitch = delta + ((ShotParams *) (ctx + 0x300))->pitch;
            if (pitch < lbl_8029E8C8 || pitch > lbl_8029E8E4) {
                pitchDelta = kStateFieldC150Zero;
            }
            if (fabsf(pitchDelta) > kFloatEpsilon) {
                changed = TRUE;
            }
        }
        if (buttons & 8) {
            if (!(*(u32 *) (ctx + 8) & 1)) {
                *(u32 *) (ctx + 8) |= 1;
                PlayUISound(0x12B);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~1;
        }
        if (buttons & 4) {
            if (!(*(u32 *) (ctx + 8) & 2)) {
                *(u32 *) (ctx + 8) |= 2;
                PlayUISound(0x12B);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~2;
        }
    } else {
        *(u32 *) (ctx + 8) &= ~3;
    }

    if (buttons & 3) {
        f32 delta = kStateFieldC150Zero;

        if (buttons & 1) {
            delta = -((lbl_8029E8E8 * dt) - delta);
        }
        if (buttons & 2) {
            delta += lbl_8029E8E8 * dt;
        }
        if (kStateFieldC150Zero != delta) {
            f32 limit = ((PlayerRecord *) (ctx + ctx[0xE] * 0xA0))->field0x3C;
            s32 pendingEvent;
            f32 curve;
            f32 newCurve;

            if (*(u32 *) ((u8 *) g_levelData + 4) & 0x08000000) {
                pendingEvent = -1;
            } else {
                pendingEvent = *(s32 *) ((u8 *) g_levelData + 0x29C);
            }
            if (pendingEvent == 5) {
                limit = lbl_8029E8EC;
            }
            curve = *(f32 *) (ctx + 0x38C);
            newCurve = curve + delta;
            if (newCurve > limit) {
                newCurve = limit;
            } else if (newCurve < -limit) {
                newCurve = -limit;
            }
            if (newCurve != curve) {
                *(f32 *) (ctx + 0x38C) = newCurve;
                changed = TRUE;
            }
        }
        if (buttons & 1) {
            if (!(*(u32 *) (ctx + 8) & 4)) {
                *(u32 *) (ctx + 8) |= 4;
                PlayUISound(0x12C);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~4;
        }
        if (buttons & 2) {
            if (!(*(u32 *) (ctx + 8) & 8)) {
                *(u32 *) (ctx + 8) |= 8;
                PlayUISound(0x12C);
            }
        } else {
            *(u32 *) (ctx + 8) &= ~8;
        }
    } else {
        *(u32 *) (ctx + 8) &= ~0xC;
    }

    if (changed) {
        ShotParams trial = *(ShotParams *) (ctx + 0x300);
        AlignedMtx44 turn;

        trial.pitch += pitchDelta;
        trial.power += powerDelta;
        if (kStateFieldC150Zero != turnDelta) {
            AxisAngleToMtx44(turn.m, &g_unitAxes[1], turnDelta);
            RotatePoint(&trial.direction, &trial.direction, turn.m);
            NormalizeVec3(&trial.direction);
        }
        if (fn_80040FEC(&trial, trial.path, 1) != 0) {
            *(ShotParams *) (ctx + 0x300) = trial;
            fn_8003ED64(ctx + 0x300);
            if (fabsf(turnDelta) > kFloatEpsilon) {
                u8 *rec = ctx + ctx[0xE] * 0xA0 + 0x14;
                Actor *actor = *(Actor **) (rec + 0x10);

                actor->rot[2] = trial.direction;
                CrossVec(&actor->rot[1], &actor->rot[2], &actor->rot[0]);
                NormalizeVec3(&actor->rot[0]);
                CrossVec(&actor->rot[2], &actor->rot[0], &actor->rot[1]);
                NormalizeVec3(&actor->rot[1]);
                if (!(*(u32 *) (ctx + 4) & 1)) {
                    PlaceAimTurnChildActors(rec, actor, *(void **) (rec + 0x14));
                } else {
                    PlaceAimTurnChildActors(rec, actor, NULL);
                }

                /* Keep the camera's point on the aim line: same distance
                 * from the actor, same height. */
                switch (view->status) {
                case 2:
                    break;
                case 3: {
                    f32 height = view->unk350.y;
                    Vec away;
                    f32 dist;

                    view->unk350.y = actor->pos.y;
                    SubVec(&away, &view->unk350, &actor->pos);
                    dist = -ComputeDistance3D(&away.x);
                    ScaleAddVec(&view->unk350, &actor->rot[2], dist, &actor->pos);
                    view->unk350.y = height;
                    break;
                }
                case 1: {
                    Vec away;
                    f32 dist;

                    SubVec(&away, &view->camera.eye, &actor->pos);
                    dist = -ComputeDistance3D(&away.x);
                    ScaleAddVec(&view->eyeGoal, &actor->rot[2], dist, &actor->pos);
                    view->eyeGoal.y = view->camera.eye.y;
                    view->unk2F1 |= 2;
                    break;
                }
                }
            }
            if (view->status == 3) {
                fn_800BD73C(view, ctx + 0x300, 1);
                fn_800BD6A8(view, ctx + 0x300);
            }
        }
    }
}
