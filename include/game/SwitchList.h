#ifndef GAME_SWITCHLIST_H
#define GAME_SWITCHLIST_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The actors InitSwitch links in pairs (each pair's two actors draw with
 * BindSwitchFirstTexture and BindSwitchSecondTexture, which bind the texture of the current mode). */
typedef struct SwitchList {
    s16 count;         /* +0x00: actors[] entries in use */
    u8 mode;           /* +0x02: 0 or 1, picks the texture of each callback */
    u8 pad03[5];
    Actor *actors[32]; /* +0x08: the second actor of each pair */
    u16 firstTex[2];   /* +0x88: BindSwitchFirstTexture binds [0] in mode 1, [1] in mode 0 */
    u16 secondTex[2];  /* +0x8C: BindSwitchSecondTexture binds [0] in mode 1, [1] in mode 0 */
    u8 pad90[0xA8 - 0x90];
} SwitchList;

extern SwitchList g_switchList;

#endif
