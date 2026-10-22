#ifndef GAME_BINDLEVELTEXTURE_H
#define GAME_BINDLEVELTEXTURE_H

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/TextureCacheEntry.h"
#include "game/RenderPipeline.h"

/* Binds the level's HUD texture `index`. */
static inline void BindLevelTexture(LevelData *level, s32 index) {
    TextureCacheEntry *entry = &level->textures[index];
    BindTexture(entry->boundIndex);
}

#endif
