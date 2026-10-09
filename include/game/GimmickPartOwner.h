#ifndef GAME_GIMMICKPARTOWNER_H
#define GAME_GIMMICKPARTOWNER_H

#include <dolphin/types.h>
#include "game/Actor.h"

typedef struct GimmickPartOwner {
    u32 unk00;
    Actor *actor;     /* +0x04 */
    Actor *parts[2];  /* +0x08 */
} GimmickPartOwner;

#endif
