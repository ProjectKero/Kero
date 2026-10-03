#ifndef GAME_VSARENATABLES_H
#define GAME_VSARENATABLES_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/VsArenaSlotGrid.h"

/* The VS arena setup screens' UI data, defined in game/VsArena.c. */
extern u8 g_vsDefaultFrog[20];
extern u8 g_vsNextDefaultCharacter[20];
extern u8 g_vsStockedItemCounts[17];
extern u8 g_vsDoneMenuIcons[3][6];
extern TexturedRect g_vsPortraitRects[53];
extern s16 g_vsJoinSlotX[4][4];
extern s16 g_vsPickSlotX[4][4];
extern TexturedRect g_vsEntryRects[46];
extern TexturedRect g_vsShopRects[58];
extern s32 g_vsPlayerRowY[4];

#endif
