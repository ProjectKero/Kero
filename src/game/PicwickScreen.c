#include <dolphin/types.h>
#include <stddef.h>
#include <dolphin/pad.h>
#include <string.h>

#include "game/PortHooks.h"
#include "game/PicwickState.h"
#include "game/PicwickScreen.h"
#include "game/GameSystem.h"
#include "game/PollPads.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/OverlayFade.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/SoundPlayback.h"
#include "game/Scene.h"
#include "game/RenderPipeline.h"
#include "game/SaveSlotSelect.h"
#include "game/Quads.h"
#include "game/Font.h"
#include "game/FadeState.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/AssetTables.h"
#include "game/PadRumble.h"
#include "game/StreamBuffer.h"
#include "doom/z_zone.h"
#include "game/main.h"
#include "game/SceneCamera.h"
#include "game/SceneViewCameras.h"
#include "game/Color4f.h"
#include "game/FontAtlas.h"
#include "game/Actor.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"
#include "game/ActorShape.h"
#include "game/SfxIds.h"
#include "game/GameSettings.h"
#include "game/MathConstants.h"

/* The Picwick screen's tables (game/PicwickScreen.c's .data, in this order). */
/* A screen position on the Picwick grid. */
typedef struct PicwickPoint {
    u16 x;
    u16 y;
} PicwickPoint;

/* Where the Picwick screen's icons sit: the 18 inventory items, the 5
 * stocked items, the 3 tabs, the 3 party frogs and the frog grid. */
typedef struct PicwickLayout {
    PicwickPoint items[18]; /* 0x00 */
    PicwickPoint stock[5];  /* 0x48 */
    PicwickPoint tabs[3];   /* 0x5C */
    PicwickPoint party[3];  /* 0x68 */
    PicwickPoint frogs[15]; /* 0x74: a 5 x 3 grid; the last two go unused */
} PicwickLayout;

/* Set by ShopMenuGrid when leaving the Shop into Picwick via PAD_BUTTON_X;
 * gates whether PAD_BUTTON_B returns to the Shop or to the course/hub screen. */
u8 g_picwickFromShop;

PicwickScreen *g_picwickState;

/* The Picwick screen's layout tables. */
PicwickLayout g_picwickLayout = {
    { { 89, 180 }, { 191, 180 }, { 293, 180 }, { 395, 180 }, { 497, 180 }, { 89, 223 }, { 191, 223 }, { 293, 223 }, { 395, 223 }, { 497, 223 }, { 89, 266 }, { 191, 266 }, { 293, 266 }, { 395, 266 }, { 497, 266 }, { 89, 309 }, { 191, 309 }, { 497, 309 } }, /* items */
    { { 286, 100 }, { 347, 100 }, { 408, 100 }, { 469, 100 }, { 530, 100 } }, /* stock */
    { { 149, 30 }, { 345, 30 }, { 541, 30 } }, /* tabs */
    { { 83, 97 }, { 144, 97 }, { 205, 97 } }, /* party */
    { { 100, 183 }, { 202, 183 }, { 304, 183 }, { 406, 183 }, { 508, 183 }, { 100, 249 }, { 202, 249 }, { 304, 249 }, { 406, 249 }, { 508, 249 }, { 100, 307 }, { 202, 307 }, { 304, 307 }, { 406, 307 }, { 508, 307 } }, /* frogs */
};

/* The OPTIONS tab's six button icons (indices from g_picwickFrameRects[0x5B])
 * per controller layout. */
u8 g_picwickControllerIcons[3][6] = {
    { 5, 4, 3, 1, 0, 2 },
    { 4, 5, 3, 1, 0, 2 },
    { 5, 4, 9, 8, 0, 2 },
};

TexturedRect g_picwickFrameRects[102] = {
    {28, 79, 540, 167, 0x0, 0x0, 0x4000, 0xB00},
    {28, 167, 100, 439, 0x0, 0xB00, 0x900, 0x2D00},
    {0, 0, 7, 272, 0x900, 0xB00, 0x9E0, 0x2D00},
    {0, 0, 56, 48, 0x2000, 0x1E00, 0x2700, 0x2400},
    {0, 0, 56, 48, 0xB00, 0xC00, 0x1200, 0x1200},
    {0, 0, 56, 48, 0x1200, 0xC00, 0x1900, 0x1200},
    {0, 0, 56, 48, 0x1900, 0xC00, 0x2000, 0x1200},
    {0, 0, 56, 48, 0x2000, 0xC00, 0x2700, 0x1200},
    {0, 0, 56, 48, 0x2700, 0xC00, 0x2E00, 0x1200},
    {0, 0, 56, 48, 0x2E00, 0xC00, 0x3500, 0x1200},
    {0, 0, 56, 48, 0x3500, 0xC00, 0x3C00, 0x1200},
    {0, 0, 56, 48, 0xB00, 0x1200, 0x1200, 0x1800},
    {0, 0, 56, 48, 0x1200, 0x1200, 0x1900, 0x1800},
    {0, 0, 56, 48, 0x1900, 0x1200, 0x2000, 0x1800},
    {0, 0, 56, 48, 0x2000, 0x1200, 0x2700, 0x1800},
    {0, 0, 56, 48, 0x2700, 0x1200, 0x2E00, 0x1800},
    {0, 0, 56, 48, 0x0, 0x0, 0x700, 0x600},
    {0, 0, 56, 48, 0x0, 0x0, 0x700, 0x600},
    {0, 0, 56, 48, 0x2000, 0x1E00, 0x2700, 0x2400},
    {0, 0, 56, 48, 0x2E00, 0x1200, 0x3500, 0x1800},
    {0, 0, 56, 48, 0x3500, 0x1200, 0x3C00, 0x1800},
    {0, 0, 56, 48, 0xB00, 0x1800, 0x1200, 0x1E00},
    {0, 0, 56, 48, 0x1200, 0x1800, 0x1900, 0x1E00},
    {0, 0, 56, 48, 0x1900, 0x1800, 0x2000, 0x1E00},
    {0, 0, 56, 48, 0x2000, 0x1800, 0x2700, 0x1E00},
    {0, 0, 56, 48, 0x2700, 0x1800, 0x2E00, 0x1E00},
    {0, 0, 56, 48, 0x2E00, 0x1800, 0x3500, 0x1E00},
    {0, 0, 56, 48, 0x3500, 0x1800, 0x3C00, 0x1E00},
    {0, 0, 56, 48, 0xB00, 0x1E00, 0x1200, 0x2400},
    {0, 0, 56, 48, 0x1200, 0x1E00, 0x1900, 0x2400},
    {0, 0, 56, 48, 0x1900, 0x1E00, 0x2000, 0x2400},
    {0, 0, 56, 48, 0x0, 0x0, 0x700, 0x600},
    {0, 0, 56, 48, 0x0, 0x0, 0x700, 0x600},
    {0, 0, 56, 48, 0x2000, 0x1E00, 0x2700, 0x2400},
    {0, 0, 56, 48, 0x2700, 0x1E00, 0x2E00, 0x2400},
    {0, 0, 56, 48, 0x2E00, 0x1E00, 0x3500, 0x2400},
    {0, 0, 56, 48, 0x3500, 0x1E00, 0x3C00, 0x2400},
    {0, 0, 56, 48, 0xB00, 0x2400, 0x1200, 0x2A00},
    {0, 0, 56, 48, 0x1200, 0x2400, 0x1900, 0x2A00},
    {0, 0, 56, 48, 0x1900, 0x2400, 0x2000, 0x2A00},
    {0, 0, 56, 48, 0x2000, 0x2400, 0x2700, 0x2A00},
    {0, 0, 56, 48, 0x2700, 0x2400, 0x2E00, 0x2A00},
    {0, 0, 56, 48, 0x2E00, 0x2400, 0x3500, 0x2A00},
    {0, 0, 56, 48, 0x3500, 0x2400, 0x3C00, 0x2A00},
    {0, 0, 56, 48, 0x0, 0x3500, 0x700, 0x3B00},
    {0, 0, 56, 48, 0x700, 0x3500, 0xE00, 0x3B00},
    {0, 0, 56, 48, 0x0, 0x0, 0x700, 0x600},
    {0, 0, 56, 48, 0x0, 0x0, 0x700, 0x600},
    {0, 0, 8, 32, 0x3E00, 0x2D00, 0x3F00, 0x3100},
    {0, 0, 16, 32, 0x3E00, 0x3100, 0x4000, 0x3500},
    {126, 189, 302, 221, 0x0, 0x2D00, 0x1600, 0x3100},
    {146, 220, 298, 252, 0xC00, 0x2E00, 0x1F00, 0x3200},
    {126, 252, 302, 284, 0x0, 0x3100, 0x1600, 0x3500},
    {146, 285, 298, 317, 0x1F00, 0x2E00, 0x3200, 0x3200},
    {126, 318, 302, 350, 0x0, 0x3B00, 0x1600, 0x3F00},
    {352, 189, 448, 221, 0x2200, 0x2D00, 0x2E00, 0x3100},
    {461, 189, 557, 221, 0x1600, 0x3100, 0x2200, 0x3500},
    {331, 224, 355, 248, 0x1100, 0x2A00, 0x1400, 0x2D00},
    {378, 224, 402, 248, 0x1100, 0x2A00, 0x1400, 0x2D00},
    {425, 224, 449, 248, 0x1100, 0x2A00, 0x1400, 0x2D00},
    {472, 224, 496, 248, 0x1100, 0x2A00, 0x1400, 0x2D00},
    {331, 255, 355, 279, 0x1400, 0x2A00, 0x1700, 0x2D00},
    {378, 255, 402, 279, 0x1400, 0x2A00, 0x1700, 0x2D00},
    {425, 255, 449, 279, 0x1400, 0x2A00, 0x1700, 0x2D00},
    {472, 255, 496, 279, 0x1400, 0x2A00, 0x1700, 0x2D00},
    {352, 285, 448, 317, 0x2E00, 0x3100, 0x3A00, 0x3500},
    {461, 285, 557, 317, 0x3200, 0x3B00, 0x3E00, 0x3F00},
    {364, 318, 396, 350, 0x3A00, 0x3100, 0x3E00, 0x3500},
    {435, 318, 467, 350, 0x1A00, 0x3B00, 0x1E00, 0x3F00},
    {508, 318, 540, 350, 0x2200, 0x3B00, 0x2600, 0x3F00},
    {0, 0, 80, 40, 0x0, 0x3B00, 0xA00, 0x4000},
    {0, 0, 80, 40, 0xA00, 0x3B00, 0x1400, 0x4000},
    {0, 0, 80, 40, 0x1400, 0x3B00, 0x1E00, 0x4000},
    {352, 189, 448, 221, 0x1600, 0x2D00, 0x2200, 0x3100},
    {461, 189, 557, 221, 0x2E00, 0x2D00, 0x3A00, 0x3100},
    {331, 224, 355, 248, 0xB00, 0x2A00, 0xE00, 0x2D00},
    {378, 224, 402, 248, 0xB00, 0x2A00, 0xE00, 0x2D00},
    {425, 224, 449, 248, 0xB00, 0x2A00, 0xE00, 0x2D00},
    {472, 224, 496, 248, 0xB00, 0x2A00, 0xE00, 0x2D00},
    {331, 255, 355, 279, 0xE00, 0x2A00, 0x1100, 0x2D00},
    {378, 255, 402, 279, 0xE00, 0x2A00, 0x1100, 0x2D00},
    {425, 255, 449, 279, 0xE00, 0x2A00, 0x1100, 0x2D00},
    {472, 255, 496, 279, 0xE00, 0x2A00, 0x1100, 0x2D00},
    {352, 285, 448, 317, 0x2200, 0x3100, 0x2E00, 0x3500},
    {461, 285, 557, 317, 0x2600, 0x3B00, 0x3200, 0x3F00},
    {364, 318, 396, 350, 0x3A00, 0x2D00, 0x3E00, 0x3100},
    {435, 318, 467, 350, 0x1600, 0x3B00, 0x1A00, 0x3F00},
    {508, 318, 540, 350, 0x1E00, 0x3B00, 0x2200, 0x3F00},
    {96, 366, 232, 414, 0xE00, 0x3500, 0x1F00, 0x3B00},
    {284, 366, 428, 414, 0x1F00, 0x3500, 0x3100, 0x3B00},
    {471, 365, 583, 413, 0x3100, 0x3500, 0x3F00, 0x3B00},
    {0, 0, 32, 24, 0x3C00, 0x1B00, 0x4000, 0x1E00},
    {0, 0, 32, 24, 0x3C00, 0xF00, 0x4000, 0x1200},
    {0, 0, 32, 24, 0x3C00, 0x1800, 0x4000, 0x1B00},
    {0, 0, 32, 24, 0x3C00, 0xC00, 0x4000, 0xF00},
    {0, 0, 32, 24, 0x3C00, 0x1200, 0x4000, 0x1500},
    {0, 0, 32, 24, 0x3C00, 0x1500, 0x4000, 0x1800},
    {0, 0, 32, 24, 0x3C00, 0x1500, 0x4000, 0x1800},
    {0, 0, 32, 24, 0x3C00, 0x2100, 0x4000, 0x2400},
    {0, 0, 32, 24, 0x3C00, 0x2100, 0x4000, 0x2400},
    {0, 0, 32, 24, 0x3C00, 0x1E00, 0x4000, 0x2100},
    {0, 0, 32, 24, 0x3C00, 0x1E00, 0x4000, 0x2100},
};

TexturedRect g_picwickTabRects[45] = {
    {540, 79, 620, 439, 0x0, 0x0, 0xA00, 0x2D00},
    {29, 30, 229, 78, 0xA00, 0x0, 0x2300, 0x600},
    {225, 30, 425, 78, 0xA00, 0x600, 0x2300, 0xC00},
    {421, 30, 621, 78, 0xA00, 0xC00, 0x2300, 0x1200},
    {29, 30, 229, 78, 0x2300, 0x0, 0x3C00, 0x600},
    {225, 30, 425, 78, 0x2300, 0x600, 0x3C00, 0xC00},
    {421, 30, 621, 78, 0x2300, 0xC00, 0x3C00, 0x1200},
    {38, 270, 70, 334, 0x3400, 0x1200, 0x3800, 0x1A00},
    {38, 270, 70, 334, 0x3800, 0x1200, 0x3C00, 0x1A00},
    {38, 207, 70, 335, 0x3C00, 0x1200, 0x4000, 0x2200},
    {0, 0, 48, 56, 0x0, 0x2D00, 0x600, 0x3400},
    {1, 1, 47, 47, 0xA20, 0x2220, 0xFE0, 0x27E0},
    {1, 1, 47, 47, 0x1020, 0x2220, 0x15E0, 0x27E0},
    {1, 1, 47, 47, 0x1620, 0x2220, 0x1BE0, 0x27E0},
    {1, 1, 47, 47, 0x1C20, 0x2220, 0x21E0, 0x27E0},
    {1, 1, 47, 47, 0x2220, 0x2220, 0x27E0, 0x27E0},
    {1, 1, 47, 47, 0x2820, 0x2220, 0x2DE0, 0x27E0},
    {1, 1, 47, 47, 0x2E20, 0x2220, 0x33E0, 0x27E0},
    {1, 1, 47, 47, 0x3420, 0x2220, 0x39E0, 0x27E0},
    {1, 1, 47, 47, 0x3A20, 0x2220, 0x3FE0, 0x27E0},
    {1, 1, 47, 47, 0xA20, 0x2820, 0xFE0, 0x2DE0},
    {1, 1, 47, 47, 0x1020, 0x2820, 0x15E0, 0x2DE0},
    {1, 1, 47, 47, 0x1620, 0x2820, 0x1BE0, 0x2DE0},
    {1, 1, 47, 47, 0x1C20, 0x2820, 0x21E0, 0x2DE0},
    {1, 1, 47, 47, 0x2220, 0x2820, 0x27E0, 0x2DE0},
    {1, 1, 47, 47, 0x2820, 0x2820, 0x2DE0, 0x2DE0},
    {1, 1, 47, 47, 0x2E20, 0x2820, 0x33E0, 0x2DE0},
    {1, 1, 47, 47, 0x3420, 0x2820, 0x39E0, 0x2DE0},
    {0, 0, 48, 48, 0x3A00, 0x2800, 0x4000, 0x2E00},
    {0, 0, 16, 24, 0x3C00, 0x0, 0x3E00, 0x300},
    {0, 0, 16, 24, 0x3E00, 0x0, 0x4000, 0x300},
    {0, 0, 16, 24, 0x3C00, 0x300, 0x3E00, 0x600},
    {0, 0, 16, 24, 0x3E00, 0x300, 0x4000, 0x600},
    {0, 0, 16, 24, 0x3C00, 0x600, 0x3E00, 0x900},
    {0, 0, 16, 24, 0x3E00, 0x600, 0x4000, 0x900},
    {0, 0, 16, 24, 0x3C00, 0x900, 0x3E00, 0xC00},
    {0, 0, 16, 24, 0x3E00, 0x900, 0x4000, 0xC00},
    {0, 0, 16, 24, 0x3C00, 0xC00, 0x3E00, 0xF00},
    {0, 0, 16, 24, 0x3E00, 0xC00, 0x4000, 0xF00},
    {75, 88, 267, 152, 0xA00, 0x1A00, 0x2200, 0x2200},
    {275, 88, 595, 152, 0xA00, 0x1200, 0x3200, 0x1A00},
    {1, 1, 207, 55, 0x2220, 0x1A20, 0x3BE0, 0x20E0},
    {146, 220, 298, 252, 0xC00, 0x2E00, 0x1F00, 0x3200},
    {146, 285, 298, 317, 0x1F00, 0x2E00, 0x3200, 0x3200},
    {0, 0, 48, 40, 0x600, 0x2E00, 0xC00, 0x3300},
};

TexturedRect g_picwickBadgeRects[18] = {
    { 0, 0, 32, 56, 0x0, 0x0, 0x1000, 0x1C00 },
    { 0, 0, 32, 8, 0x0, 0x1C00, 0x1000, 0x2000 },
    { 0, 0, 32, 32, 0x0, 0x2000, 0x1000, 0x3000 },
    { 0, 0, 8, 56, 0x1000, 0x0, 0x1400, 0x1C00 },
    { 0, 0, 8, 8, 0x1000, 0x1C00, 0x1400, 0x2000 },
    { 0, 0, 8, 32, 0x1000, 0x2000, 0x1400, 0x3000 },
    { 0, 0, 32, 56, 0x1400, 0x0, 0x2400, 0x1C00 },
    { 0, 0, 32, 8, 0x1400, 0x1C00, 0x2400, 0x2000 },
    { 0, 0, 32, 32, 0x1400, 0x2000, 0x2400, 0x3000 },
    { 0, 0, 64, 32, 0x1000, 0x3000, 0x3000, 0x4000 },
    { 0, 0, 32, 32, 0x3000, 0xC00, 0x4000, 0x1C00 },
    { 0, 0, 32, 32, 0x3000, 0x1C00, 0x4000, 0x2C00 },
    { 0, 0, 24, 24, 0x2400, 0x0, 0x3000, 0xC00 },
    { 0, 0, 24, 24, 0x2400, 0xC00, 0x3000, 0x1800 },
    { 0, 0, 24, 24, 0x2400, 0x1800, 0x3000, 0x2400 },
    { 0, 0, 24, 24, 0x2400, 0x2400, 0x3000, 0x3000 },
    { 0, 0, 32, 24, 0x3000, 0x0, 0x4000, 0xC00 },
    { 0, 0, 96, 32, 0x0, 0x3000, 0x3000, 0x4000 },
};

/**
 * @note Address: 0x8005F200
 * @note Size: 0x9EC
 *
 * Init handler for GAME_STATE_PICWICK: allocates and clears
 * the PicwickScreen, opens on the ITEMS tab, counts the stocked items
 * and the party frogs, and resets every tween to rest (rate 0,
 * threshold 0.0001). The cursor starts on the ITEMS tab and the options
 * cursor at (94, 185); every item, stocked item, frog and party frog icon
 * starts at its g_picwickLayout point, full size. Then the tab panels are
 * faded up, the scene is loaded, the view is reset to the eye at
 * (0, 0.5, -1.4) with an identity basis, the pad repeat is configured and
 * the screen fades in.
 */
void InitPicwickState(void) {
    Scene *scene;
    PicwickScreen *state;
    SaveSlotData *saveSlot;
    SceneView *view;
    s32 stockCount;
    s32 partyCount;
    int i;

    scene = g_scene;
    saveSlot = g_currentSaveSlot;

    state = Z_Malloc(sizeof(*state));
    g_picwickState = state;
    memset(state, 0, sizeof(*state));

    state->tab = PICWICK_TAB_ITEMS;
    state->tabCursor = PICWICK_TAB_ITEMS;
    state->mode = PICWICK_MODE_TAB_BAR;

    stockCount = 0;
    if (saveSlot->stockedItems[0] != 0) {
        stockCount = 1;
        if (saveSlot->stockedItems[1] != 0) {
            stockCount = 2;
            if (saveSlot->stockedItems[2] != 0) {
                stockCount = 3;
                if (saveSlot->stockedItems[3] != 0) {
                    stockCount = 4;
                    if (saveSlot->stockedItems[4] != 0) {
                        stockCount = 5;
                    }
                }
            }
        }
    }
    state->stockCount = stockCount;

    partyCount = 0;
    if (saveSlot->partyFrogs[0] != 0) {
        partyCount = 1;
        if (saveSlot->partyFrogs[1] != 0) {
            partyCount = 2;
            if (saveSlot->partyFrogs[2] != 0) {
                partyCount = 3;
            }
        }
    }
    state->partyCount = partyCount;

    /* Every tween starts at rest. */
    for (i = 0; i < 0x71; i++) {
        state->tweens[i].target = 0.0f;
        state->tweens[i].current = 0.0f;
        state->tweens[i].rate = 0.0f;
        state->tweens[i].threshold = 0.0001f;
    }

    /* The tab cursor starts on the ITEMS tab, the options cursor at (94, 185). */
    state->cursorX.current = state->cursorX.target = (g_picwickLayout.tabs[1].x + 0x1A);
    state->cursorY.current = state->cursorY.target = (g_picwickLayout.tabs[1].y + 0x10);
    state->optionCursorX.current = state->optionCursorX.target = 94.0f;
    state->optionCursorY.current = state->optionCursorY.target = 185.0f;

    /* Every item icon starts at its place, at full size. */
    for (i = 0; i < 18; i++) {
        state->itemX[i].current = state->itemX[i].target = g_picwickLayout.items[i].x;
        state->itemY[i].current = state->itemY[i].target = g_picwickLayout.items[i].y;
        state->itemScale[i].current = state->itemScale[i].target = 1.0f;
    }

    /* The five stock slots, placed without a size. */
    for (i = 0; i < 5; i++) {
        state->stockX[i].current = state->stockX[i].target = g_picwickLayout.stock[i].x;
        state->stockY[i].current = state->stockY[i].target = g_picwickLayout.stock[i].y;
    }

    /* The frogs, the same way as the items. */
    for (i = 0; i < 13; i++) {
        state->frogX[i].current = state->frogX[i].target = g_picwickLayout.frogs[i].x;
        state->frogY[i].current = state->frogY[i].target = g_picwickLayout.frogs[i].y;
        state->frogScale[i].current = state->frogScale[i].target = 1.0f;
    }

    /* The three party slots, placed without a size. */
    for (i = 0; i < 3; i++) {
        state->partyX[i].current = state->partyX[i].target = g_picwickLayout.party[i].x;
        state->partyY[i].current = state->partyY[i].target = g_picwickLayout.party[i].y;
    }

    FadeUpOverlay(&state->tabPanels[1], 1.0f);
    FadeUpOverlay(&state->tabIcons[1], 1.0f);
    FadeUpOverlay(&state->cursorFade, 1.0f);

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[1], FALSE, NULL);
    SetSyncDvdRead();

    view = scene->activeView;
    view->status = SCENE_VIEW_IDLE;
    SetVec3(&view->camera.eye, 0.0f, 0.5f, -1.4f);
    view->fovY = DEG_TO_RAD(55.0f);
    UpdateSceneViewProjection(view);
    view->camera.right.x = 1.0f;
    view->camera.right.y = 0.0f;
    view->camera.right.z = 0.0f;
    view->camera.up.x = 0.0f;
    view->camera.up.y = 1.0f;
    view->camera.up.z = 0.0f;
    view->camera.forward.x = 0.0f;
    view->camera.forward.y = 0.0f;
    view->camera.forward.z = 1.0f;
    ConfigurePadRepeatState(1, 0xF, 8, 4);

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 6);
}

/**
 * @note Address: 0x8005F1A0
 * @note Size: 0x60
 *
 * Exit handler for GAME_STATE_PICWICK, a 3-tab FROGS/ITEMS/OPTIONS management
 * screen shown by the hub-world companion character "Basket-kun"
 * (English localization: Picwick, whose avatar appears in the screen's
 * own corner).
 */
void ExitPicwickState(void) {
    g_currentSaveSlot->leadFrog = g_currentSaveSlot->partyFrogs[0] - 1;

    ClearPadSlotFlags(1U);

    ResetScene(g_scene);

    SetRumbleEnabled(&g_padRumbleChannels->enabled, (g_currentSaveSlot->flags >> 2U) & 1);

    Z_Free(g_picwickState);

    g_picwickState = 0;
}

/**
 * @note Address: 0x8005EE90
 * @note Size: 0x310
 *
 * Draws the Picwick screen's small selection window (render slot 6's
 * sheet): the nine-piece frame at (150, 150) to (482, 294), the title bar and
 * its two arrow pairs, then the entries (two of them when the byte at
 * state + 0x7DD is 2, three otherwise, the last one in a different spot) and
 * the prompt line under them (changeReturnPrompt for the two-entry window,
 * shopPrompt otherwise).
 */
void DrawPicwickSelectionWindow(PicwickScreen *state) {
    Actor *slot = g_actorTable[6];
    ShapeRecord *shape = GetActorShape(slot);

    EnableBlendingB();
    BindTexture(shape->firstPrimitive.textureId);
    SetTexturedQuadState(1);

    DrawQuadOffsetXY(&g_picwickBadgeRects[0], 1, 0x96, 0x96);
    DrawQuadAtCorners(&g_picwickBadgeRects[1], 1, 0x96, 0xCE, 0xB6, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[2], 1, 0x96, 0x106);
    DrawQuadAtCorners(&g_picwickBadgeRects[3], 1, 0xB6, 0x96, 0x1C2, 0xCE);
    DrawQuadAtCorners(&g_picwickBadgeRects[4], 1, 0xB6, 0xCE, 0x1C2, 0x106);
    DrawQuadAtCorners(&g_picwickBadgeRects[5], 1, 0xB6, 0x106, 0x1C2, 0x126);
    DrawQuadOffsetXY(&g_picwickBadgeRects[6], 1, 0x1C2, 0x96);
    DrawQuadAtCorners(&g_picwickBadgeRects[7], 1, 0x1C2, 0xCE, 0x1E2, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[8], 1, 0x1C2, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[9], 1, 0x11E, 0x9C);
    DrawQuadOffsetXY(&g_picwickBadgeRects[10], 1, 0xF7, 0x9A);
    DrawQuadOffsetXY(&g_picwickBadgeRects[10], 1, 0x164, 0x9A);
    DrawQuadOffsetXY(&g_picwickBadgeRects[11], 1, 0xE0, 0xA1);
    DrawQuadOffsetXY(&g_picwickBadgeRects[11], 1, 0x181, 0xA1);

    if (state->tab == PICWICK_TAB_OPTIONS) {
        DrawQuadOffsetXY(&g_picwickBadgeRects[12], 1, 0xB9, 0xC9);
        DrawQuadOffsetXY(&g_picwickBadgeRects[14], 1, 0xB9, 0xE1);
    } else {
        DrawQuadOffsetXY(&g_picwickBadgeRects[12], 1, 0xB9, 0xC9);
        DrawQuadOffsetXY(&g_picwickBadgeRects[13], 1, 0xB9, 0xE1);
        DrawQuadOffsetXY(&g_picwickBadgeRects[14], 1, 0xB9, 0xF9);
    }

    SetFontAtlas(0);
    if (state->tab == PICWICK_TAB_OPTIONS) {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->changeReturnPrompt, 0x1E6173FF);
    } else {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->shopPrompt, 0x1E6173FF);
    }
}

/**
 * @note Address: 0x8005EA24
 * @note Size: 0x46C
 *
 * Draws the Picwick screen's OPTIONS tab, faded by its accumulator at
 * state + 0x2C: the tab's header quads (the tab strip sheet), three framed
 * rows with their end caps, the title and the bars; with the cursor row at 4
 * (state + 0x7E5) the controller diagram, its six button icons taken from
 * the controller layout table in front of the grid positions (six bytes per
 * controller layout, the save slot's); each of the fifteen volume ticks fades
 * with its own accumulator at state + 0x54; and, while the highlighted row
 * is one of the first four with the state byte at +0x7DF at 6, the row's
 * description.
 */
void DrawPicwickOptionsTab(PicwickScreen *state) {
    SaveSlotData *saveSlot = g_currentSaveSlot;
    u32 color;
    s32 i;
    TexturedRect *capRight;
    TexturedRect *capLeft;

    color = (u8) (s32) (255.0f * state->tabPanels[2].level) | 0xFFFF0000 | 0xFF00;
    BindActorShapeColoredQuads(g_actorTable[5]);
    DrawColoredQuad(&g_picwickTabRects[6], 1, color);
    DrawColoredQuad(&g_picwickTabRects[9], 1, color);
    DrawColoredQuad(&g_picwickTabRects[42], 1, color);
    DrawColoredQuad(&g_picwickTabRects[43], 1, color);

    BindActorShapeColoredQuads(g_actorTable[4]);
    capLeft = &g_picwickFrameRects[0x30];
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0xBD, 0x22E, 0xDD);
    capRight = &g_picwickFrameRects[0x31];
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0xBD);
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0xFC, 0x22E, 0x11C);
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0xFC);
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0x13E, 0x22E, 0x15E);
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0x13E);
    DrawColoredQuad(&g_picwickFrameRects[0x32], 1, color);
    DrawColoredQuad(&g_picwickFrameRects[0x34], 1, color);
    for (i = 0x36; i < 0x46; i++) {
        DrawColoredQuad(&g_picwickFrameRects[i], 1, color);
    }

    if (state->optionRow == PICWICK_OPTION_CONTROLLER) {
        u8 icon;

        for (i = 0x58; i < 0x5B; i++) {
            DrawColoredQuad(&g_picwickFrameRects[i], 1, color);
        }
        icon = g_picwickControllerIcons[saveSlot->controllerLayout][0];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x40, 0x16F);
        icon = g_picwickControllerIcons[saveSlot->controllerLayout][1];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x40, 0x185);
        icon = g_picwickControllerIcons[saveSlot->controllerLayout][2];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0xFC, 0x16F);
        icon = g_picwickControllerIcons[saveSlot->controllerLayout][3];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0xFC, 0x185);
        icon = g_picwickControllerIcons[saveSlot->controllerLayout][4];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x1B8, 0x16F);
        icon = g_picwickControllerIcons[saveSlot->controllerLayout][5];
        DrawColoredQuadOffset(&g_picwickFrameRects[icon + 0x5B], 1, color, 0x1B8, 0x185);
    }

    {
        s32 tick;

        for (tick = 0; tick < 0xF; tick++) {
            DrawColoredQuad(&g_picwickFrameRects[0x49 + tick], 1, (u8) (s32) (255.0f * (state->tabPanels[2].level * state->optionTicks[tick].level)) | 0xFFFF0000 | 0xFF00);
        }
    }

    if (state->mode == PICWICK_MODE_OPTIONS && state->optionRow < PICWICK_OPTION_CONTROLLER) {
        SetFontAtlas(0);
        DrawMultilineText(0x41, 0x174, 0x12, 0x14, 1, (&g_activeVsSetupStringTable->optionsStereoMonoDesc)[state->optionRow], state->tabPanels[2].alpha | 0x7D0000 | 0xFC00);
    }
}

/**
 * @note Address: 0x8005E73C
 * @note Size: 0x2E8
 *
 * Draws the Picwick screen's FROGS tab, faded by its panel level: the tab's
 * two header quads, one icon per grown frog (its growth picks the icon row),
 * scaled about its animated centre, and, in mode 4, the name and bio of the
 * party frog under the cursor, or in mode 5 those of the grid frog under the
 * cursor; the bio is indented past the name's width (ComputeTextLineWidth).
 */
void DrawPicwickFrogsTab(PicwickScreen *state) {
    SaveSlotData *saveSlot = g_currentSaveSlot;
    s32 i;
    u32 backdropColor;

    backdropColor = (u8) (s32) (255.0f * state->tabPanels[0].level) | 0xFFFF0000 | 0xFF00;
    BindActorShapeColoredQuads(g_actorTable[5]);
    DrawColoredQuad(&g_picwickTabRects[4], 1, backdropColor);
    DrawColoredQuad(&g_picwickTabRects[39], 1, backdropColor);

    BindActorShapeColoredQuads(g_actorTable[4]);

    for (i = 0; i < 0xD; i++) {
        u8 count = saveSlot->frogGrowth[i];

        if (count != 0) {
            s32 cx = (28.0f + state->frogX[i].current);
            s32 cy = (24.0f + state->frogY[i].current);
            s32 hw = (28.0f * state->frogScale[i].current);
            s32 hh = (24.0f * state->frogScale[i].current);
            s32 rectIdx = i + 3 + (count - 1) * 0xF;

            DrawColoredQuadAtCorners(&g_picwickFrameRects[rectIdx], 1, backdropColor,
                cx - hw, cy - hh, cx + hw, cy + hh);
        }
    }

    SetFontAtlas(0);

    if (state->mode == PICWICK_MODE_FROG_PARTY && saveSlot->partyFrogs[state->partyCursor] != 0) {
        DrawMultilineText(0x41, 0x174, 0x12, 0x17, 0, (g_activeFrogRosterTable + saveSlot->partyFrogs[state->partyCursor])[-1].name,
            state->tabPanels[0].alpha | 0xFA420000 | 0x9500);
        DrawMultilineTextWithIndent(ComputeTextLineWidth((g_activeFrogRosterTable + saveSlot->partyFrogs[state->partyCursor])[-1].name) + 0x55,
            0x174, 0x12, 0x17, 1, (g_activeFrogRosterTable + saveSlot->partyFrogs[state->partyCursor])[-1].bio,
            state->tabPanels[0].alpha | 0x7D0000 | 0xFC00, 0x41);
    }

    if (state->mode == PICWICK_MODE_FROG_GRID && saveSlot->frogGrowth[state->frogCursor] != 0) {
        DrawMultilineText(0x41, 0x174, 0x12, 0x15, 0, g_activeFrogRosterTable[state->frogCursor].name,
            state->tabPanels[0].alpha | 0xFA420000 | 0x9500);
        DrawMultilineTextWithIndent(ComputeTextLineWidth(g_activeFrogRosterTable[state->frogCursor].name) + 0x55,
            0x174, 0x12, 0x17, 1, g_activeFrogRosterTable[state->frogCursor].bio,
            state->tabPanels[0].alpha | 0x7D0000 | 0xFC00, 0x41);
    }
}

/**
 * @note Address: 0x8005E240
 * @note Size: 0x4FC
 *
 * Draws the Picwick screen's ITEMS tab, faded by its accumulator at
 * state + 0x24: the tab's two header quads, then one icon per stocked item
 * the save slot holds (18 of them, the held item skipped and drawn after the
 * rest so it sits on top), each scaled about its animated centre and, for
 * the first 17, followed by its two-digit count placed from the grid
 * positions; then the up-to-five pending item markers that are moving; and
 * finally the name and description of the item under the cursor (the
 * stocked one in mode 2, the one in the held slot in mode 3).
 */
void DrawPicwickItemsTab(PicwickScreen *screen) {
    SaveSlotData *saveSlot = g_currentSaveSlot;
    u8 *state = (u8 *) screen;
    u32 color;
    s32 i;

    color = (u8) (s32) (255.0f * screen->tabPanels[1].level) | 0xFFFF0000 | 0xFF00;
    BindActorShapeColoredQuads(g_actorTable[5]);
    DrawColoredQuad(&g_picwickTabRects[5], 1, color);
    DrawColoredQuad(&g_picwickTabRects[0x28], 1, color);

    for (i = 0; i < 0x12; i++) {
        u8 count = saveSlot->itemCounts[i];

        if (count != 0 && i != screen->itemCursor) {
            u32 tens = count / 10;
            u32 ones = count % 10;
            s32 cx = (24.0f + screen->itemX[i].current);
            s32 cy = (24.0f + screen->itemY[i].current);
            s32 half = (24.0f * screen->itemScale[i].current);

            DrawColoredQuadAtCorners(&g_picwickTabRects[i + 0xB], 1, color, cx - half, cy - half, cx + half, cy + half);
            if (i < 0x11) {
                if ((s32) tens != 0) {
                    DrawColoredQuadOffset(&g_picwickTabRects[tens + 0x1D], 1, color, g_picwickLayout.items[i].x + 0x37, g_picwickLayout.items[i].y + 0x14);
                }
                DrawColoredQuadOffset(&g_picwickTabRects[ones + 0x1D], 1, color, g_picwickLayout.items[i].x + 0x47, g_picwickLayout.items[i].y + 0x14);
            }
        }
    }

    /* The item under the cursor goes on top. */
    {
        u8 count;

        i = screen->itemCursor;
        count = saveSlot->itemCounts[i];

        if (count != 0) {
            u32 tens = count / 10;
            u32 ones = count % 10;
            s32 cx = (24.0f + screen->itemX[i].current);
            s32 cy = (24.0f + screen->itemY[i].current);
            s32 half = (24.0f * screen->itemScale[i].current);

            DrawColoredQuadAtCorners(&g_picwickTabRects[i + 0xB], 1, color, cx - half, cy - half, cx + half, cy + half);
            if (i < 0x11) {
                if ((s32) tens != 0) {
                    DrawColoredQuadOffset(&g_picwickTabRects[tens + 0x1D], 1, color, g_picwickLayout.items[i].x + 0x37, g_picwickLayout.items[i].y + 0x14);
                }
                DrawColoredQuadOffset(&g_picwickTabRects[ones + 0x1D], 1, color, g_picwickLayout.items[i].x + 0x47, g_picwickLayout.items[i].y + 0x14);
            }
        }
    }

    for (i = screen->stockCount; i < 5; i++) {
        u8 marker = state[offsetof(PicwickScreen, stockMarkers) + i]; /* stockMarkers[i]; the typed form changes the addressing */

        if (marker != 0 && (screen->stockX[i].current != screen->stockX[i].target || screen->stockY[i].current != screen->stockY[i].target)) {
            DrawColoredQuadOffset(&g_picwickTabRects[marker + 0xA], 1, color, screen->stockX[i].current, screen->stockY[i].current);
        }
    }

    SetFontAtlas(0);
    if (screen->mode == PICWICK_MODE_ITEM_STOCK) {
        u8 item = saveSlot->stockedItems[screen->stockCursor];

        if (item != 0) {
            DrawMultilineText(0x41, 0x174, 0x12, 0x15, 0, g_activeStockedItemTable[item - 1].name, screen->tabPanels[1].alpha | 0xFA420000 | 0x9500);
            DrawMultilineText(0x41, 0x189, 0x12, 0x15, 0, g_activeStockedItemTable[saveSlot->stockedItems[screen->stockCursor] - 1].desc, screen->tabPanels[1].alpha | 0x7D0000 | 0xFC00);
        }
    }
    if (screen->mode == PICWICK_MODE_ITEM_GRID) {
        u8 held = screen->itemCursor;

        if (saveSlot->itemCounts[held] != 0) {
            DrawMultilineText(0x41, 0x174, 0x12, 0x17, 0, g_activeStockedItemTable[held].name, screen->tabPanels[1].alpha | 0xFA420000 | 0x9500);
            DrawMultilineText(0x41, 0x189, 0x12, 0x17, 0, g_activeStockedItemTable[screen->itemCursor].desc, screen->tabPanels[1].alpha | 0x7D0000 | 0xFC00);
        }
    }
}

#pragma dont_inline on

/**
 * @note Address: 0x8005E0DC
 * @note Size: 0x164
 *
 * The Picwick screen's backdrop: three texture sheets drawn one after the
 * other. The first sheet (render slot 4) gets the two header quads and the
 * big panel (corners 100,167 to 540,439); the second (slot 5) the four
 * tab-strip quads; the third (slot 6) one badge placed at (270, 426). `state`
 * is not read.
 */
void DrawPicwickScreenBackdrop(PicwickScreen *state) {
    s32 i;

    BindActorShapeQuads(g_actorTable[4]);
    for (i = 0; i < 2; i++) {
        DrawQuad(&g_picwickFrameRects[i], 1);
    }
    DrawQuadAtCorners(&g_picwickFrameRects[2], 1, 0x64, 0xA7, 0x21C, 0x1B7);

    BindActorShapeQuads(g_actorTable[5]);
    for (i = 0; i < 4; i++) {
        DrawQuad(&g_picwickTabRects[i], 1);
    }

    BindActorShapeQuads(g_actorTable[6]);
    DrawQuadOffsetXY(&g_picwickBadgeRects[17], 1, 0x10E, 0x1AA);
}

#pragma dont_inline reset

/* The stocked item badges at the stock icons. */
static inline void DrawPicwickStockBadges(PicwickScreen *state, SaveSlotData *saveSlot) {
    s32 i;

    for (i = 0; i < 5; i++) {
        u8 count = saveSlot->stockedItems[i];

        if (count != 0) {
            DrawQuadOffsetXY(&g_picwickTabRects[count + 0xA], 1, state->stockX[i].current, state->stockY[i].current);
        }
    }
}

/* The party frog badges at the party icons. */
static inline void DrawPicwickPartyBadges(PicwickScreen *state, SaveSlotData *saveSlot) {
    s32 i;

    for (i = 0; i < 3; i++) {
        u8 count = saveSlot->partyFrogs[i];

        if (count != 0) {
            DrawQuadOffsetXY(&g_picwickFrameRects[count + 0x20], 1, state->partyX[i].current, state->partyY[i].current);
        }
    }
}

/**
 * @note Address: 0x8005DD34
 * @note Size: 0x3A8
 *
 * Draws the Picwick screen: a flat background, the backdrop, each tab
 * panel while it is faded in (FROGS, ITEMS, OPTIONS), the stocked item
 * badges at the stock icons, the party frog badges at the party icons, the
 * three tab highlights, the cursor while it is faded in, the selection
 * window while X is held, the options cursor while the cursor is faded
 * out, and the screen fades.
 */
void DrawPicwickScreenFrame(PicwickScreen *state) {
    SaveSlotData *saveSlot;
    s32 x;
    TexturedRect *tab;
    Actor *slotActor;
    s32 i;

    ResetRenderState();
    SetScreenRenderState();
    DrawFullscreenGradientQuad((s32) 0xE8961DFF, (s32) 0xE8961DFF);

    DrawPicwickScreenBackdrop(state);

    if (state->tabPanels[0].alpha != 0) {
        DrawPicwickFrogsTab(state);
    }
    if (state->tabPanels[1].alpha != 0) {
        DrawPicwickItemsTab(state);
    }
    if (state->tabPanels[2].alpha != 0) {
        DrawPicwickOptionsTab(state);
    }

    saveSlot = g_currentSaveSlot;
    slotActor = g_actorTable[5];
    BindActorPrimitiveQuads(slotActor);
    DrawPicwickStockBadges(state, saveSlot);

    BindActorPrimitiveQuads(g_actorTable[4]);
    DrawPicwickPartyBadges(state, saveSlot);

    slotActor = g_actorTable[5];
    BindActorPrimitiveColoredQuads(slotActor);
    tab = &g_picwickTabRects[41];
    for (i = 0, x = 0x17; i < 3; i++, x += 0xC4) {
        u32 color = ((u8) (s32) (255.0f * state->tabIcons[i].level)) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(tab, 1, color, x, 0x18);
    }

    if (state->cursorFade.alpha != 0) {
        u32 color = ((u8) (s32) (255.0f * state->cursorFade.level)) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[10], 1, color,
            state->cursorX.current, state->cursorY.current);
    }

    if (state->selectionWindow) {
        DrawPicwickSelectionWindow(state);
    }

    slotActor = g_actorTable[5];
    BindActorPrimitiveColoredQuads(slotActor);
    if (state->cursorFade.alpha < 0xFF) {
        u32 color = ((u8) (s32) (255.0f * (1.0f - state->cursorFade.level))) | 0xFFFF0000 | 0xFF00;

        DrawColoredQuadOffset(&g_picwickTabRects[44], 1, color,
            state->optionCursorX.current, state->optionCursorY.current);
    }

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}

/* Sends the cursor to the item under itemCursor at `rate`. */
static inline void MovePicwickCursorToItem(PicwickScreen *state, f32 rate) {
    state->cursorX.target = (g_picwickLayout.items[state->itemCursor].x + 0x1A);
    state->cursorX.rate = rate;
    state->cursorY.target = (g_picwickLayout.items[state->itemCursor].y + 0x10);
    state->cursorY.rate = rate;
}

/* Grows the item under itemCursor, sends the cursor to it at `rate` and
 * plays the move sound. */
static inline void HighlightPicwickItem(PicwickScreen *state, f32 rate) {
    state->itemScale[state->itemCursor].target = 1.2f;
    state->itemScale[state->itemCursor].rate = 0.3f;
    MovePicwickCursorToItem(state, rate);
    PlayUISound(SFX_MENU_CHANGE);
}

/* Sends the cursor to the frog under frogCursor at `rate`. */
static inline void MovePicwickCursorToFrog(PicwickScreen *state, f32 rate) {
    state->cursorX.target = (g_picwickLayout.frogs[state->frogCursor].x + 0x1A);
    state->cursorX.rate = rate;
    state->cursorY.target = (g_picwickLayout.frogs[state->frogCursor].y + 0x10);
    state->cursorY.rate = rate;
}

/* Grows the frog under frogCursor, sends the cursor to it at `rate` and
 * plays the move sound. */
static inline void HighlightPicwickFrog(PicwickScreen *state, f32 rate) {
    state->frogScale[state->frogCursor].target = 1.2f;
    state->frogScale[state->frogCursor].rate = 0.3f;
    MovePicwickCursorToFrog(state, rate);
    PlayUISound(SFX_MENU_CHANGE);
}

/**
 * @note Address: 0x8005B898
 * @note Size: 0x249C
 *
 * The Picwick screen's per-frame input handling (GAME_STATE_PICWICK), called by
 * UpdatePicwickScreenFrame with player 0's pad. The stick repeats as
 * d-pad presses, then the mode runs:
 *  - 0: idle;
 *  - 1: the tab bar - LEFT/RIGHT move the tab cursor, A opens the tab
 *    under it, DOWN enters the open tab (FROGS -> 4, ITEMS -> 2 or 3,
 *    OPTIONS -> 6);
 *  - 2/3: the ITEMS tab's stock and item grid - A unstocks or stocks an
 *    item;
 *  - 4/5: the FROGS tab's party and frog grid - A takes a frog out of or
 *    into the party (a frog joins only when grown past 2);
 *  - 6: the OPTIONS tab - sound mode, BGM and SE volume, the second
 *    toggle and the controller layout, edited in the save slot directly.
 * In every mode except idle, B leaves for the shop (when the shop opened
 * the screen) or the world hub, and holding X shows the selection window
 * and ignores the other buttons. Moving the cursor retargets cursorX and
 * cursorY at a rate of 0.4.
 */
void UpdatePicwickMenuGrid(PicwickScreen *state, PadSlot *pad) {
    u32 held;
    SaveSlotData *saveSlot;
    u32 inputBits;
    s8 stickX, stickY;
    u8 mode;

    saveSlot = g_currentSaveSlot;
    inputBits = pad->trg;
    held = pad->held;

    stickX = pad->prevStickX;
    if (stickX < -PAD_STICK_THRESHOLD) {
        if (state->stickRepeatX == 0) {
            inputBits |= PAD_BUTTON_LEFT;
        }
        state->stickRepeatX += stickX + PAD_STICK_THRESHOLD;
    } else if (stickX > PAD_STICK_THRESHOLD) {
        if (state->stickRepeatX == 0) {
            inputBits |= PAD_BUTTON_RIGHT;
        }
        state->stickRepeatX += stickX - PAD_STICK_THRESHOLD;
    } else {
        state->stickRepeatX = 0;
    }

    stickY = pad->prevStickY;
    if (stickY < -PAD_STICK_THRESHOLD) {
        if (state->stickRepeatY == 0) {
            inputBits |= PAD_BUTTON_DOWN;
        }
        state->stickRepeatY += stickY + PAD_STICK_THRESHOLD;
    } else if (stickY > PAD_STICK_THRESHOLD) {
        if (state->stickRepeatY == 0) {
            inputBits |= PAD_BUTTON_UP;
        }
        state->stickRepeatY += stickY - PAD_STICK_THRESHOLD;
    } else {
        state->stickRepeatY = 0;
    }

    if (state->stickRepeatX < -500) {
        inputBits |= PAD_BUTTON_LEFT;
        state->stickRepeatX += 200;
    } else if (state->stickRepeatX > 500) {
        inputBits |= PAD_BUTTON_RIGHT;
        state->stickRepeatX -= 200;
    }

    if (state->stickRepeatY < -500) {
        inputBits |= PAD_BUTTON_DOWN;
        state->stickRepeatY += 200;
    } else if (state->stickRepeatY > 500) {
        inputBits |= PAD_BUTTON_UP;
        state->stickRepeatY -= 200;
    }

    mode = state->mode;
    switch (mode) {
    case PICWICK_MODE_IDLE: /* idle - PAD_BUTTON_B (below) is what leaves this state */
        break;

    case PICWICK_MODE_TAB_BAR: /* tab bar: LEFT/RIGHT highlight a tab, A commits it, DOWN enters it */
        state->selectionWindow = ((held & PAD_BUTTON_X) != 0);
        if (!state->selectionWindow) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(SFX_PANEL_CLOSE);
                state->mode = PICWICK_MODE_IDLE;
                if (g_picwickFromShop != 0) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                state->tab = state->tabCursor;
                PlayUISound(SFX_MENU_SELECT);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                u8 tab = state->tab;
                switch (tab) {
                case PICWICK_TAB_FROGS: {
                    f32 rate = 0.4f;
                    f32 resetX = 1.2f;
                    f32 resetY = 0.3f;
                    state->partyCursor = (state->partyCount - 1);
                    state->mode = PICWICK_MODE_FROG_PARTY;
                    state->cursorX.target = (g_picwickLayout.party[state->partyCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.party[state->partyCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    state->frogScale[state->frogCursor].target = resetX;
                    state->frogScale[state->frogCursor].rate = resetY;
                    break;
                }
                case PICWICK_TAB_ITEMS:
                    if (state->stockCount != 0) {
                        f32 rate = 0.4f;
                        state->stockCursor = (state->stockCount - 1);
                        state->mode = PICWICK_MODE_ITEM_STOCK;
                        state->cursorX.target = (g_picwickLayout.stock[state->stockCursor].x + 0x1A);
                        state->cursorX.rate = rate;
                        state->cursorY.target = (g_picwickLayout.stock[state->stockCursor].y + 0x10);
                        state->cursorY.rate = rate;
                    } else {
                        f32 rate = 0.4f;
                        state->mode = PICWICK_MODE_ITEM_GRID;
                        MovePicwickCursorToItem(state, rate);
                        state->itemScale[state->itemCursor].target = 1.2f;
                        state->itemScale[state->itemCursor].rate = 0.3f;
                    }
                    break;
                case PICWICK_TAB_OPTIONS:
                    state->mode = PICWICK_MODE_OPTIONS;
                    break;
                }
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (state->tabCursor != PICWICK_TAB_FROGS) {
                    f32 rate = 0.4f;
                    state->tabCursor--;
                    state->cursorX.target = (g_picwickLayout.tabs[state->tabCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.tabs[state->tabCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    PlayUISound(SFX_MENU_CURSOR);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (state->tabCursor < 2) {
                    f32 rate = 0.4f;
                    state->tabCursor++;
                    state->cursorX.target = (g_picwickLayout.tabs[state->tabCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.tabs[state->tabCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    PlayUISound(SFX_MENU_CURSOR);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
        }
        break;

    case PICWICK_MODE_ITEM_STOCK: /* ITEMS: the stock */
        state->selectionWindow = ((held & PAD_BUTTON_X) != 0);
        if (!state->selectionWindow) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(SFX_PANEL_CLOSE);
                state->mode = PICWICK_MODE_IDLE;
                if (g_picwickFromShop != 0) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_UP) {
                f32 rate = 0.4f;
                state->mode = PICWICK_MODE_TAB_BAR;
                state->tabCursor = PICWICK_TAB_ITEMS;
                state->cursorX.target = (g_picwickLayout.tabs[state->tabCursor].x + 0x1A);
                state->cursorX.rate = rate;
                state->cursorY.target = (g_picwickLayout.tabs[state->tabCursor].y + 0x10);
                state->cursorY.rate = rate;
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                f32 rate = 0.4f;
                state->mode = PICWICK_MODE_ITEM_GRID;
                MovePicwickCursorToItem(state, rate);
                state->itemScale[state->itemCursor].target = 1.2f;
                state->itemScale[state->itemCursor].rate = 0.3f;
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                /* Unstock the item under the cursor: the later stock slots close
                 * the gap, the item slides back to its grid place (or the slot
                 * empties when none are held), and its count goes up (to 99). */
                s32 cursor;
                s32 pickedIdx = saveSlot->stockedItems[state->stockCursor] - 1;
                u8 stock;

                state->stockCount--;

                /* Close the gap: each later item moves up a slot and slides
                 * there from its old position. */
                for (cursor = state->stockCursor; cursor < state->stockCount; cursor++) {
                    f32 rate = 0.4f;

                    saveSlot->stockedItems[cursor] = saveSlot->stockedItems[cursor + 1];
                    state->stockX[cursor].current = state->stockX[cursor].target = g_picwickLayout.stock[cursor + 1].x;
                    state->stockY[cursor].current = state->stockY[cursor].target = g_picwickLayout.stock[cursor + 1].y;
                    state->stockX[cursor].target = g_picwickLayout.stock[cursor].x;
                    state->stockX[cursor].rate = rate;
                    state->stockY[cursor].target = g_picwickLayout.stock[cursor].y;
                    state->stockY[cursor].rate = rate;
                }

                if (saveSlot->itemCounts[pickedIdx] != 0) {
                    f32 rate = 0.4f;
                    state->stockMarkers[cursor] = (pickedIdx + 1);
                    state->stockX[cursor].current = state->stockX[cursor].target = g_picwickLayout.stock[cursor].x;
                    state->stockY[cursor].current = state->stockY[cursor].target = g_picwickLayout.stock[cursor].y;
                    state->stockX[cursor].target = g_picwickLayout.items[pickedIdx].x;
                    state->stockX[cursor].rate = rate;
                    state->stockY[cursor].target = g_picwickLayout.items[pickedIdx].y;
                    state->stockY[cursor].rate = rate;
                } else {
                    f32 rate = 0.4f;
                    state->stockMarkers[cursor] = 0;
                    state->itemX[pickedIdx].current = state->itemX[pickedIdx].target = g_picwickLayout.stock[cursor].x;
                    state->itemY[pickedIdx].current = state->itemY[pickedIdx].target = g_picwickLayout.stock[cursor].y;
                    state->itemX[pickedIdx].target = g_picwickLayout.items[pickedIdx].x;
                    state->itemX[pickedIdx].rate = rate;
                    state->itemY[pickedIdx].target = g_picwickLayout.items[pickedIdx].y;
                    state->itemY[pickedIdx].rate = rate;
                }

                saveSlot->stockedItems[state->stockCount] = 0;
                stock = saveSlot->itemCounts[pickedIdx];
                if (stock < 99) {
                    saveSlot->itemCounts[pickedIdx] = stock + 1;
                }

                if (state->stockCount == 0) {
                    f32 rate = 0.4f;
                    state->mode = PICWICK_MODE_ITEM_GRID;
                    MovePicwickCursorToItem(state, rate);
                    state->itemScale[state->itemCursor].target = 1.2f;
                    state->itemScale[state->itemCursor].rate = 0.3f;
                    PlayUISound(SFX_MENU_CHANGE);
                } else if (state->stockCursor >= state->stockCount) {
                    f32 rate = 0.4f;
                    state->stockCursor--;
                    state->cursorX.target = (g_picwickLayout.stock[state->stockCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.stock[state->stockCursor].y + 0x10);
                    state->cursorY.rate = rate;
                }
                PlayUISound(SFX_MENU_SELECT);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (state->stockCursor != 0) {
                    f32 rate = 0.4f;
                    state->stockCursor--;
                    state->cursorX.target = (g_picwickLayout.stock[state->stockCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.stock[state->stockCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    PlayUISound(SFX_MENU_CHANGE);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (state->stockCursor < (state->stockCount - 1)) {
                    f32 rate = 0.4f;
                    state->stockCursor++;
                    state->cursorX.target = (g_picwickLayout.stock[state->stockCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.stock[state->stockCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    PlayUISound(SFX_MENU_CHANGE);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
        }
        break;

    case PICWICK_MODE_ITEM_GRID: /* ITEMS: the item grid */
        state->selectionWindow = ((held & PAD_BUTTON_X) != 0);
        if (!state->selectionWindow) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(SFX_PANEL_CLOSE);
                state->mode = PICWICK_MODE_IDLE;
                if (g_picwickFromShop != 0) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
                return;
            }
            if ((inputBits & PAD_BUTTON_UP) && state->itemCursor < 5) {
                /* Back up to the stock (or the tab bar when nothing is stocked),
                 * shrinking every item icon back to full size. */
                int i;
                f32 origin = 1.0f;
                f32 rate = 0.4f;
                for (i = 0; i < 17; i++) {
                    state->itemScale[i].target = origin;
                    state->itemScale[i].rate = rate;
                }
                {
                    f32 rate = 0.4f;
                    if (state->stockCount != 0) {
                        state->stockCursor = (state->stockCount - 1);
                        state->mode = PICWICK_MODE_ITEM_STOCK;
                        state->cursorX.target = (g_picwickLayout.stock[state->stockCursor].x + 0x1A);
                        state->cursorX.rate = rate;
                        state->cursorY.target = (g_picwickLayout.stock[state->stockCursor].y + 0x10);
                        state->cursorY.rate = rate;
                    } else {
                        state->mode = PICWICK_MODE_TAB_BAR;
                        state->tabCursor = PICWICK_TAB_ITEMS;
                        state->cursorX.target = (g_picwickLayout.tabs[state->tabCursor].x + 0x1A);
                        state->cursorX.rate = rate;
                        state->cursorY.target = (g_picwickLayout.tabs[state->tabCursor].y + 0x10);
                        state->cursorY.rate = rate;
                    }
                }
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                /* Stock the item under the cursor: it slides from its grid
                 * place into the next stock slot. */
                if (state->itemCursor > 0x10) {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                    return;
                }
                if (state->stockCount < 5 && saveSlot->itemCounts[state->itemCursor] != 0) {
                    f32 rate = 0.4f;
                    saveSlot->stockedItems[state->stockCount] = state->itemCursor + 1;
                    saveSlot->itemCounts[state->itemCursor]--;
                    state->stockX[state->stockCount].current = state->stockX[state->stockCount].target = g_picwickLayout.items[state->itemCursor].x;
                    state->stockY[state->stockCount].current = state->stockY[state->stockCount].target = g_picwickLayout.items[state->itemCursor].y;
                    state->stockX[state->stockCount].target = g_picwickLayout.stock[state->stockCount].x;
                    state->stockX[state->stockCount].rate = rate;
                    state->stockY[state->stockCount].target = g_picwickLayout.stock[state->stockCount].y;
                    state->stockY[state->stockCount].rate = rate;
                    state->stockCount++;
                    PlayUISound(SFX_MENU_SELECT);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
            /* UP and DOWN move a row of five; the last row holds 0x10 and
             * 0x11. The icon left behind shrinks back and the new one grows. */
            if (inputBits & PAD_BUTTON_UP) {
                if (state->itemCursor > 4) {
                    f32 rate = 0.4f;
                    state->itemScale[state->itemCursor].target = 1.0f;
                    state->itemScale[state->itemCursor].rate = rate;
                    state->itemCursor = (state->itemCursor < 0x11) ? state->itemCursor - 5 : 0xE;
                    HighlightPicwickItem(state, rate);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                if (state->itemCursor < 0xF) {
                    f32 rate = 0.4f;
                    state->itemScale[state->itemCursor].target = 1.0f;
                    state->itemScale[state->itemCursor].rate = rate;
                    if (state->itemCursor < 0xC) {
                        state->itemCursor += 5;
                    } else if (state->itemCursor == 0xC) {
                        state->itemCursor = 0x10;
                    } else {
                        state->itemCursor = 0x11;
                    }
                    HighlightPicwickItem(state, rate);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (state->itemCursor != 0) {
                    f32 rate = 0.4f;
                    state->itemScale[state->itemCursor].target = 1.0f;
                    state->itemScale[state->itemCursor].rate = rate;
                    state->itemCursor--;
                    HighlightPicwickItem(state, rate);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (state->itemCursor < 0x11) {
                    f32 rate = 0.4f;
                    state->itemScale[state->itemCursor].target = 1.0f;
                    state->itemScale[state->itemCursor].rate = rate;
                    state->itemCursor++;
                    HighlightPicwickItem(state, rate);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
        }
        break;

    case PICWICK_MODE_FROG_PARTY: /* FROGS: the party */
        state->selectionWindow = ((held & PAD_BUTTON_X) != 0);
        if (!state->selectionWindow) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(SFX_PANEL_CLOSE);
                state->mode = PICWICK_MODE_IDLE;
                if (g_picwickFromShop != 0) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                if (state->partyCount > 1) {
                    s32 last = saveSlot->partyFrogs[state->partyCursor] - 1;
                    s32 i;

                    saveSlot->frogGrowth[last] = FROG_GROWTH_FROG;
                    state->partyCount--;

                    /* Close the gap: each later frog moves up a slot and
                     * slides there from its old position. */
                    for (i = state->partyCursor; i < state->partyCount; i++) {
                        f32 rate = 0.4f;

                        saveSlot->partyFrogs[i] = saveSlot->partyFrogs[i + 1];
                        state->partyX[i].current = state->partyX[i].target = g_picwickLayout.party[i + 1].x;
                        state->partyY[i].current = state->partyY[i].target = g_picwickLayout.party[i + 1].y;
                        state->partyX[i].target = g_picwickLayout.party[i].x;
                        state->partyX[i].rate = rate;
                        state->partyY[i].target = g_picwickLayout.party[i].y;
                        state->partyY[i].rate = rate;
                    }

                    {
                        f32 rate = 0.4f;

                        state->frogX[last].current = state->frogX[last].target = g_picwickLayout.party[state->partyCursor].x;
                        state->frogY[last].current = state->frogY[last].target = g_picwickLayout.party[state->partyCursor].y;
                        state->frogX[last].target = g_picwickLayout.frogs[last].x;
                        state->frogX[last].rate = rate;
                        state->frogY[last].target = g_picwickLayout.frogs[last].y;
                        state->frogY[last].rate = rate;
                        saveSlot->partyFrogs[i] = 0;
                        PlayUISound(SFX_MENU_SELECT);

                        if (state->partyCursor >= state->partyCount) {
                            state->partyCursor--;
                            state->cursorX.target = (g_picwickLayout.party[state->partyCursor].x + 0x1A);
                            state->cursorX.rate = rate;
                            state->cursorY.target = (g_picwickLayout.party[state->partyCursor].y + 0x10);
                            state->cursorY.rate = rate;
                            PlayUISound(SFX_MENU_CHANGE);
                        }
                        return;
                    }
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                    return;
                }
            }
            if (inputBits & PAD_BUTTON_UP) {
                /* UP returns to the tab bar on the FROGS tab; DOWN enters
                 * the frog grid. */
                f32 rate = 0.4f;
                state->mode = PICWICK_MODE_TAB_BAR;
                state->tabCursor = PICWICK_TAB_FROGS;
                state->cursorX.target = (g_picwickLayout.tabs[state->tabCursor].x + 0x1A);
                state->cursorX.rate = rate;
                state->cursorY.target = (g_picwickLayout.tabs[state->tabCursor].y + 0x10);
                state->cursorY.rate = rate;
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                f32 rate = 0.4f;
                state->mode = PICWICK_MODE_FROG_GRID;
                state->cursorX.target = (g_picwickLayout.items[state->frogCursor].x + 0x1A);
                state->cursorX.rate = rate;
                state->cursorY.target = (g_picwickLayout.items[state->frogCursor].y + 0x10);
                state->cursorY.rate = rate;
                state->frogScale[state->frogCursor].target = 1.2f;
                state->frogScale[state->frogCursor].rate = 0.3f;
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (state->partyCursor != 0) {
                    f32 rate = 0.4f;
                    state->partyCursor--;
                    state->cursorX.target = (g_picwickLayout.party[state->partyCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.party[state->partyCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    PlayUISound(SFX_MENU_CHANGE);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (state->partyCursor < (state->partyCount - 1)) {
                    f32 rate = 0.4f;
                    state->partyCursor++;
                    state->cursorX.target = (g_picwickLayout.party[state->partyCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.party[state->partyCursor].y + 0x10);
                    state->cursorY.rate = rate;
                    PlayUISound(SFX_MENU_CHANGE);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
        }
        break;

    case PICWICK_MODE_FROG_GRID: /* FROGS: the frog grid */
        state->selectionWindow = ((held & PAD_BUTTON_X) != 0);
        if (!state->selectionWindow) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(SFX_PANEL_CLOSE);
                state->mode = PICWICK_MODE_IDLE;
                if (g_picwickFromShop != 0) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
                return;
            }
            if ((inputBits & PAD_BUTTON_UP) && state->frogCursor < 5) {
                /* Back up to the party, shrinking the icons back to full size. */
                int i;
                f32 origin = 1.0f;
                f32 rate = 0.4f;
                for (i = 0; i < 13; i++) {
                    state->itemScale[i].target = origin;
                    state->itemScale[i].rate = rate;
                }
                {
                    f32 rate = 0.4f;
                    state->partyCursor = (state->partyCount - 1);
                    state->mode = PICWICK_MODE_FROG_PARTY;
                    state->cursorX.target = (g_picwickLayout.party[state->partyCursor].x + 0x1A);
                    state->cursorX.rate = rate;
                    state->cursorY.target = (g_picwickLayout.party[state->partyCursor].y + 0x10);
                    state->cursorY.rate = rate;
                }
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & PAD_BUTTON_A) {
                if (state->partyCount < 3 && saveSlot->frogGrowth[state->frogCursor] > FROG_GROWTH_TADPOLE) {
                    f32 rate = 0.4f;

                    saveSlot->partyFrogs[state->partyCount] = state->frogCursor + 1;
                    saveSlot->frogGrowth[state->frogCursor] = FROG_GROWTH_NONE;
                    state->partyX[state->partyCount].current = state->partyX[state->partyCount].target = g_picwickLayout.items[state->frogCursor].x;
                    state->partyY[state->partyCount].current = state->partyY[state->partyCount].target = g_picwickLayout.items[state->frogCursor].y;
                    state->partyX[state->partyCount].target = g_picwickLayout.party[state->partyCount].x;
                    state->partyX[state->partyCount].rate = rate;
                    state->partyY[state->partyCount].target = g_picwickLayout.party[state->partyCount].y;
                    state->partyY[state->partyCount].rate = rate;
                    state->partyCount++;
                    PlayUISound(SFX_MENU_SELECT);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
            /* UP and DOWN move a row of five. */
            if (inputBits & PAD_BUTTON_UP) {
                if (state->frogCursor > 4) {
                    f32 rate = 0.4f;
                    state->frogScale[state->frogCursor].target = 1.0f;
                    state->frogScale[state->frogCursor].rate = rate;
                    state->frogCursor -= 5;
                    HighlightPicwickFrog(state, rate);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_DOWN) {
                if (state->frogCursor < 8) {
                    f32 rate = 0.4f;
                    state->frogScale[state->frogCursor].target = 1.0f;
                    state->frogScale[state->frogCursor].rate = rate;
                    state->frogCursor += 5;
                    HighlightPicwickFrog(state, rate);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_LEFT) {
                if (state->frogCursor != 0) {
                    f32 rate = 0.4f;
                    state->frogScale[state->frogCursor].target = 1.0f;
                    state->frogScale[state->frogCursor].rate = rate;
                    state->frogCursor--;
                    HighlightPicwickFrog(state, rate);
                } else {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                }
            }
            if (inputBits & PAD_BUTTON_RIGHT) {
                if (state->frogCursor < 0xC) {
                    f32 rate = 0.4f;
                    state->frogScale[state->frogCursor].target = 1.0f;
                    state->frogScale[state->frogCursor].rate = rate;
                    state->frogCursor++;
                    HighlightPicwickFrog(state, rate);
                    return;
                }
                PlayUISound(SFX_MENU_NOT_ALLOWED);
                return;
            }
        }
        break;

    case PICWICK_MODE_OPTIONS: /* OPTIONS: the same rows as UpdateSoundOptionsMenu */
        state->selectionWindow = ((held & PAD_BUTTON_X) != 0);
        if (!state->selectionWindow) {
            if (inputBits & PAD_BUTTON_B) {
                PlayUISound(SFX_PANEL_CLOSE);
                state->mode = PICWICK_MODE_IDLE;
                if (g_picwickFromShop != 0) {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_SHOP;
                } else {
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
                }
                return;
            }
            /* UP/DOWN move between the rows (UP from the first row returns
             * to the tab bar) and LEFT/RIGHT change the row's setting. */
            if ((inputBits & PAD_BUTTON_UP) && state->optionRow == PICWICK_OPTION_SOUND) {
                state->mode = PICWICK_MODE_TAB_BAR;
                PlayUISound(SFX_MENU_CHANGE);
                return;
            }
            if (inputBits & (PAD_BUTTON_UP | PAD_BUTTON_DOWN)) {
                if (inputBits & PAD_BUTTON_UP) {
                    if (state->optionRow != PICWICK_OPTION_SOUND) {
                        f32 rate = 0.4f;
                        state->optionRow--;
                        PlayUISound(SFX_MENU_CHANGE);
                        state->optionCursorX.target = 92.0f;
                        state->optionCursorX.rate = rate;
                        state->optionCursorY.target = ((state->optionRow << 5) + 0xB9);
                        state->optionCursorY.rate = rate;
                        state->flashState = 1;
                        state->flashTime = 0.0f;
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
                if (inputBits & PAD_BUTTON_DOWN) {
                    if (state->optionRow < PICWICK_OPTION_CONTROLLER) {
                        f32 rate = 0.4f;
                        state->optionRow++;
                        PlayUISound(SFX_MENU_CHANGE);
                        state->optionCursorX.target = 92.0f;
                        state->optionCursorX.rate = rate;
                        state->optionCursorY.target = ((state->optionRow << 5) + 0xB9);
                        state->optionCursorY.rate = rate;
                        state->flashState = 1;
                        state->flashTime = 0.0f;
                        return;
                    }
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                    return;
                }
            } else {
                u8 row = state->optionRow;
                switch (row) {
                case PICWICK_OPTION_SOUND: /* Sound (stereo/mono) */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u16 flags = saveSlot->flags;
                        if (!(flags & OPTION_FLAG_MONO)) {
                            saveSlot->flags = (flags | OPTION_FLAG_MONO);
                            SetSoundMode(0);
                            PlayUISound(SFX_MENU_CHANGE);
                        } else {
                            PlayUISound(SFX_MENU_NOT_ALLOWED);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u16 flags = saveSlot->flags;
                        if (flags & OPTION_FLAG_MONO) {
                            saveSlot->flags = (flags & ~OPTION_FLAG_MONO);
                            SetSoundMode(1);
                            PlayUISound(SFX_MENU_CHANGE);
                            return;
                        }
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                        return;
                    }
                    break;
                case PICWICK_OPTION_BGM_VOLUME: /* BGM Volume */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 volume = saveSlot->bgmVolume;
                        if (volume != 0) {
                            volume -= 1;
                            saveSlot->bgmVolume = volume;
                            if (saveSlot->bgmVolume != 0) {
                                saveSlot->flags = (saveSlot->flags | OPTION_FLAG_BGM_ON);
                            } else {
                                saveSlot->flags = (saveSlot->flags & ~OPTION_FLAG_BGM_ON);
                            }
                            SetBgmVolume(saveSlot->bgmVolume);
                            PlayUISound(SFX_MENU_CHANGE);
                        } else {
                            PlayUISound(SFX_MENU_NOT_ALLOWED);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 volume = saveSlot->bgmVolume;
                        if (volume < 3) {
                            volume += 1;
                            saveSlot->bgmVolume = volume;
                            if (saveSlot->bgmVolume != 0) {
                                saveSlot->flags = (saveSlot->flags | OPTION_FLAG_BGM_ON);
                            } else {
                                saveSlot->flags = (saveSlot->flags & ~OPTION_FLAG_BGM_ON);
                            }
                            SetBgmVolume(saveSlot->bgmVolume);
                            PlayUISound(SFX_MENU_CHANGE);
                            return;
                        }
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                        return;
                    }
                    break;
                case PICWICK_OPTION_SE_VOLUME: /* SE Volume */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 volume = saveSlot->seVolume;
                        if (volume != 0) {
                            volume -= 1;
                            saveSlot->seVolume = volume;
                            SetSeVolume(saveSlot->seVolume);
                            PlayUISound(SFX_MENU_CHANGE);
                        } else {
                            PlayUISound(SFX_MENU_NOT_ALLOWED);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 volume = saveSlot->seVolume;
                        if (volume < 3) {
                            volume += 1;
                            saveSlot->seVolume = volume;
                            SetSeVolume(saveSlot->seVolume);
                            PlayUISound(SFX_MENU_CHANGE);
                            return;
                        }
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                        return;
                    }
                    break;
                case PICWICK_OPTION_RUMBLE: /* Rumble on/off */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u16 flags = saveSlot->flags;
                        if (!(flags & OPTION_FLAG_RUMBLE)) {
                            saveSlot->flags = (flags | OPTION_FLAG_RUMBLE);
                            PlayUISound(SFX_MENU_CHANGE);
                        } else {
                            PlayUISound(SFX_MENU_NOT_ALLOWED);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u16 flags = saveSlot->flags;
                        if (flags & OPTION_FLAG_RUMBLE) {
                            saveSlot->flags = (flags & ~OPTION_FLAG_RUMBLE);
                            PlayUISound(SFX_MENU_CHANGE);
                            return;
                        }
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                        return;
                    }
                    break;
                case PICWICK_OPTION_CONTROLLER: /* Controller Type */
                    if (inputBits & PAD_BUTTON_LEFT) {
                        u8 controllerLayout = saveSlot->controllerLayout;
                        if (controllerLayout != 0) {
                            controllerLayout -= 1;
                            saveSlot->controllerLayout = controllerLayout;
                            PlayUISound(SFX_MENU_CHANGE);
                        } else {
                            PlayUISound(SFX_MENU_NOT_ALLOWED);
                        }
                    }
                    if (inputBits & PAD_BUTTON_RIGHT) {
                        u8 controllerLayout = saveSlot->controllerLayout;
                        if (controllerLayout < 2) {
                            controllerLayout += 1;
                            saveSlot->controllerLayout = controllerLayout;
                            PlayUISound(SFX_MENU_CHANGE);
                            return;
                        }
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                    break;
                }
            }
        }
        break;
    }
}

/**
 * @note Address: 0x8005B4A8
 * @note Size: 0x3F0
 *
 * The Picwick screen's per-frame update, run `frames` times. Each frame
 * refreshes the four pads (pad 0 is the cached g_padStatus on the first
 * frame), runs UpdatePicwickMenuGrid, ticks every tween, fades the open tab's
 * panel in and the others out, fades the cursor out on the OPTIONS tab,
 * fades the tab highlight under the tab cursor in (mode 1 only), fades in
 * the option indicators matching the save slot's sound mode, BGM and SE
 * volume, rumble toggle and controller layout, runs the option row's flash
 * (state 1 for 0.2 s, then state 2 until 0.4 s) and ticks the screen fade.
 */
void UpdatePicwickScreenFrame(PicwickScreen *state, s32 frames) {
    SaveSlotData *saveSlot = g_currentSaveSlot;
    s32 frame;
    s32 i;
    u8 flashState;

    for (frame = 0; frame < frames; frame++) {
        PollPads(state->pads, frame);

        UpdatePicwickMenuGrid(state, state->pads[0]);

        for (i = 0; i < 0x71; i++) {
            TickApproachIntegratorWidget(&state->tweens[i]);
        }
        if (state->tab == PICWICK_TAB_FROGS) {
            FadeUpOverlay(&state->tabPanels[0], 0.23333335f);
        } else {
            FadeDownOverlay(&state->tabPanels[0], (2.0f / 15.0f));
        }
        if (state->tab == PICWICK_TAB_ITEMS) {
            FadeUpOverlay(&state->tabPanels[1], 0.23333335f);
        } else {
            FadeDownOverlay(&state->tabPanels[1], (2.0f / 15.0f));
        }
        if (state->tab == PICWICK_TAB_OPTIONS) {
            FadeUpOverlay(&state->tabPanels[2], 0.23333335f);
        } else {
            FadeDownOverlay(&state->tabPanels[2], (2.0f / 15.0f));
        }
        if (state->mode != PICWICK_MODE_OPTIONS) {
            FadeUpOverlay(&state->cursorFade, (1.0f / 6.0f));
        } else {
            FadeDownOverlay(&state->cursorFade, (1.0f / 6.0f));
        }

        if (state->mode == PICWICK_MODE_TAB_BAR) {
            if (state->tabCursor == PICWICK_TAB_FROGS) {
                FadeUpOverlay(&state->tabIcons[0], 0.23333335f);
            } else {
                FadeDownOverlay(&state->tabIcons[0], (2.0f / 15.0f));
            }
            if (state->tabCursor == PICWICK_TAB_ITEMS) {
                FadeUpOverlay(&state->tabIcons[1], 0.23333335f);
            } else {
                FadeDownOverlay(&state->tabIcons[1], (2.0f / 15.0f));
            }
            if (state->tabCursor == PICWICK_TAB_OPTIONS) {
                FadeUpOverlay(&state->tabIcons[2], 0.23333335f);
            } else {
                FadeDownOverlay(&state->tabIcons[2], (2.0f / 15.0f));
            }
        } else {
            FadeDownOverlay(&state->tabIcons[0], (2.0f / 15.0f));
            FadeDownOverlay(&state->tabIcons[1], (2.0f / 15.0f));
            FadeDownOverlay(&state->tabIcons[2], (2.0f / 15.0f));
        }

        if (saveSlot->flags & OPTION_FLAG_MONO) {
            FadeUpOverlay(&state->soundMode[0], (1.0f / 6.0f));
            FadeDownOverlay(&state->soundMode[1], (2.0f / 15.0f));
        } else {
            FadeUpOverlay(&state->soundMode[1], (1.0f / 6.0f));
            FadeDownOverlay(&state->soundMode[0], (2.0f / 15.0f));
        }

        for (i = 0; i < 4; i++) {
            if (saveSlot->bgmVolume == i) {
                FadeUpOverlay(&state->fades[PICWICK_FADE_BGM_LEVEL + i], 0.23333335f);
            } else {
                FadeDownOverlay(&state->fades[PICWICK_FADE_BGM_LEVEL + i], (2.0f / 15.0f));
            }
            if (saveSlot->seVolume == i) {
                FadeUpOverlay(&state->fades[PICWICK_FADE_SE_LEVEL + i], 0.23333335f);
            } else {
                FadeDownOverlay(&state->fades[PICWICK_FADE_SE_LEVEL + i], (2.0f / 15.0f));
            }
        }

        if (saveSlot->flags & OPTION_FLAG_RUMBLE) {
            FadeUpOverlay(&state->rumble[0], (1.0f / 6.0f));
            FadeDownOverlay(&state->rumble[1], (2.0f / 15.0f));
        } else {
            FadeUpOverlay(&state->rumble[1], (1.0f / 6.0f));
            FadeDownOverlay(&state->rumble[0], (2.0f / 15.0f));
        }

        for (i = 0; i < 3; i++) {
            if (saveSlot->controllerLayout == i) {
                FadeUpOverlay(&state->fades[PICWICK_FADE_CONTROLLER_TYPE + i], 0.23333335f);
            } else {
                FadeDownOverlay(&state->fades[PICWICK_FADE_CONTROLLER_TYPE + i], (2.0f / 15.0f));
            }
        }

        flashState = state->flashState;
        switch (flashState) {
        case 1:
            KERO_TWEEN(&state->flashTime);
            state->flashTime += 1.0f / 30.0f;
            if (state->flashTime > 0.2f) {
                state->flashState = 2;
            }
            break;
        case 2:
            KERO_TWEEN(&state->flashTime);
            state->flashTime += 1.0f / 30.0f;
            if (state->flashTime > 0.4f) {
                state->flashState = 0;
            }
            break;
        default:
            state->flashState = 0;
            break;
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
    }
}

/**
 * @note Address: 0x8005B45C
 * @note Size: 0x4C
 *
 * Per-frame update for GAME_STATE_PICWICK, a 3-tab FROGS/ITEMS/OPTIONS management
 * screen shown by the hub-world companion character "Basket-kun" (English
 * localization: Picwick, whose avatar appears in the screen's own corner).
 * Same shape as UpdateVsSetupState/UpdateBottleCapState: forwards to the
 * screen's update function with the mode's state global (g_picwickState)
 * plus the caller's arg, then - only while g_frameUpdateSuspended (the
 * global frame-update-suspend flag, see MainLoop) is 0 - draws with the
 * (pre-update) state pointer.
 */
void UpdatePicwickState(s32 elapsedFrames) {
    PicwickScreen *state = g_picwickState;

    UpdatePicwickScreenFrame(g_picwickState, elapsedFrames);
    if (g_frameUpdateSuspended == 0) {
        DrawPicwickScreenFrame(state);
    }
}
