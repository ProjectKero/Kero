#ifndef GAME_BUBBLEPOST_H
#define GAME_BUBBLEPOST_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"

struct Scene;

s32 HitBubblePost(Actor *target, Actor *mover, Vec *moverPos);
void TickBubblePost(struct Scene *scene, Actor *actor);

/* The Bubble Posts, registered by InitBubblePost, and the switch they share:
 * each hit flips `toggle`, and the script shows or hides every post's bubble
 * to match. The list has room for five posts but space2 registers 40, so
 * the extra pointers run on into g_switchList (space2 has no Switches, and
 * only `toggle` is read back). */
typedef struct BubblePostList {
    u8 toggle;        /* 0x00 */
    u8 count;         /* 0x01 */
    Actor *actors[5]; /* 0x04 */
} BubblePostList;

extern BubblePostList g_bubblePosts;

void InitBubblePost(Actor *actor);
void ClearBubblePosts(void);

#endif
