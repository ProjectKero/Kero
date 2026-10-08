#include <dolphin/types.h>
#include "game/BubblePostExtraData.h"
#include "game/ActorCode.h"
#include "game/InitBubblePost.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ClearBubblePosts.h"

/**
 * @note Address: 0x8008699C
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Makes `actor` a Bubble Post (code 0x35) and registers it in g_bubblePosts.
 * It starts in state 3, so its first tick arms it.
 */
void InitBubblePost(Actor *actor) {
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_BUBBLE_POST);
    ((BubblePostExtraData *) actor->extraData)->state = 3;
    g_bubblePosts.actors[g_bubblePosts.count++] = actor;
}

/**
 * @note Address: 0x800869F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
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
