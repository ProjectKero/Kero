#include <stddef.h>
#include "game/BubblePostExtraData.h"
#include "game/ActorCode.h"
#include "game/DispatchActorHit.h"
#include "game/BubblePost.h"
#include "game/Actor.h"
#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/KeroVM.h"
#include "game/SoundPlayback.h"
#include <dolphin/mtx.h>
#include "game/ActorEvent.h"
#include "game/SfxIds.h"

/**
 * @note Address: 0x800869F8
 * @note Size: 0x2C
 *
 * Empties g_bubblePosts and clears its toggle.
 */
void ClearBubblePosts(void) {
    g_bubblePosts.count = 0;
    g_bubblePosts.actors[0] = NULL;
    g_bubblePosts.actors[1] = NULL;
    g_bubblePosts.actors[2] = NULL;
    g_bubblePosts.actors[3] = NULL;
    g_bubblePosts.actors[4] = NULL;
    g_bubblePosts.toggle = 0;
}

/**
 * @note Address: 0x8008699C
 * @note Size: 0x5C
 *
 * Makes `actor` a Bubble Post (ACTOR_CODE_BUBBLE_POST) and registers it in g_bubblePosts.
 * It starts in BUBBLE_POST_STATE_REARM, so its first tick arms it.
 */
void InitBubblePost(Actor *actor) {
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_BUBBLE_POST);
    ((BubblePostExtraData *) actor->extraData)->state = BUBBLE_POST_STATE_REARM;
    g_bubblePosts.actors[g_bubblePosts.count++] = actor;
}

BubblePostList g_bubblePosts;

/**
 * @note Address: 0x8008681C
 * @note Size: 0x180
 *
 * Tick of a Bubble Post. BUBBLE_POST_STATE_HIT runs BUBBLE_POST_EVENT_HIT (the script swings the camera
 * to the frog and recolours it), flips the posts' shared toggle and runs
 * BUBBLE_POST_EVENT_TOGGLED_ON when it is now set (the script brings back every post's bubble)
 * or BUBBLE_POST_EVENT_TOGGLED_OFF when it is clear (hides them all). BUBBLE_POST_STATE_COOLDOWN keeps the post
 * non-solid for 1.5 seconds, then runs BUBBLE_POST_EVENT_REARMED (camera back) and makes it
 * solid again; BUBBLE_POST_STATE_REARM re-arms it.
 */
void TickBubblePost(Scene *scene, Actor *actor) {
    BubblePostExtraData *extra = actor->extraData;
    u8 state = extra->state;

    switch (state) {
    case BUBBLE_POST_STATE_HIT: {
        u8 toggle;

        StartActorEvent(actor, BUBBLE_POST_EVENT_HIT);

        g_bubblePosts.toggle = (g_bubblePosts.toggle + 1);
        toggle = g_bubblePosts.toggle & 1;
        g_bubblePosts.toggle = toggle;

        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            if (toggle != 0) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_VALUE_FROM_PTR(actor), BUBBLE_POST_EVENT_TOGGLED_ON);
            } else {
                StartKeroEvent(g_scene->vm, actor->eventIndex, KERO_VALUE_FROM_PTR(actor), BUBBLE_POST_EVENT_TOGGLED_OFF);
            }
        }

        extra->timer = 0.0f;
        extra->state = BUBBLE_POST_STATE_COOLDOWN;
        break;
    }
    case BUBBLE_POST_STATE_COOLDOWN: {
        actor->flags &= ~ACTOR_FLAG_SOLID;
        extra->timer += ((Scene *) scene)->frameDt;

        if (extra->timer >= 1.5f) {
            u32 flags;

            StartActorEvent(actor, BUBBLE_POST_EVENT_REARMED);
            flags = actor->flags;
            actor->flags = flags | ACTOR_FLAG_SOLID;
            extra->timer = 0.0f;
            extra->mover = NULL;
            extra->state = BUBBLE_POST_STATE_REARM;
        }
        break;
    }
    case BUBBLE_POST_STATE_REARM:
        extra->state = BUBBLE_POST_STATE_IDLE;
        break;
    case BUBBLE_POST_STATE_IDLE:
    default:
        break;
    }
}

/**
 * @note Address: 0x800867B0
 * @note Size: 0x6C
 *
 * Hit handler of a Bubble Post: unless a round is ending (level flags 0x820)
 * or the post is busy, notes the mover, plays SFX_BUBBLE_POST_HIT at it and starts
 * the post's sequence (BUBBLE_POST_STATE_HIT). Returns whether it was triggered.
 */
s32 HitBubblePost(Actor *target, Actor *mover, Vec *moverPos) {
    BubblePostExtraData *extra = target->extraData;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (extra->state == BUBBLE_POST_STATE_IDLE) {
        extra->mover = mover;
        extra->state = BUBBLE_POST_STATE_HIT;
        PlaySfxAtPositionB(SFX_BUBBLE_POST_HIT, &mover->pos, 40.0f);
        return 1;
    }
    return 0;
}
