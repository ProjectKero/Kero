#ifndef GAME_APPLYCUSTOMIZATIONENTRY
#define GAME_APPLYCUSTOMIZATIONENTRY

#include <dolphin/types.h>

struct LevelPicwickMenuState;
struct LevelData;

void ApplyCustomizationEntry(struct LevelPicwickMenuState *menu, void *entry, struct LevelData *level);

#endif
