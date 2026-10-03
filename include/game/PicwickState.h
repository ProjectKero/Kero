#ifndef GAME_PICWICKSTATE_H
#define GAME_PICWICKSTATE_H

#include <dolphin/types.h>
#include "game/ApproachValue.h"

struct PadSlot;

/* A highlight that fades between 0 and 1 (FadeUpPicwickOverlay and
 * FadeDownPicwickOverlay), with the level as a 0-255 alpha beside it. */
typedef struct PicwickFade {
    f32 level;    /* 0x00 */
    u8 alpha;     /* 0x04: 255 * level */
    u8 pad05[3];
} PicwickFade;

/* The Picwick screen (game state 4: the FROGS/ITEMS/OPTIONS menu), 0x7F4
 * bytes, allocated by InitPicwickState and freed by ExitPicwickState.
 * Every on-screen position is an ApproachValue easing toward where the
 * cursor or an icon should be; UpdatePicwickScreenFrame ticks all 113 of
 * them through `tweens`. The icon groups follow g_picwickGridPos's
 * entries: the 18 inventory items (saveSlot's item counts), the 5 stocked
 * items (look), the 13 frogs (keyProgress) and the 3 party frogs (unk6 and
 * companionPresets). */
typedef struct PicwickScreen {
    struct PadSlot *pads[4];       /* 0x000: refreshed every frame */
    u8 pad10[4];
    s32 stickRepeatX;              /* 0x014: stick hold timers for the cursor repeat */
    s32 stickRepeatY;              /* 0x018 */
    PicwickFade tabPanels[3];      /* 0x01C: FROGS, ITEMS, OPTIONS contents; the committed tab fades up */
    PicwickFade tabIcons[3];       /* 0x034: the tab bar highlights, by tabCursor */
    PicwickFade cursorFade;        /* 0x04C: fades out while the options rows are being edited */
    union {
        PicwickFade optionTicks[15];       /* 0x054: the OPTIONS tab's setting indicators */
        struct {
            PicwickFade soundMode[2];      /* 0x054: stereo/mono, by saveSlot->flags bit 0 */
            PicwickFade bgmLevel[4];       /* 0x064: the BGM volume (0-3) */
            PicwickFade seLevel[4];        /* 0x084: the SE volume (0-3) */
            PicwickFade vibration[2];      /* 0x0A4: by saveSlot->flags bit 2 */
            PicwickFade controllerType[3]; /* 0x0B4 */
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
    u8 tab;                        /* 0x7DD: the committed tab */
    u8 tabCursor;                  /* 0x7DE: the tab bar cursor */
    u8 mode;                       /* 0x7DF: which part of the screen has the cursor */
    u8 stockCursor;                /* 0x7E0 */
    u8 itemCursor;                 /* 0x7E1 */
    u8 partyCursor;                /* 0x7E2 */
    u8 frogCursor;                 /* 0x7E3 */
    u8 flashState;                 /* 0x7E4: the options row change flash, 0 idle */
    u8 optionRow;                  /* 0x7E5: 0-4 */
    u8 stockCount;                 /* 0x7E6: stocked items in use */
    u8 partyCount;                 /* 0x7E7 */
    s8 stockMarkers[5];            /* 0x7E8 */
    u8 pad7ED[3];
    f32 flashTime;                 /* 0x7F0 */
} PicwickScreen;

/* NULL outside the Picwick screen. */
extern PicwickScreen *g_picwickState;

#endif
