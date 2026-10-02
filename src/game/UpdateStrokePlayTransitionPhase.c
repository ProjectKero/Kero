#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/CurveKey.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/GetCoursePlanetIndex.h"
#include "game/PsVec.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/BuildRotationMatrices.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetupAimTrailMarker.h"
#include "game/SharedConstants.h"
#include "game/UpdateStrokePlayTransitionPhase.h"

extern u8 lbl_8016E4E4[][3];

/**
 * @note Address: 0x8008FE64
 * @note Size: 0x36C
 *
 * `lbl_8016E4BC[9]`, stroke play's twin of attract mode's
 * UpdateAttractModeTransitionPhase: sets the background tint for the
 * course's planet, aims the camera at the landed throw, waits, then plays
 * the camera curve picked by the course's kind/sub-kind (lbl_8016E4E4)
 * before handing control back. Any player holding a button in 0xF00
 * skips straight to the end.
 *
 * NonMatching: register numbering only. Retail keeps `ctx` in r29, the
 * button mask in r30 and the view in r31; ours puts `ctx` in r31. Reordering
 * the locals' declarations does not move them (all 24 orders tried).
 */
s32 UpdateStrokePlayTransitionPhase(void *ctx_, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    LevelData *lv = (LevelData *) ctx_;
    s32 count = lv->playerCount;
    void *actor = g_scene->activeView;
    u32 mask = 0;
    u8 *player = ctx;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->held;
        }
        player += 0xA0;
    }

    switch (lv->phaseFrames) {
    case 0: {
        Vec dir;

        switch (GetCoursePlanetIndex()) {
        case 0:
            g_textClearColor = 0x1D8832FF;
            break;
        case 2:
            g_textClearColor = 0x9F9799FF;
            break;
        case 3:
            g_textClearColor = 0x2F4CB9FF;
            break;
        }
        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SubVec(&dir, (Vec *) (ctx + 0x2DC), (Vec *) (ctx + 0x2D0));
        SetupAimTrailMarker(actor, ctx + 0x2D0, &dir, lbl_8029E8A0);
        ctx[0x778] = 0xA;
        lv->phaseFrames = 1;
        break;
    }

    case 1:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) > lbl_8029E8A4) {
            void **table = *(void ***) (ctx + 0x85F8);

            if (table != NULL) {
                void *entry = table[lbl_8016E4E4[ctx[0x2CE]][ctx[0x2CF]]];

                *(s32 **) (ctx + 0x85FC) = (s32 *) ResolveRelOffsetEntry(g_scene->eventRecords, (s32) entry);
                lv->phaseFrames = 2;
            } else {
                lv->phaseFrames = 3;
            }
            *(f32 *) (ctx + 0x70C) = kStateFieldC150Zero;
        }
        if (mask & 0xF00) {
            lv->phaseFrames = 4;
        }
        break;

    case 2: {
        s32 *table = *(s32 **) (ctx + 0x85FC);
        CurveChannel channel;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;

        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        scaledTimer = lbl_8029E89C * *(f32 *) (ctx + 0x70C);

        /* table: a word count (11 words per key), then the keys */
        channel.keys = (CurveKey *) (table + 1);
        channel.keyCount = (u32) (s16) *table / 11;
        channel.lastFrame = channel.keys[channel.keyCount - 1].frame;

        EvaluateCurveChannel(&channel, 6, out, scaledTimer);

        *(f32 *) ((u8 *) actor + 0x0) = out[0];
        *(f32 *) ((u8 *) actor + 0x4) = out[1];
        *(f32 *) ((u8 *) actor + 0x8) = out[2];

        RotZXYToMtx44(mtx, out[3], out[4], out[5]);

        *(Vec *) ((u8 *) actor + 0xC) = *(Vec *) mtx[0];
        *(Vec *) ((u8 *) actor + 0x18) = *(Vec *) mtx[1];
        *(Vec *) ((u8 *) actor + 0x24) = *(Vec *) mtx[2];

        if ((s32) scaledTimer > channel.lastFrame) {
            *(f32 *) (ctx + 0x70C) = kStateFieldC150Zero;
            lv->phaseFrames = 3;
        }
        if (mask & 0xF00) {
            lv->phaseFrames = 4;
        }
        break;
    }

    case 3:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029E8AC || (mask & 0xF00)) {
            lv->phaseFrames = 4;
        }
        break;

    case 4:
        ctx[0x778] = 6;
        *(f32 *) (ctx + 0x8604) = kStateFieldC150Zero;
        return 0;
    }

    return -1;
}
