#ifndef GAME_RENDERSLOTFLAGS_H
#define GAME_RENDERSLOTFLAGS_H

#include <dolphin/types.h>

void InitCtxSubtypeAndAllocExtraData(void *ctx, s32 code);

void *ConfigureRenderSlot(void *ctx, s32 value);

#endif
