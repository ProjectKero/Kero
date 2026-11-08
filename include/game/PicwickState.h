#ifndef GAME_PICWICKSTATE_H
#define GAME_PICWICKSTATE_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/OverlayFade.h"

struct PadSlot;

/* Where each group of PicwickScreen's overlay fades starts in `fades`. */
typedef enum PicwickFade {
    PICWICK_FADE_TAB_PANELS = 0,
    PICWICK_FADE_TAB_ICONS = 3,
    PICWICK_FADE_CURSOR = 6,
    PICWICK_FADE_SOUND_MODE = 7,
    PICWICK_FADE_BGM_LEVEL = 9,
    PICWICK_FADE_SE_LEVEL = 13,
    PICWICK_FADE_VIBRATION = 17,
    PICWICK_FADE_CONTROLLER_TYPE = 19,
    PICWICK_FADE_COUNT = 22
} PicwickFade;

/* PicwickScreen.tab and tabCursor: the three tabs of the Picwick screen. */
typedef enum PicwickTab {
    PICWICK_TAB_FROGS = 0,
    PICWICK_TAB_ITEMS = 1,
    PICWICK_TAB_OPTIONS = 2
} PicwickTab;

/* PicwickScreen.mode: which part of the screen has the cursor. */
typedef enum PicwickMode {
    PICWICK_MODE_IDLE = 0,       /* B (below) is what leaves this state */
    PICWICK_MODE_TAB_BAR = 1,    /* LEFT/RIGHT highlight a tab, A commits it, DOWN enters it */
    PICWICK_MODE_ITEM_STOCK = 2, /* ITEMS: the stock */
    PICWICK_MODE_ITEM_GRID = 3,  /* ITEMS: the item grid */
    PICWICK_MODE_FROG_PARTY = 4, /* FROGS: the party */
    PICWICK_MODE_FROG_GRID = 5,  /* FROGS: the frog grid */
    PICWICK_MODE_OPTIONS = 6     /* OPTIONS: the option rows */
} PicwickMode;

/* PicwickScreen.optionRow: the rows of the OPTIONS tab. */
typedef enum PicwickOptionRow {
    PICWICK_OPTION_SOUND = 0,       /* stereo / mono */
    PICWICK_OPTION_BGM_VOLUME = 1,
    PICWICK_OPTION_SE_VOLUME = 2,
    PICWICK_OPTION_RUMBLE = 3,      /* the on/off toggle (OPTION_FLAG_RUMBLE) */
    PICWICK_OPTION_CONTROLLER = 4   /* controller layout */
} PicwickOptionRow;

/* The Picwick screen (GAME_STATE_PICWICK: the FROGS/ITEMS/OPTIONS menu), 0x7F4
 * bytes, allocated by InitPicwickState and freed by ExitPicwickState.
 * Every on-screen position is an ApproachValue easing toward where the
 * cursor or an icon should be; UpdatePicwickScreenFrame ticks all 113 of
 * them through `tweens`. The icon groups follow g_picwickLayout's
 * entries: the 18 inventory items (saveSlot's item counts), the 5 stocked
 * items (stockedItems), the 13 frogs (frogGrowth) and the 3 party frogs
 * (partyFrogs). */
typedef struct PicwickScreen {
    struct PadSlot *pads[4];       /* 0x000: refreshed every frame */
    u8 pad10[4];
    s32 stickRepeatX;              /* 0x014: stick hold timers for the cursor repeat */
    s32 stickRepeatY;              /* 0x018 */
    union {
        OverlayFade fades[PICWICK_FADE_COUNT]; /* 0x01C: every overlay fade below, indexed by PicwickFade */
        struct {
            OverlayFade tabPanels[3];      /* 0x01C: FROGS, ITEMS, OPTIONS contents; the committed tab fades up */
            OverlayFade tabIcons[3];       /* 0x034: the tab bar highlights, by tabCursor */
            OverlayFade cursorFade;        /* 0x04C: fades out while the options rows are being edited */
            union {
                OverlayFade optionTicks[15];       /* 0x054: the OPTIONS tab's setting indicators */
                struct {
                    OverlayFade soundMode[2];      /* 0x054: stereo/mono, by saveSlot->flags bit 0 */
                    OverlayFade bgmLevel[4];       /* 0x064: the BGM volume (0-3) */
                    OverlayFade seLevel[4];        /* 0x084: the SE volume (0-3) */
                    OverlayFade vibration[2];      /* 0x0A4: by saveSlot->flags bit 2 */
                    OverlayFade controllerLayout[3]; /* 0x0B4 */
                };
            };
        };
    };
    union {
        ApproachValue tweens[113]; /* 0x0CC */
        struct {
            ApproachValue cursorX;        /* 0x0CC: the grid cursor */
            ApproachValue cursorY;        /* 0x0DC */
            ApproachValue optionCursorX;  /* 0x0EC: the options row cursor */
            ApproachValue optionCursorY;  /* 0x0FC */
            ApproachValue itemX[18];      /* 0x10C */
            ApproachValue stockX[5];      /* 0x22C */
            ApproachValue frogX[13];      /* 0x27C */
            ApproachValue partyX[3];      /* 0x34C */
            ApproachValue itemY[18];      /* 0x37C */
            ApproachValue stockY[5];      /* 0x49C */
            ApproachValue frogY[13];      /* 0x4EC */
            ApproachValue partyY[3];      /* 0x5BC */
            ApproachValue itemScale[18];  /* 0x5EC */
            ApproachValue frogScale[13];  /* 0x70C */
        };
    };
    u8 selectionWindow;            /* 0x7DC: the shop prompt window is open */
    u8 tab;                        /* 0x7DD: the committed tab, a PicwickTab */
    u8 tabCursor;                  /* 0x7DE: the tab bar cursor */
    u8 mode;                       /* 0x7DF: a PicwickMode */
    u8 stockCursor;                /* 0x7E0 */
    u8 itemCursor;                 /* 0x7E1 */
    u8 partyCursor;                /* 0x7E2 */
    u8 frogCursor;                 /* 0x7E3 */
    u8 flashState;                 /* 0x7E4: the options row change flash, 0 idle */
    u8 optionRow;                  /* 0x7E5: a PicwickOptionRow */
    u8 stockCount;                 /* 0x7E6: stocked items in use */
    u8 partyCount;                 /* 0x7E7 */
    s8 stockMarkers[5];            /* 0x7E8 */
    f32 flashTime;                 /* 0x7F0 */
} PicwickScreen;

/* NULL outside the Picwick screen. */
extern PicwickScreen *g_picwickState;

#endif
