#include <dolphin/types.h>
#include "game/InitBubblePost.h"
#include "game/BubblePost.h"
#include "game/Actor.h"
#include "game/BubblePostExtraData.h"
#include "game/Scene.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/KeroVM.h"
#include "game/SfxEmitters.h"

BubblePostList g_bubblePosts;

/**
 * @note Address: 0x8008681C
 * @note Size: 0x180
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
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
void TickBubblePost(void *a, Actor *self) {
    BubblePostExtraData *extra = self->extraData;
    u8 state = extra->state;

    switch (state) {
    case 1: {
        u8 toggle;

        if (self->flags & ACTOR_FLAG_HAS_EVENT) {
            StartKeroEvent(g_scene->vm, self->eventIndex, self, 0);
        }

        g_bubblePosts.toggle = (u8) (g_bubblePosts.toggle + 1);
        toggle = g_bubblePosts.toggle & 1;
        g_bubblePosts.toggle = toggle;

        if (self->flags & ACTOR_FLAG_HAS_EVENT) {
            if (toggle != 0) {
                StartKeroEvent(g_scene->vm, self->eventIndex, self, 1);
            } else {
                StartKeroEvent(g_scene->vm, self->eventIndex, self, 2);
            }
        }

        extra->timer = 0.0f;
        extra->state = 2;
        break;
    }
    case 2: {
        self->flags &= ~ACTOR_FLAG_SOLID;
        extra->timer += ((Scene *) a)->frameDt;

        if (extra->timer >= 1.5f) {
            u32 flags;

            if (self->flags & ACTOR_FLAG_HAS_EVENT) {
                StartKeroEvent(g_scene->vm, self->eventIndex, self, 3);
            }
            flags = self->flags;
            self->flags = flags | 4;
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Hit handler of a Bubble Post: unless a round is ending (level flags 0x820)
 * or the post is busy, notes the mover, plays sound 0xD8 at it and starts
 * the post's sequence (state 1). Returns whether it was triggered.
 */
s32 HitBubblePost(Actor *target, Actor *mover, Vec *moverPos) {
    BubblePostExtraData *extra = target->extraData;

    if (g_levelData->flags & 0x820) {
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
