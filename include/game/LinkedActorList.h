#ifndef GAME_LINKEDACTORLIST_H
#define GAME_LINKEDACTORLIST_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The actors InitActorCode37Link links in pairs (each pair's two actors draw with
 * BindLinkedFirstTexture and BindLinkedSecondTexture, which bind the texture of the current mode). */
typedef struct LinkedActorList {
    s16 count;         /* +0x00: actors[] entries in use */
    u8 mode;           /* +0x02: 0 or 1, picks the texture of each callback */
    u8 pad03[5];
    Actor *actors[32]; /* +0x08: the second actor of each pair */
    u16 firstTex[2];   /* +0x88: BindLinkedFirstTexture binds [0] in mode 1, [1] in mode 0 */
    u16 secondTex[2];  /* +0x8C: BindLinkedSecondTexture binds [0] in mode 1, [1] in mode 0 */
    u8 pad90[0xA8 - 0x90];
} LinkedActorList;

extern LinkedActorList g_linkedActorList;

#endif
