#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CurveKey.h"
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/PsVec.h"
#include "game/BuildRotationMatrices.h"
#include "game/ResolveRelOffsetEntry.h"
#include "game/SetupAimTrailMarker.h"
#include "game/SharedConstants.h"
#include "game/sweep_data/fn_80094BFC.h"

extern u8 lbl_8016E7A4[4][3];
extern const f32 lbl_8029E9DC;
extern const f32 lbl_8029E9E0;
extern const f32 lbl_8029E9E4;
extern const f32 lbl_8029E9EC;

/**
 * @note Address: 0x80094BFC
 * @note Size: 0x318
 * @note Match: 88.10% (fuzzy)
 *
 * Attract mode's twin of UpdateChampionResultsTransitionPhase: aims the
 * camera at the landed throw, waits, then plays the camera curve picked by
 * the course's kind/sub-kind (lbl_8016E7A4) before handing control back.
 * Any player holding a button in 0xF00 skips straight to the end.
 */
s32 UpdateAttractModeTransitionPhase(void *ctx_, f32 dt) {
    void *actor = g_scene->activeView;
    u32 mask = 0;
    u8 *ctx = (u8 *) ctx_;
    s32 count = ctx[0xC];
    u8 *player = ctx;

    for (; count > 0; count--) {
        s8 slot = *(s8 *) (player + 0x91);
        if (slot != -1) {
            mask |= (*(PadSlot **) (ctx + 0x2BC + slot * 4))->held;
        }
        player += 0xA0;
    }

    switch (ctx[2]) {
    case 0: {
        Vec dir;

        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SubVec(&dir, (Vec *) (ctx + 0x2DC), (Vec *) (ctx + 0x2D0));
        SetupAimTrailMarker(actor, ctx + 0x2D0, &dir, lbl_8029E9E0);
        ctx[0x778] = 0xA;
        ctx[2] = 1;
        break;
    }

    case 1:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) > lbl_8029E9E4) {
            void **table = *(void ***) (ctx + 0x85F8);

            if (table != NULL) {
                void *entry = table[lbl_8016E7A4[ctx[0x2CE]][ctx[0x2CF]]];

                *(s32 **) (ctx + 0x85FC) = (s32 *) ResolveRelOffsetEntry((s32) g_scene->eventRecords, (s32) entry);
                ctx[2] = 2;
            } else {
                ctx[2] = 3;
            }
            *(f32 *) (ctx + 0x70C) = kRoundDataField0x3CZero;
        }
        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;

    case 2: {
        s32 *table = *(s32 **) (ctx + 0x85FC);
        CurveChannel channel;
        f32 out[6];
        Mtx44 mtx;
        f32 scaledTimer;

        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        scaledTimer = lbl_8029E9DC * *(f32 *) (ctx + 0x70C);

        /* table: a word count (11 words per key), then the keys */
        channel.keys = (CurveKey *) (table + 1);
        channel.keyCount = (u32) (s16) *table / 11;
        channel.lastFrame = channel.keys[channel.keyCount - 1].frame;

        EvaluateCurveChannel(&channel, 6, out, scaledTimer);

        *(f32 *) ((u8 *) actor + 0x0) = out[0];
        *(f32 *) ((u8 *) actor + 0x4) = out[1];
        *(f32 *) ((u8 *) actor + 0x8) = out[2];

        fn_801421E8(mtx, out[3], out[4], out[5]);

        *(u32 *) ((u8 *) actor + 0xC) = *(u32 *) &mtx[0][0];
        *(u32 *) ((u8 *) actor + 0x10) = *(u32 *) &mtx[0][1];
        *(u32 *) ((u8 *) actor + 0x14) = *(u32 *) &mtx[0][2];
        *(u32 *) ((u8 *) actor + 0x18) = *(u32 *) &mtx[1][0];
        *(u32 *) ((u8 *) actor + 0x1C) = *(u32 *) &mtx[1][1];
        *(u32 *) ((u8 *) actor + 0x20) = *(u32 *) &mtx[1][2];
        *(u32 *) ((u8 *) actor + 0x24) = *(u32 *) &mtx[2][0];
        *(u32 *) ((u8 *) actor + 0x28) = *(u32 *) &mtx[2][1];
        *(u32 *) ((u8 *) actor + 0x2C) = *(u32 *) &mtx[2][2];

        if ((s32) scaledTimer > channel.lastFrame) {
            *(f32 *) (ctx + 0x70C) = kRoundDataField0x3CZero;
            ctx[2] = 3;
        }
        if (mask & 0xF00) {
            ctx[2] = 4;
        }
        break;
    }

    case 3:
        *(f32 *) (ctx + 0x70C) = *(f32 *) (ctx + 0x70C) + dt;
        if (*(f32 *) (ctx + 0x70C) >= lbl_8029E9EC || (mask & 0xF00)) {
            ctx[2] = 4;
        }
        break;

    case 4:
        ctx[0x778] = 6;
        *(f32 *) (ctx + 0x8604) = kRoundDataField0x3CZero;
        return 0;
    }

    return -1;
}
