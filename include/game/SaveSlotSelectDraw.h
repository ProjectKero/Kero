#ifndef GAME_SAVESLOTSELECTDRAW
#define GAME_SAVESLOTSELECTDRAW

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/SaveSlotSelectState.h"

/* The save slot select screen's layout. */
typedef struct SaveSlotSelectLayout {
    FloatUvRect slotBoxes[4][2]; /* 0x000: each slot's frame, and a rect placed relative to it */
    FloatUvRect slotBackdrop;    /* 0x0C0: drawn behind each slot, placed relative to its frame */
    TexturedRect decor[18];      /* 0x0D8: the screen's fixed decorations and prompts */
    TexturedRect badgeIcons[18]; /* 0x1F8: shown under the selected slot for its beaten rivals (nonzero rivalWins) */
    TexturedRect bgTile;         /* 0x318: the scrolling background tile */
} SaveSlotSelectLayout;

extern SaveSlotSelectLayout g_saveSlotSelectLayout;

void DrawSaveSlotSelectScreen(SaveSlotSelectState *state);

/* Per language (JP, EN, ES, FR, DE, IT): the "Play Time" and "Money" labels */
extern char *lbl_8016A058[12];
/* Per language: the "NEW" label of an empty slot */
extern char *lbl_8016A088[6];

#endif
