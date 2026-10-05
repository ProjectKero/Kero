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
/* g_vsArenaRects is one flat table that retail indexes with offsets
 * (g_vsArenaRects[cursor + 8], [id + 0x1B]: the offset is added to the index
 * before scaling, so these are not separate arrays or struct members).
 * The regions: */
enum VsArenaRect {
    VS_RECT_BACKGROUND = 0,      /* the screens' background tile */
    VS_RECT_BADGE = 1,           /* drawn on every VS screen */
    VS_RECT_RULESET_0 = 2,       /* the ruleset choices */
    VS_RECT_RULESET_1 = 3,
    VS_RECT_SHOP_TITLE = 4,      /* the item shop */
    VS_RECT_SHOP_PANEL = 5,
    VS_RECT_SHOP_BOTTOM_BAR = 6,
    VS_RECT_DONE_BUTTON = 7,
    VS_RECT_DONE_OPTIONS = 8,    /* 3: the "Done" prompt's options */
    VS_RECT_STOCK_SIDE_PANEL = 0xB,
    VS_RECT_DIGITS = 0xC,        /* 10: 0-9, a stocked item's remaining count */
    VS_RECT_CURSOR = 0x16,       /* a player's cursor */
    VS_RECT_DONE_ROW = 0x17,     /* 4: a "Done" row's frame: left end, stretch, middle, right end */
    VS_RECT_DONE_ICONS = 0x1B,   /* 10: by g_vsDoneMenuIcons id */
    VS_RECT_STOCK_GRID_PANEL = 0x25,
    VS_RECT_ITEM_ICONS = 0x26,   /* 20: by item id */
    VS_RECT_COUNT = 0x3A
};

extern TexturedRect g_vsArenaRects[VS_RECT_COUNT];
extern s32 g_vsPlayerRowY[4];

#endif
