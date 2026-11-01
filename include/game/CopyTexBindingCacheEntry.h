#ifndef GAME_COPYTEXBINDINGCACHEENTRY
#define GAME_COPYTEXBINDINGCACHEENTRY

#include <dolphin/types.h>
#include "game/FlickerTextureAnimation.h"

struct FlickerTextureAnimation;

void CopyTexBindingCacheEntry(struct FlickerTextureAnimation *dest, s32 index);

#endif
