#ifndef GAME_SHOPSTATE_H
#define GAME_SHOPSTATE_H

#include <dolphin/types.h>
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

struct PadSlot;

/* ShopState.fullFlags */
#define SHOP_FULL_STOCK 0x1  /* all five stock slots are full */
#define SHOP_FULL_COUNTS 0x2 /* every item is held 99 times */

/* One of the three things for sale. */
typedef struct ShopItem {
    u8 kind;      /* 0x0: 1, 0, 2 for the three counters */
    u8 blocked;   /* 0x1: 0 can be bought, 1 not enough money, 2 already 99, 3 stock full */
    u8 unused2;   /* 0x2: never accessed */
    u8 count;     /* 0x3: how many the save slot holds */
    u8 pad4[2];
    u16 price;    /* 0x6 */
} ShopItem;

/* The shop (game state 5), 0x77C0 bytes, allocated by InitShopState and
 * freed by ExitShopState. */
typedef struct ShopState {
    u8 mode;                 /* 0x000: SHOP_GRID_MODE_* */
    u8 tab;                  /* 0x001: which item the cursor is on */
    u8 countersSelected;     /* 0x002: the cursor is on the item counters rather than the stock */
    u8 fullFlags;            /* 0x003: SHOP_FULL_* */
    s32 money;               /* 0x004: the money shown, counting toward the save slot's */
    ShopItem items[3];       /* 0x008 */
    struct PadSlot *pads[4]; /* 0x020 */
    s32 stickRepeatX;        /* 0x030 */
    s32 stickRepeatY;        /* 0x034 */
    f32 rotation[3][3];      /* 0x038 */
    f32 stockOffsetX[5];     /* 0x05C: every icon offset eases back to 0 each frame */
    f32 counterOffsetX[3];   /* 0x070 */
    f32 stockOffsetY[5];     /* 0x07C */
    f32 counterOffsetY[3];   /* 0x090 */
    f32 cursorX;             /* 0x09C */
    f32 cursorY;             /* 0x0A0 */
    u8 cursorTab;            /* 0x0A4 */
    u8 shownKind;            /* 0x0A5: the kind of the item being handed over */
    f32 spin;                /* 0x0A8: radians, wraps at 2 pi */
    f32 dropY;               /* 0x0AC */
    f32 dropSpeed;           /* 0x0B0 */
    f32 unused0B4;           /* 0x0B4: eases toward 8400, never read */
    f32 scroll;              /* 0x0B8: wraps at 1 */
    f32 unused0BC[10];       /* 0x0BC: set to 0.5 at init, never read */
    u8 glowAlpha[4];         /* 0x0E4 */
    u8 fadeAlpha[7];         /* 0x0E8: 255 * fadeLevel */
    f32 glowLevel[4];        /* 0x0F0: 255 * glowLevel is glowAlpha */
    f32 fadeLevel[7];        /* 0x100 */
    u8 pad11C[0x2A8 - 0x11C];
    DrawItemList textLists[2]; /* 0x2A8: copies of the font binding with their own colors */
    f32 popupX;              /* 0x2F0 */
    f32 popupY;              /* 0x2F4 */
    f32 unused2F8;           /* 0x2F8: eased while the purchase popup plays, never read */
    f32 popupScale;          /* 0x2FC */
    f32 popupGoalX;          /* 0x300 */
    f32 popupGoalY;          /* 0x304 */
    s32 stockSlot;           /* 0x308 */
    f32 stepTimer;           /* 0x30C: seconds left in the current purchase animation step */
    f32 popupEase;           /* 0x310: the popup slide, 1 at its start and 0 at its goal */
    f32 fallSpeed;           /* 0x314 */
    u8 stock[5];             /* 0x318: the stocked items, 0xFF for an empty slot */
    u8 stockCount;           /* 0x31D */
    u8 itemCounts[20];       /* 0x31E: copied from the save slot */
    CatalogDisplay catalog;  /* 0x334 */
} ShopState;

/* NULL outside the shop. */
extern ShopState *g_shopState;

#endif
