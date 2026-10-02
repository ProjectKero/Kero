#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/GameState.h"
#include "game/SharedConstants.h"
#include "game/ActivateSceneView.h"
#include "game/IndexedElementArray.h"
#include "game/InitAspectRatioStructAndPlaySound.h"
#include "game/MTRandomFloat.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/StateByte8029C142Cluster.h"
#include "game/sweep/fn_80010130.h"
#include "game/UpdateStrokePlayPowerPhase.h"


/**
 * @note Address: 0x80091E3C
 * @note Size: 0x1C4
 * @note Match: 100% (fuzzy)
 *
 * `lbl_8016E4BC[2]`, stroke play's POWER phase: the same state as
 * UpdateChampionPowerPhase and attract mode's UpdateAttractModePowerPhase. The first call
 * arms the oscillating power meter at `ctx->0x468` (see
 * InitAspectRatioStructAndPlaySound) and picks the random level the
 * steering-less path stops it at.
 *
 * With no pad the meter stops by itself once it passes the level for the
 * current throw kind (`g_strokePlayThrowKind`), which is a little under 1.0 for most
 * kinds, and the phase ends with 3. With a pad it ends with 1 on the cancel
 * bit and with 3 on the confirm bit, which freezes the meter and records its
 * value in `lbl_8029C14C`; holding the 0x40 button while confirming snaps the
 * meter to the full 1.0 first. Pads whose player uses control scheme 2
 * confirm and cancel with the 0x40 and 0x20 buttons. Throw kind 6 has no
 * meter and leaves the phase running (-1).
 *
 * NonMatching only because the switch's jump table (jumptable_8016E58C) is
 * still part of sweep_data_8016C628.c's data, so the table reloc names differ.
 */
s32 UpdateStrokePlayPowerPhase(void *ctx_, PadSlot *pad) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *players = (PlayerRecord *) ctx_;

    if (ctx[2] == 0) {
        OrbitSceneViewCamera(ActivateSceneView(g_scene, 0), (Vec *) (ctx + 0x324), 0);
        *(s32 *) (ctx + 4) = (*(s32 *) (ctx + 4) & 0xBFFFFFFF) | 0x80000000;

        if (*(void **) (ctx + 0x378) != NULL) {
            FreeIndexedElementArray(*(void **) (ctx + 0x378));
            *(void **) (ctx + 0x378) = NULL;
        }

        *(f32 *) (ctx + 0x470) = players[ctx[0xE]].preset.params[1];
        InitAspectRatioStructAndPlaySound(ctx + 0x460, ctx + 0x300);
        *(f32 *) (ctx + 0x710) = (lbl_8029E904 * MTRandomFloat()) + lbl_8029E938;
        ctx[2] = (u8) (ctx[2] + 1);
    }

    if (g_strokePlayThrowKind != 6) {
        if (pad == NULL) {
            f32 target;

            switch (g_strokePlayThrowKind) {
            case 1:
                target = lbl_8029E93C;
                break;
            case 7:
                target = lbl_8029E8B4;
                break;
            case 21:
                target = lbl_8029E940;
                break;
            case 19:
                target = lbl_8029E8B4;
                break;
            case 20:
                target = lbl_8029E8B4;
                break;
            default:
                target = lbl_8029E944;
                break;
            }
            if (*(f32 *) (ctx + 0x468) > (target - lbl_8029E948)) {
                *(f32 *) (ctx + 0x468) = target;
                fn_80010130((s8 *) (ctx + 0x460));
                return 3;
            }
        } else {
            u32 mask = pad->trg;

            if (players[ctx[0xE]].controlScheme == 2) {
                if (mask & 0x40) {
                    mask |= 0x100;
                }
                if (mask & 0x20) {
                    mask |= 0x200;
                }
            }
            if (mask & 0x200) {
                return 1;
            }
            if (mask & 0x100) {
                fn_80010130((s8 *) (ctx + 0x460));
                if (pad->held & 0x40) {
                    *(f32 *) (ctx + 0x468) = lbl_8029E8B4;
                }
                lbl_8029C14C = *(f32 *) (ctx + 0x468);
                return 3;
            }
        }
    }

    return -1;
}
