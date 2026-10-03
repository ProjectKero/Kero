#ifndef GAME_DRAWLEVELSLOTHIGHLIGHTS_H
#define GAME_DRAWLEVELSLOTHIGHLIGHTS_H

#include <dolphin/types.h>

struct LevelData;
struct Scene;

/* `scene` is not read. */
void DrawLevelSlotHighlights(struct LevelData *level, struct Scene *scene);

#endif
