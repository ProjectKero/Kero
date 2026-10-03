#ifndef GAME_SAVESLOTSELECTDRAW
#define GAME_SAVESLOTSELECTDRAW

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/SaveSlotSelectState.h"


void DrawSaveSlotSelectScreen(SaveSlotSelectState *state);

/* Per language (JP, EN, ES, FR, DE, IT): the "Play Time" and "Money" labels */
extern char *g_saveSlotLabels[6][2];
/* Per language: the "NEW" label of an empty slot */
extern char *g_saveSlotEmptyLabels[6];

#endif
