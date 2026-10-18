#include <stddef.h>
#include "game/BubblePostExtraData.h"
#include "game/ActorCode.h"
#include "game/InitBubblePost.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/BubblePost.h"
#include "game/Actor.h"
#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/KeroVM.h"
#include "game/SfxEmitters.h"
#include "dolphin/mtx.h"

/**
 * @note Address: 0x800869F8
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Empties g_bubblePosts and clears its toggle, in retail's store order.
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
 * @note Match: 100%
 *
 * Makes `actor` a Bubble Post (code 0x35) and registers it in g_bubblePosts.
 * It starts in state 3, so its first tick arms it.
 */
void InitBubblePost(Actor *actor) {
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_BUBBLE_POST);
    ((BubblePostExtraData *) actor->extraData)->state = 3;
    g_bubblePosts.actors[g_bubblePosts.count++] = actor;
}

BubblePostList g_bubblePosts;

/**
 * @note Address: 0x8008681C
 * @note Size: 0x180
 * @note Match: 100%
 *
 * Tick of a Bubble Post. State 1 runs event 0 (the script swings the camera
 * to the frog and recolours it), flips the posts' shared toggle and runs
 * event 1 when it is now set (the script brings back every post's bubble)
 * or event 2 when it is clear (hides them all). State 2 keeps the post
 * non-solid for 1.5 seconds, then runs event 3 (camera back) and makes it
 * solid again; state 3 re-arms it.
 *
 * The `case 0:` falling into `default` keeps retail's compare order, and
 * the state 2 stores are in retail's order.
 */
void TickBubblePost(void *scene, Actor *actor) {
    BubblePostExtraData *extra = actor->extraData;
    u8 state = extra->state;

    switch (state) {
    case 1: {
        u8 toggle;

        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 0);
        }

        g_bubblePosts.toggle = (g_bubblePosts.toggle + 1);
        toggle = g_bubblePosts.toggle & 1;
        g_bubblePosts.toggle = toggle;

        if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
            if (toggle != 0) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 1);
            } else {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 2);
            }
        }

        extra->timer = 0.0f;
        extra->state = 2;
        break;
    }
    case 2: {
        actor->flags &= ~ACTOR_FLAG_SOLID;
        extra->timer += ((Scene *) scene)->frameDt;

        if (extra->timer >= 1.5f) {
            u32 flags;

            if (actor->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, actor->eventIndex, actor, 3);
            }
            flags = actor->flags;
            actor->flags = flags | 4;
            extra->timer = 0.0f;
            extra->mover = NULL;
            extra->state = 3;
        }
        break;
    }
    case 3:
        extra->state = 0;
        break;
    case 0:
    default:
        break;
    }
}

/**
 * @note Address: 0x800867B0
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Hit handler of a Bubble Post: unless a round is ending (level flags 0x820)
 * or the post is busy, notes the mover, plays sound 0xD8 at it and starts
 * the post's sequence (state 1). Returns whether it was triggered.
 */
s32 HitBubblePost(Actor *target, Actor *mover, Vec *moverPos) {
    BubblePostExtraData *extra = target->extraData;

    if (g_levelData->flags & LEVEL_FLAGS_ROUND_ENDING) {
        return 0;
    }
    if (extra->state == 0) {
        extra->mover = mover;
        extra->state = 1;
        PlaySfxAtPositionB(0xd8, &mover->pos, 40.0f);
        return 1;
    }
    return 0;
}
