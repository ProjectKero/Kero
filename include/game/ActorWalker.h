#ifndef GAME_ACTORWALKER_H
#define GAME_ACTORWALKER_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/RenderSlotExtraData.h"

void UpdateFollowerActor(Actor *actor, RenderSlotExtraData *extra, f32 dt);
void UpdateWalkerPose(Actor *actor, RenderSlotExtraData *extra, f32 delta);
void SetTargetIdAndFlag(Actor *ctx, s8 id);
void UpdateActorWalker(Actor *actor, RenderSlotExtraData *extra, f32 dt);

/* Whether the actor's current animation (3 to 6) has reached its model's
 * marker time; -1 for any other animation. */
s32 IsModelAnimPastMarker(Actor *actor);

/* Moves `actor` to `*pos`, adjusted against the level's collision; `pos`
 * (the actor's own pos, or where it wants to go) receives the result. */
void SettleYOnGround(Actor *actor, Vec *pos);

void SetRenderSlotMarker(Actor *actor, s16 markerSfx, s16 markerTime);
void SteerActorWithStick(Actor *node, s32 stickX, s32 stickY, SceneView *view);

/* The leader's flags an UpdateFollowerActor follower copies. */
#define FOLLOWER_COPIED_FLAGS                                                                       \
    (RENDER_SLOT_PIN_ROOT_HEIGHT | RENDER_SLOT_PIN_ROOT | RENDER_SLOT_CANCEL_ROOT_POSE | RENDER_SLOT_SKIP_CULL | \
     RENDER_SLOT_MIRRORED)

#endif
