#include <dolphin/types.h>
#include "game/CharacterSelectState.h"
#include "game/GameState.h"
#include "game/Scene.h"
#include <dolphin/pad.h>
#include "game/WorldHubState.h"
#include "game/GameSystem.h"
#include "game/MTRandom.h"
#include "game/fn_80134D70.h"
#include "game/MTRandomFloat.h"
#include "game/RenderSlotPose.h"
#include "game/SteerActorWithStick.h"

extern s32 g_gameStateFlags;

/* All 9 pooled float constants below are confirmed via a direct read of
 * their real .sdata2 bytes (build/GKREB2/asm/auto_09_8029C8A0_sdata2.s). */
extern const f32 lbl_8029D380; /* 1.5 - max normalized "distance" (see NormalizeVec3's own homogeneous +1 quirk) a candidate planet may be from the reference actor before its facing dot product is even tested */
extern const f32 lbl_8029D384; /* 1.0 */
extern const f32 lbl_8029D390; /* 0.0 */
extern const f32 lbl_8029D398; /* 0.8660254 (cos 30 degrees) - minimum facing-dot-product to count as "pointed at" */
extern const f32 lbl_8029D3B4; /* 15.0 */
extern const f32 lbl_8029D3B8; /* 5.0 */
extern const f32 lbl_8029D3E0; /* 2.5 */
extern const f32 lbl_8029D3E4; /* 20.0 */
extern const f32 lbl_8029D3E8; /* 10.0 */
extern const f32 lbl_8029D3EC; /* 7.5 */

#include "game/Vec3NormalizeH.h"
#include "game/SaveSlotState.h"
#include "game/RenderSlotExtraData.h"
#include <stdlib.h>
#include "game/PsVec.h"
#include "game/SelectScreenState.h"
#include "game/CollisionNode.h"

/**
 * @note Address: 0x800467F4
 * @note Size: 0x298
 *
 * Steers the hub player with the stick (SteerActorWithStick) and runs
 * its idle timer. The stick counts past a deadzone of 4 per axis. `state`
 * is passed but unused.
 *
 * With the stick or any button in use: phase 0 moves to 1 once the stick
 * is past the deadzone, at normal animation speed; phase 4 (the idle
 * pose) ends the pose, or once it has ended goes back to 0; phase 5 waits
 * for the pose's closing animation. Phases 4 and 5 ignore the stick and
 * play at speed 2.5. The timer restarts.
 *
 * Idle: phase 0 waits `threshold`, then starts the idle pose
 * (fn_800482D4 pose 1, phase 4) for 10-15 seconds; phase 4 then closes
 * it (phase 5). Phases 1 and 5 wait until the player is back in pose 0
 * playing animation 0, then re-arm a 7.5-22.5 second wait.
 */
void UpdateCourseSelectPickerHighlight(WorldHubState *state, WorldHubIdleTimer *player, SceneView *view, PadSlot *pad,
                                       f32 dt) {
    s32 stickX;
    s32 stickY;
    RenderSlotExtraData *extra = player->actor->extraData;

    if ((stickX = abs(pad->prevStickX) - 4) < 0) {
        stickX = 0;
    }
    if ((stickY = abs(pad->prevStickY) - 4) < 0) {
        stickY = 0;
    }
    if (stickX > 0 || stickY > 0) {
        if (pad->prevStickX < 0) {
            stickX = -stickX;
        }
        if (pad->prevStickY < 0) {
            stickY = -stickY;
        }
    } else {
        stickY = 0;
        stickX = 0;
    }

    if (stickX > 0 || stickY > 0 || pad->held != 0) {
        switch (player->phase) {
        case 0:
            if (stickX > 0 || stickY > 0) {
                player->phase = 1;
            }
            extra->animSpeed = lbl_8029D384;
            break;
        case 1:
            break;
        case 4:
            if (extra->pose == 0) {
                player->phase = 0;
            } else {
                fn_800482D4(player->actor, 0);
                extra->animSpeed = lbl_8029D3E0;
            }
            stickY = 0;
            stickX = 0;
            break;
        case 5:
            stickY = 0;
            stickX = 0;
            extra->animSpeed = lbl_8029D3E0;
            break;
        }
        player->timer = lbl_8029D390;
    } else {
        switch (player->phase) {
        case 0:
            player->timer += dt;
            if (player->timer >= player->threshold) {
                player->phase = 4;
                fn_800482D4(player->actor, 1);
                player->timer = lbl_8029D390;
                player->threshold = (lbl_8029D3E8 * MTRandomFloat()) + lbl_8029D3B8;
            }
            break;
        case 4:
            player->timer += dt;
            if (player->timer >= player->threshold) {
                fn_800482D4(player->actor, 0);
                player->phase = 5;
                break;
            }
            /* fallthrough */
        case 5:
        case 1:
            if (extra->pose == 0 && extra->animIndex == 0) {
                player->timer = lbl_8029D390;
                player->threshold = (lbl_8029D3B4 * MTRandomFloat()) + lbl_8029D3EC;
                player->phase = 0;
                extra->animSpeed = lbl_8029D384;
            }
            break;
        }
    }

    SteerActorWithStick((CollisionNode *) player->actor, stickX, stickY, view);
}

/* The model (other than the player) the player is pointing at: within
 * 1.5 on the ground and within 30 degrees of the player's facing. */
static inline CollisionNode *FindPointedModel(CollisionNode *player) {
    s32 i;

    for (i = 0; i < g_selectScreenState.courseSelect->modelCount; i++) {
        CollisionNode *model = g_selectScreenState.courseSelect->models[i];
        Vec toModel;

        if (model != NULL && model != player && !(model->flags & 0x20000000)) {
            SubVecXZ(&toModel, &model->pos, &player->pos);
            if (NormalizeVec3(&toModel) <= lbl_8029D380 && DotVec(&toModel, &player->basisRow2) > lbl_8029D398) {
                return model;
            }
        }
    }
    return NULL;
}

/**
 * @note Address: 0x800464E8
 * @note Size: 0x30C
 *
 * World hub phase 0, walking around. The first frame sets up the three
 * idle timers (player: models[0], spare: models[1], posed: models[2]).
 *
 * While event 0x4D4 runs, the player only stands (a centred stick).
 * With a Bottle Cap, unlock or clip notice pending (and no transition),
 * returns phase 11 to show it.
 *
 * Otherwise the player walks and idles (UpdateCourseSelectPickerHighlight)
 * and the posed character plays a random idle pose (6-9) every 10-20
 * seconds. A starts the event of the model the player points at, and
 * ends both characters' idle poses.
 *
 * NonMatching: register numbering, and 10.0 stays in a saved register
 * across MTRandomFloat where retail reloads it (a hub TU literal, an
 * extern here).
 */
s32 UpdateCourseSelectIdle(WorldHubState *state, PadSlot *pad, f32 dt) {
    Scene *scene = g_scene;
    SceneView *view;
    RenderSlotExtraData *pose;

    if (state->phaseEntered == 0) {
        state->posed.timer = lbl_8029D390;
        state->spare.timer = lbl_8029D390;
        state->player.timer = lbl_8029D390;
        state->posed.phase = 0;
        state->spare.phase = 0;
        state->player.phase = 0;
        state->player.threshold = lbl_8029D3E4;
        state->posed.threshold = lbl_8029D3B4;
        state->spare.threshold = lbl_8029D3E8;
        state->player.actor = (Actor *) state->models[0];
        state->spare.actor = (Actor *) state->models[1];
        state->posed.actor = (Actor *) state->models[2];
        state->phaseEntered += 1;
    }

    view = scene->activeView;
    if (*(s32 *) ((u8 *) scene->eventRecords + 0x4D4) != 0) {
        SteerActorWithStick(state->models[0], 0, 0, view);
        return -1;
    }

    if (!(g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING) &&
        (g_currentSaveSlot->bottleCapNotice != 0 || g_currentSaveSlot->unlocksNotice != 0 ||
         g_currentSaveSlot->clipNotice != 0)) {
        return 0xB;
    }

    UpdateCourseSelectPickerHighlight(state, &state->player, view, pad, dt);

    pose = state->posed.actor->extraData;
    switch (state->posed.phase) {
    case 0:
        state->posed.timer += dt;
        if (state->posed.timer >= state->posed.threshold) {
            state->posed.phase = 2;
            SetRenderSlotPose(state->posed.actor, (MTRandomSmall() & 3) + 6);
        }
        break;
    case 1:
        break;
    case 2:
        if (pose->pose == 0 && pose->pendingAnim == -1) {
            state->posed.timer = lbl_8029D390;
            state->posed.threshold = (lbl_8029D3E8 * MTRandomFloat()) + lbl_8029D3E8;
            state->posed.phase = 0;
            pose->pendingAnim = 0;
        }
        break;
    }

    if (pad->trg & PAD_BUTTON_A) {
        CollisionNode *pointed = FindPointedModel((CollisionNode *) state->player.actor);

        if (pointed != NULL && (pointed->flags & COLLISION_NODE_FLAG_HAS_EVENT)) {
            fn_80134D70((s32) g_scene->eventRecords, pointed->eventIndex, NULL, 0);
        }
        if (state->player.phase != 0) {
            fn_800482D4(state->player.actor, 0);
            state->player.timer = lbl_8029D390;
        }
        if (state->posed.phase != 0) {
            SetRenderSlotPose(state->posed.actor, 0);
            state->posed.timer = lbl_8029D390;
        }
    }

    return -1;
}
