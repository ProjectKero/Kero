#ifndef GAME_BUBBLEPOST_H
#define GAME_BUBBLEPOST_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/InitBubblePost.h"

s32 HitBubblePost(Actor *target, Actor *mover, Vec *moverPos);
void TickBubblePost(void *scene, Actor *actor);

extern BubblePostList g_bubblePosts;

#endif
