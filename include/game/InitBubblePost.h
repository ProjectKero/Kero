#ifndef GAME_INITBUBBLEPOST_H
#define GAME_INITBUBBLEPOST_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The Bubble Posts, registered by InitBubblePost, and the switch they share:
 * each hit flips `toggle`, and the script shows or hides every post's bubble
 * to match. Retail keeps room for five posts but space2 registers 40, so
 * the extra pointers run on into g_switchList (space2 has no Switches, and
 * only `toggle` is read back). */
typedef struct BubblePostList {
    u8 toggle;        /* 0x00 */
    u8 count;         /* 0x01 */
    u8 pad02[2];
    Actor *actors[5]; /* 0x04 */
} BubblePostList;

extern BubblePostList g_bubblePosts;
void InitBubblePost(Actor *actor);
void ClearBubblePosts(void);

#endif
