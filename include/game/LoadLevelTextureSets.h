#ifndef GAME_LOADLEVELTEXTURESETS_H
#define GAME_LOADLEVELTEXTURESETS_H

#include <dolphin/types.h>

struct LevelData;

/* Loads the in-level texture sets into `ctx`'s texture entries (+0x488, 29 of
 * them), for the variant GetCoursePlanetIndex picks: the game texture catalog is
 * trimmed to that variant's slice, split into entries, and a per-variant
 * asset goes in the entry at +0x5D8. Also resets the level fade values
 * (+0x470 to +0x47F). */
void LoadLevelTextureSets(struct LevelData *level);

#endif
