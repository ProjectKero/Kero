#ifndef _GAME_GETSCENETEXTUREID
#define _GAME_GETSCENETEXTUREID

#include <dolphin/types.h>
#include "game/FlickerTextureAnimation.h"

s32 GetSceneTextureId(s32 index);

struct FlickerTextureAnimation;

void CopyTexBindingCacheEntry(struct FlickerTextureAnimation *dest, s32 index);

#endif
