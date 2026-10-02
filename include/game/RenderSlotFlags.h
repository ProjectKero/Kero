#ifndef GAME_RENDERSLOTFLAGS_H
#define GAME_RENDERSLOTFLAGS_H

#include <dolphin/types.h>
#include "game/Actor.h"

void InitCtxSubtypeAndAllocExtraData(Actor *ctx, s32 code);

void *ConfigureRenderSlot(void *ctx, s32 value);

#endif
