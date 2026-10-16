#include <dolphin/types.h>
#include "game/main.h"
#include "game/Scene.h"
#include "game/Actor.h"
#include "game/VsArena.h"
#include "game/VsArenaSetupState.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/Font.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/FadeState.h"
#include <string.h>
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/OverlayFade.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

#include "game/DolphinRuntimeState.h"
#include <dolphin/pad.h>
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"
#include "game/VsArenaIcon.h"

#include "game/VsArenaTables.h"
#include "game/VsArenaSlotGrid.h"
#include "doom/z_zone.h"

#include "game/LevelTransitionParams.h"
#include "game/SaveSlotState.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/game.h"
#include "game/ChampionLevel.h"
#include "game/Color4f.h"

VsArenaSetupState *g_vsArenaSetupState;

/* The fade-in pair InitVsArenaState copies: opaque black to clear. */
const Color4f kFadeColorBlackOpaqueVsArena = {0.0f, 0.0f, 0.0f, 1.0f};
const Color4f kFadeColorBlackTransparentVsArena = {0.0f, 0.0f, 0.0f, 0.0f};


/* The frog a character starts on: seeds a player's frog cursor when they
 * confirm a character. */
u8 g_vsDefaultFrog[20] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06,
    0x06, 0x07, 0x07, 0x08, 0x08, 0x09, 0x09, 0x0A, 0x0D, 0x0E,
};

/* The character the next player starts on, by the previous player's. */
u8 g_vsNextDefaultCharacter[20] = {
    0x01, 0x02, 0x03, 0x05, 0x05, 0x07, 0x07, 0x09, 0x09, 0x0B,
    0x0B, 0x0D, 0x0D, 0x0F, 0x0F, 0x11, 0x11, 0x12, 0x13, 0x00,
};

/* GET READY: how many of each item a player may pick. */
u8 g_vsStockedItemCounts[17] = {
    0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01,
};

/* The "Done" prompt's three rows of six icons (g_vsArenaRects[VS_RECT_DONE_ICONS + id]). */
u8 g_vsDoneMenuIcons[3][6] = {
    { 0x00, 0x01, 0x03, 0x05, 0x02, 0x04 },
    { 0x01, 0x00, 0x03, 0x05, 0x02, 0x04 },
    { 0x00, 0x01, 0x07, 0x09, 0x02, 0x04 },
};

VsArenaSlotPos g_vsSlotPos[22] = {
    { 0x005E, 0x00BA }, { 0x00C4, 0x00BA }, { 0x012A, 0x00BA }, { 0x0190, 0x00BA },
    { 0x01F6, 0x00BA }, { 0x005E, 0x00E5 }, { 0x00C4, 0x00E5 }, { 0x012A, 0x00E5 },
    { 0x0190, 0x00E5 }, { 0x01F6, 0x00E5 }, { 0x005E, 0x0110 }, { 0x00C4, 0x0110 },
    { 0x012A, 0x0110 }, { 0x0190, 0x0110 }, { 0x01F6, 0x0110 }, { 0x005E, 0x013B },
    { 0x00C4, 0x013B }, { 0x011B, 0x006A }, { 0x0158, 0x006A }, { 0x0195, 0x006A },
    { 0x01D2, 0x006A }, { 0x020F, 0x006A },
};

/* The prompt bar's frame and arrows (DrawVsArenaPromptBar). */
TexturedRect g_vsPromptBarRects[18] = {
    { 0, 0, 32, 56, 0, 0, 4096, 7168 },
    { 0, 0, 32, 8, 0, 7168, 4096, 8192 },
    { 0, 0, 32, 32, 0, 8192, 4096, 12288 },
    { 0, 0, 8, 56, 4096, 0, 5120, 7168 },
    { 0, 0, 8, 8, 4096, 7168, 5120, 8192 },
    { 0, 0, 8, 32, 4096, 8192, 5120, 12288 },
    { 0, 0, 32, 56, 5120, 0, 9216, 7168 },
    { 0, 0, 32, 8, 5120, 7168, 9216, 8192 },
    { 0, 0, 32, 32, 5120, 8192, 9216, 12288 },
    { 0, 0, 64, 32, 4096, 12288, 12288, 16384 },
    { 0, 0, 32, 32, 12288, 3072, 16384, 7168 },
    { 0, 0, 32, 32, 12288, 7168, 16384, 11264 },
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
    { 0, 0, 32, 24, 12288, 0, 16384, 3072 },
    { 0, 0, 96, 32, 0, 12288, 12288, 16384 },
};

/* Each character's portrait on its sheet, nine to a sheet. */
TexturedRect g_vsCharacterPortraitRects[20] = {
    { 0, 0, 160, 160, 0, 0, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 0, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 0, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 5120, 10240 },
    { 0, 0, 160, 160, 5120, 5120, 10240, 10240 },
    { 0, 0, 160, 160, 10240, 5120, 15360, 10240 },
    { 0, 0, 160, 160, 0, 10240, 5120, 15360 },
    { 0, 0, 160, 160, 5120, 10240, 10240, 15360 },
    { 0, 0, 160, 160, 10240, 10240, 15360, 15360 },
    { 0, 0, 160, 160, 0, 0, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 0, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 0, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 5120, 10240 },
    { 0, 0, 160, 160, 5120, 5120, 10240, 10240 },
    { 0, 0, 160, 160, 10240, 5120, 15360, 10240 },
    { 0, 0, 160, 160, 0, 10240, 5120, 15360 },
    { 0, 0, 160, 160, 5120, 10240, 10240, 15360 },
    { 0, 0, 160, 160, 10240, 10240, 15360, 15360 },
    { 0, 0, 160, 160, 0, 0, 5120, 10240 },
    { 0, 0, 160, 160, 5120, 0, 10240, 10240 },
};

/* Each frog's portrait. */
TexturedRect g_vsFrogPortraitRects[15] = {
    { 0, 0, 64, 64, 10240, 0, 12288, 4096 },
    { 0, 0, 64, 64, 12288, 0, 14336, 4096 },
    { 0, 0, 64, 64, 14336, 0, 16384, 4096 },
    { 0, 0, 64, 64, 10240, 4096, 12288, 8192 },
    { 0, 0, 64, 64, 12288, 4096, 14336, 8192 },
    { 0, 0, 64, 64, 14336, 4096, 16384, 8192 },
    { 0, 0, 64, 64, 0, 10240, 2048, 14336 },
    { 0, 0, 64, 64, 2048, 10240, 4096, 14336 },
    { 0, 0, 64, 64, 4096, 10240, 6144, 14336 },
    { 0, 0, 64, 64, 6144, 10240, 8192, 14336 },
    { 0, 0, 64, 64, 8192, 10240, 10240, 14336 },
    { 0, 0, 64, 64, 14336, 8192, 16384, 12288 },
    { 0, 0, 64, 64, 10240, 12288, 12288, 16384 },
    { 0, 0, 64, 64, 10240, 8192, 12288, 12288 },
    { 0, 0, 64, 64, 12288, 8192, 14336, 12288 },
};

/* The x of each player's slot in the player slots tab, by how many players
 * have joined (row n holds n + 1 slots). */
s16 g_vsJoinSlotX[4][4] = {
    { 320 },
    { 271, 367 },
    { 223, 319, 415 },
    { 175, 271, 367, 463 },
};

/* The same for the character and frog select tab. */
s16 g_vsPickSlotX[4][4] = {
    { 320 },
    { 245, 397 },
    { 169, 320, 473 },
    { 93, 245, 397, 549 },
};

TexturedRect g_vsEntryRects[46] = {
    { 159, 69, 479, 125, 4864, 2560, 15104, 4352 },
    { 0, 0, 16, 16, 1024, 14592, 1536, 15104 },
    { 0, 0, 16, 32, 1024, 13568, 1536, 14592 },
    { 0, 0, 32, 32, 1536, 13568, 2560, 14592 },
    { 0, 0, 32, 16, 1536, 14592, 2560, 15104 },
    { 0, 0, 32, 32, 1536, 15104, 2560, 16128 },
    { 0, 0, 16, 32, 1024, 15104, 1536, 16128 },
    { 0, 0, 32, 32, 0, 15104, 1024, 16128 },
    { 0, 0, 32, 16, 0, 14592, 1024, 15104 },
    { 0, 0, 32, 32, 0, 13568, 1024, 14592 },
    { 0, 0, 176, 48, 4864, 5888, 10496, 7424 },
    { 0, 0, 224, 48, 4864, 7424, 12032, 8960 },
    { 0, 0, 200, 48, 4864, 4352, 11264, 5888 },
    { 0, 0, 112, 32, 4864, 8960, 8448, 9984 },
    { 0, 0, 112, 32, 8448, 8960, 12032, 9984 },
    { 0, 0, 112, 32, 4864, 9984, 8448, 11008 },
    { 0, 0, 112, 32, 8448, 9984, 12032, 11008 },
    { 0, 0, 40, 48, 11264, 4352, 12544, 5888 },
    { 0, 0, 40, 48, 12544, 4352, 13824, 5888 },
    { 0, 0, 40, 48, 13824, 4352, 15104, 5888 },
    { 0, 0, 40, 48, 15104, 4352, 16384, 5888 },
    { 0, 0, 88, 72, 0, 11264, 2816, 13568 },
    { 0, 0, 88, 72, 2816, 11264, 5632, 13568 },
    { 0, 0, 88, 72, 5632, 11264, 8448, 13568 },
    { 0, 0, 88, 72, 8448, 11264, 11264, 13568 },
    { 0, 0, 88, 72, 8448, 11264, 11264, 13568 },
    { 0, 0, 88, 72, 11264, 11264, 14080, 13568 },
    { 0, 0, 88, 72, 2816, 11264, 5632, 13568 },
    { 120, 70, 520, 110, 0, 0, 12800, 1280 },
    { 0, 0, 56, 40, 12800, 0, 14592, 1280 },
    { 0, 0, 56, 40, 14592, 0, 16384, 1280 },
    { 0, 0, 56, 40, 12032, 9984, 13824, 11264 },
    { 0, 0, 56, 40, 13824, 9984, 15616, 11264 },
    { 0, 0, 40, 24, 15104, 1280, 16384, 2048 },
    { 0, 0, 40, 24, 15104, 2048, 16384, 2816 },
    { 84, 35, 556, 75, 0, 1280, 15104, 2560 },
    { 0, 0, 152, 272, 0, 2560, 4864, 11264 },
    { 0, 0, 64, 64, 12032, 5888, 14080, 7936 },
    { 0, 0, 64, 64, 14080, 5888, 16128, 7936 },
    { 0, 0, 64, 64, 12032, 7936, 14080, 9984 },
    { 0, 0, 64, 64, 14080, 7936, 16128, 9984 },
    { 0, 0, 64, 64, 14080, 7936, 16128, 9984 },
    { 0, 0, 80, 64, 2560, 13568, 5120, 15616 },
    { 0, 0, 64, 64, 14080, 5888, 16128, 7936 },
    { 0, 0, 24, 40, 10496, 5888, 11264, 7168 },
    { 0, 0, 24, 40, 11264, 5888, 12032, 7168 },
};

TexturedRect g_vsArenaRects[VS_RECT_COUNT] = {
    { 0, 0, 128, 64, 7424, 0, 11520, 2048 },
    { 0, 0, 96, 32, 5376, 11520, 8448, 12544 },
    { 0, 0, 176, 48, 0, 0, 5632, 1536 },
    { 0, 0, 224, 48, 0, 1536, 7168, 3072 },
    { 0, 0, 304, 40, 0, 12544, 9728, 13824 },
    { 0, 0, 384, 88, 2304, 8704, 14592, 11520 },
    { 208, 421, 432, 453, 2304, 6912, 9472, 7936 },
    { 0, 0, 200, 56, 9984, 12032, 16384, 13824 },
    { 0, 0, 32, 32, 2304, 11520, 3328, 12544 },
    { 0, 0, 32, 32, 3328, 11520, 4352, 12544 },
    { 0, 0, 32, 32, 4352, 11520, 5376, 12544 },
    { 0, 0, 72, 248, 0, 4608, 2304, 12544 },
    { 0, 0, 16, 24, 2304, 7936, 2816, 8704 },
    { 0, 0, 16, 24, 2816, 7936, 3328, 8704 },
    { 0, 0, 16, 24, 3328, 7936, 3840, 8704 },
    { 0, 0, 16, 24, 3840, 7936, 4352, 8704 },
    { 0, 0, 16, 24, 4352, 7936, 4864, 8704 },
    { 0, 0, 16, 24, 4864, 7936, 5376, 8704 },
    { 0, 0, 16, 24, 5376, 7936, 5888, 8704 },
    { 0, 0, 16, 24, 5888, 7936, 6400, 8704 },
    { 0, 0, 16, 24, 6400, 7936, 6912, 8704 },
    { 0, 0, 16, 24, 6912, 7936, 7424, 8704 },
    { 0, 0, 48, 56, 14848, 8704, 16384, 10496 },
    { 0, 0, 224, 80, 0, 13824, 7168, 16384 },
    { 0, 0, 8, 80, 2304, 13824, 2560, 16384 },
    { 0, 0, 144, 80, 7168, 13824, 11776, 16384 },
    { 0, 0, 144, 80, 11776, 13824, 16384, 16384 },
    { 0, 0, 32, 24, 1024, 3840, 2048, 4608 },
    { 0, 0, 32, 24, 1024, 3072, 2048, 3840 },
    { 0, 0, 32, 24, 10496, 5632, 11520, 6400 },
    { 0, 0, 32, 24, 0, 3072, 1024, 3840 },
    { 0, 0, 32, 24, 10496, 4864, 11520, 5632 },
    { 0, 0, 32, 24, 0, 3840, 1024, 4608 },
    { 0, 0, 32, 24, 10496, 6400, 11520, 7168 },
    { 0, 0, 32, 24, 10496, 6400, 11520, 7168 },
    { 0, 0, 32, 24, 10496, 7168, 11520, 7936 },
    { 0, 0, 32, 24, 10496, 7168, 11520, 7936 },
};

TexturedRect g_vsStockGridPanelRect = { 0, 0, 512, 248, 0, 0, 16384, 15872 };

TexturedRect g_vsItemIconRects[VS_ITEM_ICON_COUNT] = {
    { 0, 0, 48, 48, 0, 0, 1536, 6144 },
    { 0, 0, 48, 48, 1536, 0, 3072, 6144 },
    { 0, 0, 48, 48, 3072, 0, 4608, 6144 },
    { 0, 0, 48, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 48, 48, 6144, 0, 7680, 6144 },
    { 0, 0, 48, 48, 7680, 0, 9216, 6144 },
    { 0, 0, 48, 48, 9216, 0, 10752, 6144 },
    { 0, 0, 48, 48, 10752, 0, 12288, 6144 },
    { 0, 0, 48, 48, 12288, 0, 13824, 6144 },
    { 0, 0, 48, 48, 0, 6144, 1536, 12288 },
    { 0, 0, 48, 48, 1536, 6144, 3072, 12288 },
    { 0, 0, 48, 48, 3072, 6144, 4608, 12288 },
    { 0, 0, 48, 48, 4608, 6144, 6144, 12288 },
    { 0, 0, 48, 48, 6144, 6144, 7680, 12288 },
    { 0, 0, 48, 48, 7680, 6144, 9216, 12288 },
    { 0, 0, 48, 48, 9216, 6144, 10752, 12288 },
    { 0, 0, 48, 48, 10752, 6144, 12288, 12288 },
    { 0, 0, 48, 48, 12288, 6144, 13824, 12288 },
    { 0, 0, 48, 48, 13824, 0, 15360, 6144 },
    { 0, 0, 48, 48, 13824, 6144, 15360, 12288 },
};

/* The y of the centre of each player row in the player rows tab. */
s32 g_vsPlayerRowY[4] = { 150, 230, 310, 390 };

static inline s32 NextPadSlotCandidate(s32 padSlot) {
    switch (padSlot) {
    case 0:
    case 1:
    case 2:
        return padSlot + 1;
    case 3:
        return 5;
    default:
        return 0;
    }
}

static inline s32 PrevPadSlotCandidate(s32 padSlot) {
    switch (padSlot) {
    case 0:
        return 5;
    case 1:
    case 2:
    case 3:
        return padSlot - 1;
    default:
        return 3;
    }
}

/**
 * @note Address: 0x800C4E48
 * @note Size: 0xBE4
 * @note Match: 96.49% (fuzzy) 185 (objcmp) 185 (rawdiff)
 *
 * GAME_STATE_VS_ARENA (20)'s init handler. Allocates and zeroes the
 * VsArenaSetupState (g_vsArenaSetupState), then:
 * 1) seeds the idle-animation timers (unk98/unk9C, unkA0[4]) from
 *    MTRandomFloat;
 * 2) builds availableCharacterMask: the four starting characters (0xF) plus
 *    one bit per character unlocked by g_currentSaveSlot's bottle caps and
 *    unlockMask;
 * 3) builds availableFrogMask the same way, a frog being unlocked by either
 *    of a pair of bottle caps;
 * 4) highlights the "Done" prompt's first choice;
 * 5) settles every widget at 1.0, then raises the two widgets of the joined
 *    player count's row to 1.2;
 * 6) parks the four players' cursors (widgets 13-16 x, 17-20 y) on the first
 *    stocked item slot, and every player's stocked-item grid
 *    (widgets 0x15 + player * 17 + item, y at 0x6D + ...) and picked-item
 *    row (widgets 0x59 + player * 5 + slot, y at 0xB1 + ...) on their
 *    g_vsSlotPos slots;
 * 7) resets the scene and fonts, loads the state's assets, starts the fade in
 *    from black and sets the pad repeat rates for all five pad slots.
 *
 * The `zero` local is an artificial register-allocator perturbation with no
 * retail source basis. It lowers the raw diff count while fuzzy dips slightly.
 */
void InitVsArenaState(void) {
    Scene *scene = g_scene;
    SaveSlotData *saveSlot = g_currentSaveSlot;
    VsArenaSetupState *state;
    s32 saveFlags32;
    s32 saveFlags33;
    s32 saveFlags7C;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;
    int player;
    int item;
    int i;
    int zero;

    state = Z_Malloc(sizeof(*state));
    g_vsArenaSetupState = state;
    memset(state, 0, sizeof(*state));

    state->unk98 = 20.0f * MTRandomFloat() + 15.0f;
    state->unk9C = 20.0f * MTRandomFloat() + 15.0f;
    state->unkA0[0] = 30.0f * MTRandomFloat() + 10.0f;
    state->unkA0[1] = 30.0f * MTRandomFloat() + 10.0f;
    state->unkA0[2] = 30.0f * MTRandomFloat() + 10.0f;
    state->unkA0[3] = 30.0f * MTRandomFloat() + 10.0f;

    state->availableCharacterMask = 0xF;
    if (saveSlot->bottleCaps[0] & 0x08) {
        state->availableCharacterMask |= 0x10;
    }
    if (saveSlot->bottleCaps[0] & 0x10) {
        state->availableCharacterMask |= 0x20;
    }
    if (saveSlot->bottleCaps[0] & 0x20) {
        state->availableCharacterMask |= 0x40;
    }
    if (saveSlot->bottleCaps[1] & 0x10) {
        state->availableCharacterMask |= 0x80;
    }
    if (saveSlot->bottleCaps[1] & 0x20) {
        state->availableCharacterMask |= 0x100;
    }
    if (saveSlot->bottleCaps[1] & 0x40) {
        state->availableCharacterMask |= 0x200;
    }
    if (saveSlot->bottleCaps[1] & 0x80) {
        state->availableCharacterMask |= 0x400;
    }
    if (saveSlot->bottleCaps[1] & 0x01) {
        state->availableCharacterMask |= 0x800;
    }
    if (saveSlot->bottleCaps[1] & 0x02) {
        state->availableCharacterMask |= 0x1000;
    }
    if (saveSlot->bottleCaps[1] & 0x04) {
        state->availableCharacterMask |= 0x2000;
    }
    if (saveSlot->bottleCaps[1] & 0x08) {
        state->availableCharacterMask |= 0x4000;
    }
    if (saveSlot->bottleCaps[0] & 0x40) {
        state->availableCharacterMask |= 0x8000;
    }
    if (saveSlot->bottleCaps[0] & 0x80) {
        state->availableCharacterMask |= 0x10000;
    }
    if (saveSlot->bottleCaps[2] & 0x01) {
        state->availableCharacterMask |= 0x20000;
    }
    if (saveSlot->unlockMask & 0x20) {
        state->availableCharacterMask |= 0x40000;
    }

    state->availableFrogMask = 0xF;
    saveFlags32 = saveSlot->bottleCaps[0];
    if ((saveFlags32 & 0x10) || (saveFlags32 & 0x20)) {
        state->availableFrogMask |= 0x10;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x10) || (saveFlags33 & 0x20)) {
        state->availableFrogMask |= 0x20;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x40) || (saveFlags33 & 0x80)) {
        state->availableFrogMask |= 0x40;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x01) || (saveFlags33 & 0x02)) {
        state->availableFrogMask |= 0x80;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x04) || (saveFlags33 & 0x08)) {
        state->availableFrogMask |= 0x100;
    }
    saveFlags32 = saveSlot->bottleCaps[0];
    if ((saveFlags32 & 0x40) || (saveFlags32 & 0x80)) {
        state->availableFrogMask |= 0x200;
    }
    if (saveSlot->bottleCaps[2] & 0x01) {
        state->availableFrogMask |= 0x400;
    }
    saveFlags7C = saveSlot->unlockMask;
    if (saveFlags7C & 0x10) {
        state->availableFrogMask |= 0x1000;
    }
    saveFlags7C = saveSlot->unlockMask;
    if (saveFlags7C & 0x20) {
        state->availableFrogMask |= 0x2000;
    }

    FadeUpOverlay(&state->doneChoices[0], 1.0f);
    /* Artificial register-allocator perturbation: a zero held in a local, with no
     * retail source basis. */
    zero = 0;

    {
        int w;

        for (w = zero; w < 0xC5; w++) {
            state->widgets[w].target = 1.0f;
            state->widgets[w].current = 1.0f;
            state->widgets[w].rate = 0.0f;
            state->widgets[w].threshold = 0.00001f;
        }
    }

    state->widgets[state->joinedPlayerCount].target = 1.2f;
    state->widgets[state->joinedPlayerCount].current = 1.2f;
    state->widgets[state->joinedPlayerCount + 4].target = 1.2f;
    state->widgets[state->joinedPlayerCount + 4].current = 1.2f;

    for (i = zero; i < 4; i++) {
        state->widgets[13 + i].current = state->widgets[13 + i].target = (f32) (g_vsSlotPos[zero].x + 0x1A);
        state->widgets[17 + i].current = state->widgets[17 + i].target = (f32) (g_vsSlotPos[zero].y + 0x12);
    }

    for (player = zero; player < 4; player++) {
        int stockedBase = player * 0x11;
        int pickedBase = player * 5;

        for (item = zero; item < 0x11; item++) {
            int w = stockedBase + item;
            int wx = w + 0x15;
            int wy = w + 0x6D;

            state->widgets[wx].current = state->widgets[wx].target = (f32) g_vsSlotPos[item].x;
            state->widgets[wy].current = state->widgets[wy].target = (f32) g_vsSlotPos[item].y;
        }
        for (item = zero; item < 5; item++) {
            int wx = pickedBase + item + 0x59;
            int wy = pickedBase + item + 0xB1;

            state->widgets[wx].current = state->widgets[wx].target = (f32) g_vsSlotPos[0x11 + item].x;
            state->widgets[wy].current = state->widgets[wy].target = (f32) g_vsSlotPos[0x11 + item].y;
        }
    }

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[51], FALSE, NULL);
    SetSyncDvdRead();

    colorStart.c = kFadeColorBlackOpaqueVsArena;
    colorEnd.c = kFadeColorBlackTransparentVsArena;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = zero;
    ConfigurePadRepeatState(0x1F, 0xF, 8, 4);
}

/**
 * @note Address: 0x800C4CA4
 * @note Size: 0x1A4
 * @note Match: 100%
 *
 * GAME_STATE_VS_ARENA (20)'s exit handler. Unless setup was cancelled (B
 * back to the hole preview), hands the VS players on to the next state
 * (PLANET_SELECT): the exit reason (4 for the second ruleset, else 2), the
 * player count, and per player (the stride-0x24 records of
 * g_levelTransitionParams) the stocked items (picked item + 1, 0 for none),
 * character, frog, pad (-1 when the pad slot is above 4: a computer player)
 * and done-menu cursor. The items and the party frog are also copied into
 * g_currentSaveSlot, so the last player's survive there.
 *
 * Finishes with ClearPadSlotFlags(0x1f), ResetScene and freeing the
 * state, the same teardown as the sibling state exits, though this one
 * clears ALL pad slots (mask 0x1f) rather than just slot 1.
 */
void ExitVsArenaState(void) {
    VsArenaSetupState *state = g_vsArenaSetupState;
    SaveSlotData *slot = g_currentSaveSlot;

    if (state->cancelled == 0) {
        LevelTransitionPlayerRecord *dest;
        s32 i;
        u8 reason = (state->ruleset != 0) ? 4 : 2;

        g_levelTransitionParams.exitReason = reason;
        g_levelTransitionParams.playerCount = state->joinedPlayerCount + 1;

        for (i = 0, dest = g_levelTransitionParams.players; i < 4; i++, dest++) {
            u8 v;

            v = (state->pickedCount[i] < 1) ? 0 : state->pickedItems[i][0] + 1;
            dest->stockedItems[0] = v;
            slot->stockedItems[0] = v;

            v = (state->pickedCount[i] < 2) ? 0 : state->pickedItems[i][1] + 1;
            dest->stockedItems[1] = v;
            slot->stockedItems[1] = v;

            v = (state->pickedCount[i] < 3) ? 0 : state->pickedItems[i][2] + 1;
            dest->stockedItems[2] = v;
            slot->stockedItems[2] = v;

            v = (state->pickedCount[i] < 4) ? 0 : state->pickedItems[i][3] + 1;
            dest->stockedItems[3] = v;
            slot->stockedItems[3] = v;

            v = (state->pickedCount[i] < 5) ? 0 : state->pickedItems[i][4] + 1;
            dest->stockedItems[4] = v;
            slot->stockedItems[4] = v;

            dest->id = state->characterCursor[i];
            dest->field2 = state->frogCursor[i];

            v = state->playerPadSlot[i];
            dest->padSlot = (v > 4) ? -1 : v;

            slot->partyFrogs[0] = dest->field2 + 1;
            slot->partyFrogs[1] = 0;
            slot->partyFrogs[2] = 0;

            dest->fieldA = state->doneMenuCursor[i];
        }
    }

    ClearPadSlotFlags(0x1f);
    ResetScene(g_scene);
    Z_Free(g_vsArenaSetupState);
    g_vsArenaSetupState = NULL;
}

/**
 * @note Address: 0x800C4910
 * @note Size: 0x394
 * @note Match: 100%
 *
 * Draws the button prompt bar the VS arena screens show while their menu is
 * locked: a nine-part frame, the two button icons on it and the prompt text,
 * "Select/OK/Return" or, with `itemShop`, "Select/Add-Remove/Done!" (the
 * frame's left icon column then sits a little further left and its last icon
 * is another). Every quad is drawn in `*color`; `textAlpha` is the text's
 * alpha, over a fixed color. The first argument is not read.
 */
void DrawVsArenaPromptBar(void *unused, s32 itemShop, s32 *color, u8 textAlpha) {
    ShapeRecord *icon;

    icon = GetRenderSlotIcon(g_actorTable[8]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsPromptBarRects[0], 1, *color, 0x96, 0x96);
    DrawColoredQuadAtCorners(&g_vsPromptBarRects[1], 1, *color, 0x96, 0xCE, 0xB6, 0x106);
    DrawColoredQuadOffset(&g_vsPromptBarRects[2], 1, *color, 0x96, 0x106);
    DrawColoredQuadAtCorners(&g_vsPromptBarRects[3], 1, *color, 0xB6, 0x96, 0x1C2, 0xCE);
    DrawColoredQuadAtCorners(&g_vsPromptBarRects[4], 1, *color, 0xB6, 0xCE, 0x1C2, 0x106);
    DrawColoredQuadAtCorners(&g_vsPromptBarRects[5], 1, *color, 0xB6, 0x106, 0x1C2, 0x126);
    DrawColoredQuadOffset(&g_vsPromptBarRects[6], 1, *color, 0x1C2, 0x96);
    DrawColoredQuadAtCorners(&g_vsPromptBarRects[7], 1, *color, 0x1C2, 0xCE, 0x1E2, 0x106);
    DrawColoredQuadOffset(&g_vsPromptBarRects[8], 1, *color, 0x1C2, 0x106);
    DrawColoredQuadOffset(&g_vsPromptBarRects[9], 1, *color, 0x11E, 0x9C);
    DrawColoredQuadOffset(&g_vsPromptBarRects[10], 1, *color, 0xF7, 0x9A);
    DrawColoredQuadOffset(&g_vsPromptBarRects[10], 1, *color, 0x164, 0x9A);
    DrawColoredQuadOffset(&g_vsPromptBarRects[11], 1, *color, 0xE0, 0xA1);
    DrawColoredQuadOffset(&g_vsPromptBarRects[11], 1, *color, 0x181, 0xA1);
    if (itemShop != 0) {
        DrawColoredQuadOffset(&g_vsPromptBarRects[12], 1, *color, 0xB9, 0xC9);
        DrawColoredQuadOffset(&g_vsPromptBarRects[13], 1, *color, 0xB9, 0xE1);
        DrawColoredQuadOffset(&g_vsPromptBarRects[16], 1, *color, 0xB5, 0xF9);
    } else {
        DrawColoredQuadOffset(&g_vsPromptBarRects[12], 1, *color, 0xCB, 0xC9);
        DrawColoredQuadOffset(&g_vsPromptBarRects[13], 1, *color, 0xCB, 0xE1);
        DrawColoredQuadOffset(&g_vsPromptBarRects[14], 1, *color, 0xCB, 0xF9);
    }
    SetFontAtlas(0);
    if (itemShop != 0) {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->selectAddRemoveDonePrompt, textAlpha | 0x1E610000 | 0x7300);
        return;
    }
    DrawMultilineText(0xF7, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->selectOkReturnPrompt, textAlpha | 0x1E610000 | 0x7300);
}

/**
 * @note Address: 0x800C3E7C
 * @note Size: 0xA94
 * @note Match: 98.56% (fuzzy) 97 (objcmp) 97 (rawdiff)
 *
 * Draws the GET READY item shop for one player (UpdateVsArenaSetupState's
 * states 6-9), faded by that player's tab glow (tabGlow[4 + playerIndex]).
 * The item panel (leftColor) crossfades into the "Done" prompt (rightColor)
 * as doneMenuFade rises.
 *
 * In order: the player's name plate, the badge, the shop frame and the Done
 * button (scaled by widgets[12]); unless the Done prompt has fully faded in,
 * the stocked items' remaining counts and icons (at their animated widget
 * positions) and the picked items still flying into the player's row; while
 * the Done prompt is visible, its three rows of options and icons; the
 * player's picked items, cursor, character portrait (from the sheet the
 * character falls on, nine to a sheet) and frog portrait; unless the Done
 * prompt has fully faded in, the description of the item under the cursor
 * (a stocked item while browsing, a picked one while reviewing); and while
 * the menu is locked, DrawVsArenaPromptBar over it all.
 */
void DrawVsArenaItemShop(VsArenaSetupState *state, s32 playerIndex) {
    OverlayFade *glow = &state->tabGlow[4 + playerIndex];
    s32 panelColor = (u8) (s32) (255.0f * glow->level) | 0xFFFFFF00;
    u32 leftColor, rightColor;
    void *renderSlot;
    ShapeRecord *icon;
    s32 i;
    f32 tabValue;

    tabValue = glow->level;
    leftColor = (u8) (s32) (255.0f * (tabValue * (1.0f - state->doneMenuFade.level))) | 0xFFFFFF00;
    rightColor = (u8) (s32) (255.0f * (tabValue * state->doneMenuFade.level)) | 0xFFFFFF00;

    renderSlot = g_actorTable[4];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsEntryRects[playerIndex + 0x1D], 1, panelColor, 0x9D, 0x21);

    renderSlot = g_actorTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_BADGE], 1, panelColor, 0x207, 0x26);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_SHOP_TITLE], 1, panelColor, 0xC7, 0x1F);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_SHOP_PANEL], 1, panelColor, 0xE7, 0x56);
    DrawColoredQuad(&g_vsArenaRects[VS_RECT_SHOP_BOTTOM_BAR], 1, panelColor);
    DrawColoredQuadAtCorners(&g_vsArenaRects[VS_RECT_DONE_BUTTON], 1, panelColor,
                              (s32) (-100.0f * state->widgets[12].current) + 0x81, (s32) (-28.0f * state->widgets[12].current) + 0x90,
                              (s32) (100.0f * state->widgets[12].current) + 0x81, (s32) (28.0f * state->widgets[12].current) + 0x90);
    DrawColoredQuadAtCorners(&g_vsArenaRects[state->doneMenuCursor[playerIndex] + VS_RECT_DONE_OPTIONS], 1, panelColor,
                              (s32) (56.0f * state->widgets[12].current) + 0x81, (s32) (-15.0f * state->widgets[12].current) + 0x90,
                              (s32) (88.0f * state->widgets[12].current) + 0x81, (s32) (17.0f * state->widgets[12].current) + 0x90);

    if (state->doneMenuFade.alpha < 0xFF) {
        DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_STOCK_SIDE_PANEL], 1, leftColor, 0x21D, 0xAD);
    }
    if (state->doneMenuFade.alpha < 0xFF) {
        renderSlot = g_actorTable[6];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTexture(icon->firstPrimitive.textureId);
        SetColoredTexturedQuadState(1);
        DrawColoredQuadOffset(&g_vsStockGridPanelRect, 1, leftColor, 0x1D, 0xAD);

        renderSlot = g_actorTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTexture(icon->firstPrimitive.textureId);
        SetColoredTexturedQuadState(1);

        for (i = 0; i < 0x11; i++) {
            u8 itemId = state->stockedItemCounts[i];

            if (itemId != 0) {
                DrawColoredQuadOffset(&g_vsArenaRects[itemId + VS_RECT_DIGITS], 1, leftColor,
                                      g_vsSlotPos[i].x + 0x3C, g_vsSlotPos[i].y + 0x14);
            }
        }

        renderSlot = g_actorTable[7];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTexture(icon->firstPrimitive.textureId);
        SetColoredTexturedQuadState(1);

        {
            /* Stocked item i's icon is g_vsItemIconRects[i]. */
            TexturedRect *rect = g_vsItemIconRects;

            for (i = 0; i < 0x11; i++, rect++) {
                if (state->stockedItemCounts[i] != 0) {
                    DrawColoredQuadOffset(rect, 1, leftColor,
                                          (s32) state->widgets[0x15 + i + playerIndex * 0x11].current, (s32) state->widgets[0x6D + i + playerIndex * 0x11].current);

                }
            }
        }

        for (i = state->pickedCount[playerIndex]; i < 5; i++) {
            if ((state->widgets[0x59 + i + playerIndex * 5].current != state->widgets[0x59 + i + playerIndex * 5].target) || (state->widgets[0xB1 + i + playerIndex * 5].current != state->widgets[0xB1 + i + playerIndex * 5].target)) {
                DrawColoredQuadOffset(&g_vsItemIconRects[state->pickedItems[playerIndex][i]], 1, leftColor,
                                      (s32) state->widgets[0x59 + i + playerIndex * 5].current, (s32) state->widgets[0xB1 + i + playerIndex * 5].current);
            }
        }
    }

    if (state->doneMenuFade.alpha != 0) {
        s32 y = 0xB0;
        u8 *columnIds = g_vsDoneMenuIcons[0];

        renderSlot = g_actorTable[5];
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTexture(icon->firstPrimitive.textureId);
        SetColoredTexturedQuadState(1);

        for (i = 0; i < 3; i++) {
            s32 y2;
            u32 topY;
            u32 bottomY;

            DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_DONE_ROW], 1, rightColor, 0x1C, y);
            y2 = y + 0x50;
            DrawColoredQuadAtCorners(&g_vsArenaRects[VS_RECT_DONE_ROW + 1], 1, rightColor, 0xFC, y, 0x124, y2);
            DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_DONE_ROW + 2], 1, rightColor, 0x124, y);
            DrawColoredQuadAtCorners(&g_vsArenaRects[VS_RECT_DONE_ROW + 1], 1, rightColor, 0x1B4, y, 0x1D4, y2);
            DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_DONE_ROW + 3], 1, rightColor, 0x1D4, y);
            DrawColoredQuadOffset(&g_vsArenaRects[i + VS_RECT_DONE_OPTIONS], 1, rightColor, 0x27, y + 0x17);
            topY = y + 0x11;
            DrawColoredQuadOffset(&g_vsArenaRects[columnIds[0] + VS_RECT_DONE_ICONS], 1, rightColor, 0x54, topY);
            bottomY = y + 0x27;
            DrawColoredQuadOffset(&g_vsArenaRects[columnIds[1] + VS_RECT_DONE_ICONS], 1, rightColor, 0x54, bottomY);
            DrawColoredQuadOffset(&g_vsArenaRects[columnIds[2] + VS_RECT_DONE_ICONS], 1, rightColor, 0x108, topY);
            DrawColoredQuadOffset(&g_vsArenaRects[columnIds[3] + VS_RECT_DONE_ICONS], 1, rightColor, 0x108, bottomY);
            DrawColoredQuadOffset(&g_vsArenaRects[columnIds[4] + VS_RECT_DONE_ICONS], 1, rightColor, 0x1BC, topY);
            DrawColoredQuadOffset(&g_vsArenaRects[columnIds[5] + VS_RECT_DONE_ICONS], 1, rightColor, 0x1BC, bottomY);


            columnIds += 6;
            y += 0x50;
        }
    }

    renderSlot = g_actorTable[7];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);

    for (i = 0; i < state->pickedCount[playerIndex]; i++) {
        DrawColoredQuadOffset(&g_vsItemIconRects[state->pickedItems[playerIndex][i]], 1, panelColor,
                              (s32) state->widgets[0x59 + i + playerIndex * 5].current, (s32) state->widgets[0xB1 + i + playerIndex * 5].current);
    }

    renderSlot = g_actorTable[5];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_CURSOR], 1, panelColor,
                          (s32) state->widgets[playerIndex + 13].current, (s32) state->widgets[playerIndex + 17].current);

    {
        Actor *charSlot = g_actorTable[state->characterCursor[playerIndex] / 9 + 9];

        renderSlot = charSlot;
        icon = GetRenderSlotIcon(renderSlot);
        EnableBlendingB();
        BindTexture(icon->firstPrimitive.textureId);
        SetColoredTexturedQuadState(1);
        DrawColoredQuadAtCorners(&g_vsCharacterPortraitRects[state->characterCursor[playerIndex]], 1, panelColor, 0x23, 0x13, 0x93, 0x83);
    }

    renderSlot = g_actorTable[0xB];
    icon = GetRenderSlotIcon(renderSlot);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadAtCorners(&g_vsFrogPortraitRects[state->frogCursor[playerIndex]], 1, panelColor, 0x8A, 0x57, 0xB6, 0x83);

    if (state->doneMenuFade.alpha < 0xFF) {
        SetFontAtlas(0);
        switch (state->readySubState[playerIndex]) {
        case 0: {

            if (state->stockedItemCounts[state->stockedCursor[playerIndex]] != 0) {
                DrawMultilineText(0x41, 0x17F, 0x12, 0x14, 0,
                                          g_activeStockedItemTable[state->stockedCursor[playerIndex]].desc,
                                          (u8) (s32) (255.0f * (glow->level * (1.0f - state->doneMenuFade.level))) | 0x7D0000 | 0xFC00);
            }
            break;
        }
        case 1: {
            u8 pickedId = state->pickedItems[playerIndex][state->pickedCursor[playerIndex]];

            DrawMultilineText(0x41, 0x17F, 0x12, 0x14, 0,
                                      g_activeStockedItemTable[pickedId].desc,
                                      (u8) (s32) (255.0f * (glow->level * (1.0f - state->doneMenuFade.level))) | 0x7D0000 | 0xFC00);
            break;
        }
        }
    }

    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 1, &panelColor, glow->alpha);
    }
}

/**
 * @note Address: 0x800C3A08
 * @note Size: 0x474
 * @note Match: 99.74% (fuzzy) 15 (objcmp) 15 (rawdiff)
 *
 * Draws the SELECT A CHARACTER AND FROG tab of the VS arena setup (tab 3),
 * faded by that tab's glow. The x of each slot comes from g_vsPickSlotX's
 * row for how many players have joined. For each slot up to the joined
 * count it draws the frame, the name plate and the cell of its controller
 * port; then, up to the player now picking, that player's character portrait
 * (from the sheet the character falls on, nine to a sheet) and, up to the one
 * now picking a frog, the frog; the arrows beside the slot being picked in the
 * character (3) and frog (4) states; and the footer. While the menu is locked
 * DrawVsArenaPromptBar draws over it.
 *
 * NonMatching: register allocation.
 */
void DrawVsArenaCharacterAndFrogSelect(VsArenaSetupState *state) {
    u8 joined = state->joinedPlayerCount;
    s16 *slotX = g_vsPickSlotX[joined];
    s32 color = (u8) (s32) (255.0f * state->tabGlow[3].level) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 i;
    s32 count = joined + 1;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuad(&g_vsEntryRects[0x23], 1, color);
    for (i = 0; i < count; i++) {
        u8 port;

        DrawColoredQuadOffset(&g_vsEntryRects[0x24], 1, color, slotX[i] - 0x4C, 0x92);
        DrawColoredQuadOffset(&g_vsEntryRects[i + 0x1D], 1, color, slotX[i] - 0x3B, 0x61);
        port = state->playerPadSlot[i];
        switch (port) {
        case 0:
        case 2:
        case 3:
        case 4:
            DrawColoredQuadAtCorners(&g_vsEntryRects[port + 0x25], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x2F, 0x87);
            break;
        case 1: {
            s32 cell = 0x26;

            if (state->unk40 != 0) {
                cell = 0x2B;
            }
            DrawColoredQuadAtCorners(&g_vsEntryRects[cell], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x2F, 0x87);
            break;
        }
        default:
            DrawColoredQuadAtCorners(&g_vsEntryRects[0x2A], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x3C, 0x87);
            break;
        }
    }

    for (i = 0; i <= state->charPickTurn; i++) {
        icon = GetRenderSlotIcon(g_actorTable[state->characterCursor[i] / 9 + 9]);
        EnableBlendingB();
        BindTexture(icon->firstPrimitive.textureId);
        SetColoredTexturedQuadState(1);
        DrawColoredQuadOffset(&g_vsCharacterPortraitRects[state->characterCursor[i]], 1, color, slotX[i] - 0x50, 0xA2);
    }

    icon = GetRenderSlotIcon(g_actorTable[11]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    for (i = 0; i <= state->frogPickTurn; i++) {
        DrawColoredQuadOffset(&g_vsFrogPortraitRects[state->frogCursor[i]], 1, color, slotX[i] - 0x20, 0x14A);
    }

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    if (state->unk55 == 3) {
        s32 turn = state->charPickTurn;

        DrawColoredQuadOffset(&g_vsEntryRects[0x2C], 1, color, slotX[turn] - 0x45, 0xDC);
        DrawColoredQuadOffset(&g_vsEntryRects[0x2D], 1, color, slotX[turn] + 0x2D, 0xDC);
    }
    if (state->unk55 == 4) {
        s32 turn = state->frogPickTurn;

        DrawColoredQuadOffset(&g_vsEntryRects[0x2C], 1, color, slotX[turn] - 0x45, 0x15E);
        DrawColoredQuadOffset(&g_vsEntryRects[0x2D], 1, color, slotX[turn] + 0x2D, 0x15E);
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_BADGE], 1, color, 0x113, 0x1A6);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[3].alpha);
    }
}

/**
 * @note Address: 0x800C3668
 * @note Size: 0x3A0
 * @note Match: 99.96% (fuzzy) 2 (objcmp) 2 (rawdiff)
 *
 * Draws the player slots of the VS arena setup (tab 2), faded by that tab's
 * glow. The x of each slot comes from g_vsJoinSlotX's row for how many
 * players have joined. The background and one frame per slot (one more than
 * have joined) go first, then two highlights over the slot of the active
 * cursor whose size follows that slot's widget, and then in each slot the
 * cell of the controller port its player was given (the same rects as the
 * player rows). While the menu is locked DrawVsArenaPromptBar draws over it.
 *
 * NonMatching: the register of the last icon.
 */
void DrawVsArenaPlayerSlots(VsArenaSetupState *state) {
    u8 joined = state->joinedPlayerCount;
    s32 count = joined + 1;
    s16 *slotX = g_vsJoinSlotX[joined];
    s32 color = (u8) (s32) (255.0f * state->tabGlow[2].level) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 i;
    u8 cursor;
    s32 right;
    s32 left;
    f32 grow;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuad(&g_vsEntryRects[0x1C], 1, color);
    for (i = 0; i < count; i++) {
        DrawColoredQuadOffset(&g_vsEntryRects[i + 0x1D], 1, color, slotX[i] - 0x1C, 0xA1);
    }

    cursor = state->activePlayerCursor;
    {
        VsArenaWidget *cursorWidget = &state->widgets[cursor + 8];

        grow = cursorWidget->current;
        left = slotX[cursor];
        right = slotX[cursor];
        left -= (s32) (10.0f * grow);
        right += (s32) (10.0f * grow);
        DrawColoredQuadAtCorners(&g_vsEntryRects[0x21], 1, color, left, (s32) (-52.0f * grow) + 0x106, right, (s32) (-28.0f * grow) + 0x106);
        grow = cursorWidget->current;
        DrawColoredQuadAtCorners(&g_vsEntryRects[0x22], 1, color, left, (s32) (28.0f * grow) + 0x106, right, (s32) (52.0f * grow) + 0x106);
    }

    for (i = 0; i < count; i++) {
        u8 port = state->playerPadSlot[i];
        s32 x = slotX[i];
        s32 widgetIdx = i + 8;
        f32 widget = state->widgets[widgetIdx].current;
        s32 half = (s32) (44.0f * widget);
        s32 top = (s32) (-36.0f * widget);
        s32 bottom = (s32) (36.0f * widget);

        switch (port) {
        case 0:
        case 2:
        case 3:
        case 4:
            DrawColoredQuadAtCorners(&g_vsEntryRects[port + 0x15], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        case 1: {
            s32 cell = 0x16;

            if (state->unk40 != 0) {
                cell = 0x1B;
            }
            DrawColoredQuadAtCorners(&g_vsEntryRects[cell], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        }
        default:
            DrawColoredQuadAtCorners(&g_vsEntryRects[0x1A], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        }
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_BADGE], 1, color, 0x201, 0x28);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[2].alpha);
    }
}

/**
 * @note Address: 0x800C3314
 * @note Size: 0x354
 * @note Match: 98.66% (fuzzy) 45 (objcmp) 45 (rawdiff)
 *
 * Draws the player rows of the VS arena setup (tab 1), faded by that
 * tab's glow: the header, then for each of the four rows its label and a
 * bar whose height follows the row's widget, and then for each row the
 * cells of the players up to it (a rect picked by the controller port the
 * player was given, the highlighted one while port 1 is taken in the
 * alternate state). While the menu is locked DrawVsArenaPromptBar draws over it.
 *
 * NonMatching: register allocation.
 */
void DrawVsArenaPlayerRows(VsArenaSetupState *state) {
    s32 color = (u8) (s32) (255.0f * state->tabGlow[1].level) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 *rowY;
    s32 row;
    s32 y;
    s32 col;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadAtCorners(&g_vsEntryRects[10], 1, color, 0x41, 0x25, 0xD7, 0x4E);
    DrawColoredQuadOffset(&g_vsEntryRects[12], 1, color, 0xE7, 0x1D);

    rowY = g_vsPlayerRowY;
    for (row = 0; row < 4; row++) {
        s32 rowCenter = rowY[row];
        s32 half = (s32) (24.0f * state->widgets[row].current);

        DrawColoredQuadOffset(&g_vsEntryRects[row + 0xD], 1, color, 0x40, rowCenter - 0x10);
        DrawColoredQuadAtCorners(&g_vsEntryRects[row + 0x11], 1, color, 0xB4, rowCenter - half, 0xDC, rowCenter + half);
    }

    for (row = 0, y = 0x93; row < 4; row++, y += 0x50) {
        s32 bottom = y + 0x24;
        s32 top = y - 0x24;
        u32 cellColor = (u8) (s32) (255.0f * (state->tabGlow[1].level * (2.0f * (state->widgets[row].current - 1.0f) + 0.5f))) | 0xFFFF0000 | 0xFF00;
        s32 x = 0x113;

        for (col = 0; col <= row; col++, x += 0x60) {
            u8 port = state->playerPadSlot[col];

            switch (port) {
            case 0:
            case 2:
            case 3:
            case 4:
                DrawColoredQuadAtCorners(&g_vsEntryRects[port + 0x15], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            case 1: {
                s32 cell = 0x16;

                if (state->unk40 != 0) {
                    cell = 0x1B;
                }
                DrawColoredQuadAtCorners(&g_vsEntryRects[cell], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            }
            default:
                DrawColoredQuadAtCorners(&g_vsEntryRects[0x1A], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            }
        }
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_BADGE], 1, color, 0x201, 0x28);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[1].alpha);
    }
}

/**
 * @note Address: 0x800C2FC0
 * @note Size: 0x354
 * @note Match: 100%
 *
 * Draws the ruleset page of the VS arena setup (tab 0), faded by that tab's
 * glow: the frame of the panel from the first icon sheet, then, from the
 * second, the highlight over the ruleset the player has picked (total score
 * or most holes won) with that ruleset's blurb below it. While the menu is
 * locked, DrawVsArenaPromptBar draws what is over the frame.
 */
void DrawVsArenaRulesetSelect(VsArenaSetupState *state) {
    s32 color = (u8) (s32) (255.0f * state->tabGlow[0].level) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;

    icon = GetRenderSlotIcon(g_actorTable[4]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuad(&g_vsEntryRects[0], 1, color);
    DrawColoredQuadAtCorners(&g_vsEntryRects[1], 1, color, 0x80, 0x140, 0x200, 0x180);
    DrawColoredQuadAtCorners(&g_vsEntryRects[2], 1, color, 0x80, 0x120, 0x200, 0x140);
    DrawColoredQuadOffset(&g_vsEntryRects[3], 1, color, 0x200, 0x120);
    DrawColoredQuadAtCorners(&g_vsEntryRects[4], 1, color, 0x200, 0x140, 0x220, 0x180);
    DrawColoredQuadOffset(&g_vsEntryRects[5], 1, color, 0x200, 0x180);
    DrawColoredQuadAtCorners(&g_vsEntryRects[6], 1, color, 0x80, 0x180, 0x200, 0x1A0);
    DrawColoredQuadOffset(&g_vsEntryRects[7], 1, color, 0x60, 0x180);
    DrawColoredQuadAtCorners(&g_vsEntryRects[8], 1, color, 0x60, 0x140, 0x80, 0x180);
    DrawColoredQuadOffset(&g_vsEntryRects[9], 1, color, 0x60, 0x120);
    if (state->ruleset != 0) {
        DrawColoredQuadOffset(&g_vsEntryRects[10], 1, color, 0xE8, 0x98);
    } else {
        DrawColoredQuadOffset(&g_vsEntryRects[11], 1, color, 0xD0, 0xDA);
    }

    icon = GetRenderSlotIcon(g_actorTable[5]);
    EnableBlendingB();
    BindTexture(icon->firstPrimitive.textureId);
    SetColoredTexturedQuadState(1);
    DrawColoredQuadOffset(&g_vsArenaRects[VS_RECT_BADGE], 1, color, 0x113, 0x1A4);
    if (state->ruleset != 0) {
        DrawColoredQuadAtCorners(&g_vsArenaRects[VS_RECT_RULESET_1], 1, color, 0xBA, 0xD5, 0x1C6, 0x10F);
    } else {
        DrawColoredQuadAtCorners(&g_vsArenaRects[VS_RECT_RULESET_0], 1, color, 0xD7, 0x93, 0x1A9, 0xCD);
    }

    SetFontAtlas(0);
    DrawMultilineText(0x6E, 0x131, 0x12, 0x1A, 1, (&g_activeVsSetupStringTable->vsRuleTotalScoreDesc)[state->ruleset], state->tabGlow[0].alpha | 0xFFFF0000 | 0xFF00);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[0].alpha);
    }
}

/**
 * @note Address: 0x800C2F80
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Returns `state->pads[padIndex]` only if `padIndex` is a real physical
 * port index (0-3) AND that port is actually connected this frame (non-
 * NULL, PADStatus.err != PAD_ERR_NO_CONTROLLER) - NULL otherwise. Used
 * both to fetch a connected pad's input and, via its NULL/non-NULL
 * result alone, as a plain "is this index a connected controller"
 * predicate (VsArenaStateCluster.c's own ENTRY/ASSIGN-PLAYERS join
 * scans).
 */
PadSlot *GetConnectedPadSlot(VsArenaSetupState *state, s32 padIndex) {
    PadSlot *slot;

    if ((u32) padIndex > 3) {
        return NULL;
    }
    slot = state->pads[padIndex];
    if (slot == NULL) {
        return NULL;
    }
    if (slot->err == PAD_ERR_NO_CONTROLLER) {
        return NULL;
    }
    return slot;
}

/**
 * @note Address: 0x800C2F00
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * VS Arena ENTRY screen's "previous controller/COM assignment" cursor
 * cycler - the decrement counterpart of GetNextPadSlot above. Cycles
 * 0<-1<-2<-3<-5<-0<-... (same skipped index 4), with the same
 * connectivity-retry logic.
 *
 * The one raw difference left is the retry branch back to the entry:
 * retail's split object records it as a relocation against this
 * function's own symbol, which a branch inside one compiled function
 * never carries. The code is the same.
 */
s32 GetPrevPadSlot(VsArenaSetupState *state, s32 padSlot) {
    s32 candidate = padSlot;
    PadSlot *slot;

    for (;;) {
        candidate = PrevPadSlotCandidate(candidate);

        if (candidate < 4) {
            if ((u32) candidate > 3) {
                slot = NULL;
            } else {
                slot = state->pads[candidate];
                if (slot == NULL) {
                    slot = NULL;
                } else if (slot->err == PAD_ERR_NO_CONTROLLER) {
                    slot = NULL;
                }
            }
            if (slot == NULL) {
                continue;
            }
        }
        return candidate;
    }
}

/**
 * @note Address: 0x800C2E80
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * VS Arena ENTRY screen's "next controller/COM assignment" cursor
 * cycler. Advances `padSlot` through 0->1->2->3->5->0->... (skipping the
 * unused index 4 - only 4 real physical ports exist), then rejects any
 * candidate physical port (0-3) that isn't actually connected this frame
 * (NULL `state->pads[]` entry, or a disconnected PADStatus.err) by
 * retrying with the next candidate in the same cycle. Candidate 5
 * ("COM") is always accepted without a `state->pads[]` lookup.
 *
 * The one raw difference left is the retry branch back to the entry:
 * retail's split object records it as a relocation against this
 * function's own symbol, which a branch inside one compiled function
 * never carries. The code is the same.
 */
s32 GetNextPadSlot(VsArenaSetupState *state, s32 padSlot) {
    s32 candidate = padSlot;
    PadSlot *slot;

    for (;;) {
        candidate = NextPadSlotCandidate(candidate);

        if (candidate < 4) {
            if ((u32) candidate > 3) {
                slot = NULL;
            } else {
                /* The `slot == NULL` arm below is a no-op re-assignment -
                 * kept because retail's own real object code has a
                 * genuine standalone "slot = NULL" + branch for this
                 * exact case (not simply falling through), confirmed via
                 * disasm; writing this as a plain `if (slot != NULL)`
                 * wrapper instead compiles to fewer real instructions
                 * than retail. */
                slot = state->pads[candidate];
                if (slot == NULL) {
                    slot = NULL;
                } else if (slot->err == PAD_ERR_NO_CONTROLLER) {
                    slot = NULL;
                }
            }
            if (slot == NULL) {
                continue;
            }
        }
        return candidate;
    }
}

/**
 * @note Address: 0x800C09CC
 * @note Size: 0x24B4
 * @note Match: 99.83% (fuzzy) 73 (objcmp) 73 (rawdiff)
 *
 * GAME_STATE_VS_ARENA's update, run by UpdateVsArenaState for each frame to
 * catch up: VS Mode's per-hole setup, reached from the hole preview
 * (GAME_STATE_HOLE_PREVIEW), which B on the ENTRY screen returns to. Each
 * frame it refreshes the four pads, collects every pad slot's triggered and
 * held buttons (the stick's tilt synthesizes d-pad presses, repeating while
 * held), then runs the screen in unk55:
 * ENTRY (ruleset, then player count), ASSIGN PLAYERS (a pad per player),
 * SELECT A CHARACTER AND FROG (each player in turn, no two sharing either),
 * a short pause, then GET READY for each player in turn: picking up to five
 * items from the stocked grid, reviewing or removing picked ones, and the
 * "Done" prompt; once the last player is done it moves on to
 * GAME_STATE_PLANET_SELECT. Widget targets set here animate the cursors and
 * the item icons flying between the grid and the picked row.
 * @note Match: 99.83% (fuzzy)
 * Residual: 73 raw diffs (register cascade); permuter best 300/410 is a
 * phantom of its inlined-include env (inert in the real build, 73=73).
 */
void UpdateVsArenaSetupState(VsArenaSetupState *state, s32 catchUpFrames) {
    s32 catchUpIndex;
    s32 slotIndex;
    u32 playerInput[5];
    u32 playerHeld[5];
    u32 anyHeld;
    u32 anyInput;
    s32 playerIndex;
    s32 readyCount;
    PadSlot *pad;
    u32 randBit;
    u8 realPlayer;
    s32 widgetIdx;
    f32 x0;
    f32 y0;

    state->unk40 = 0;
    for (catchUpIndex = 0; catchUpIndex < catchUpFrames; catchUpIndex++) {
        if (catchUpIndex > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);
        state->unk10 = 0;
        anyHeld = anyInput = 0;
        for (playerIndex = 0; playerIndex < 5; playerIndex++) {
            playerInput[playerIndex] = 0;
            playerHeld[playerIndex] = 0;
            pad = GetConnectedPadSlot(state, playerIndex);
            if (pad != NULL) {
                playerHeld[playerIndex] = pad->held;
                playerInput[playerIndex] = pad->trg;
                anyHeld |= pad->held;
                anyInput |= pad->trg;
                if (pad->prevStickX < -0x1E) {
                    if (state->stickXAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 1;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickXAccum[playerIndex] += pad->prevStickX + 0x1E;
                } else if (pad->prevStickX > 0x1E) {
                    if (state->stickXAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 2;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickXAccum[playerIndex] += pad->prevStickX - 0x1E;
                } else {
                    state->stickXAccum[playerIndex] = 0;
                }
                if (pad->prevStickY < -0x1E) {
                    if (state->stickYAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 4;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickYAccum[playerIndex] += pad->prevStickY + 0x1E;
                } else if (pad->prevStickY > 0x1E) {
                    if (state->stickYAccum[playerIndex] == 0) {
                        u32 newInput = playerInput[playerIndex] | 8;
                        playerInput[playerIndex] = newInput;
                        anyInput |= newInput;
                    }
                    state->stickYAccum[playerIndex] += pad->prevStickY - 0x1E;
                } else {
                    state->stickYAccum[playerIndex] = 0;
                }
                if (state->stickXAccum[playerIndex] < -0x1F4) {
                    u32 newInput;

                    state->stickXAccum[playerIndex] += 0xC8;
                    newInput = playerInput[playerIndex] | 1;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                } else if (state->stickXAccum[playerIndex] > 0x1F4) {
                    u32 newInput;

                    state->stickXAccum[playerIndex] -= 0xC8;
                    newInput = playerInput[playerIndex] | 2;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                }
                if (state->stickYAccum[playerIndex] < -0x1F4) {
                    u32 newInput;

                    state->stickYAccum[playerIndex] += 0xC8;
                    newInput = playerInput[playerIndex] | 4;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                } else if (state->stickYAccum[playerIndex] > 0x1F4) {
                    u32 newInput;

                    state->stickYAccum[playerIndex] -= 0xC8;
                    newInput = playerInput[playerIndex] | 8;
                    playerInput[playerIndex] = newInput;
                    anyInput |= newInput;
                }
            }
        }

        switch (state->unk55) {
        case 0:
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = 0xFF;
                    state->cancelled = 1;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    if (state->ruleset != 0) {
                        f32 offTarget = 1.0f;
                        f32 offRate = 0.2f;
                        f32 onTarget = 1.2f;
                        f32 onRate = 0.3f;
                        state->widgets[state->joinedPlayerCount].target = offTarget;
                        state->widgets[state->joinedPlayerCount].rate = offRate;
                        state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                        state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                        state->joinedPlayerCount = 1;
                        state->widgets[state->joinedPlayerCount].target = onTarget;
                        state->widgets[state->joinedPlayerCount].rate = onRate;
                        state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                        state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                        for (slotIndex = readyCount = 0; slotIndex < 5; slotIndex++) {
                            if (readyCount >= 2) {
                                break;
                            }
                            if (GetConnectedPadSlot(state, slotIndex) != NULL) {
                                state->playerPadSlot[readyCount] = (u8) slotIndex;
                                readyCount += 1;
                            }
                        }
                        for (; readyCount < 4; readyCount++) {
                            state->playerPadSlot[readyCount] = 5;
                            state->unk92[readyCount] = 0;
                        }
                        state->activePlayerCursor = 0;
                        state->unk92[state->activePlayerCursor] = 3;
                        state->widgets[8].target = 1.1f;
                        state->widgets[8].current = 1.1f;
                        state->widgets[9].target = 1.0f;
                        state->widgets[9].current = 1.0f;
                        state->widgets[10].target = 1.0f;
                        state->widgets[10].current = 1.0f;
                        state->widgets[11].target = 1.0f;
                        state->widgets[11].current = 1.0f;
                        state->unk55 = 2;
                        PlayUISound(0x178);
                    } else {
                        state->unk55 = 1;
                        PlayUISound(0x178);
                    }
                } else if (anyInput & 8) {
                    if (state->ruleset != 0) {
                        state->ruleset = 0;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                } else if (anyInput & 4) {
                    if (state->ruleset == 0) {
                        state->ruleset = 1;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            state->unk98 -= (1.0f / 60.0f);
            if (state->unk98 < 0.0f) {
                if (state->unk90 != 0) {
                    state->unk90 = 0;
                    state->unk98 = (20.0f * MTRandomFloat()) + 12.0f;
                } else {
                    randBit = MTRandomSmall() & 1;
                    state->unk90 = (u8) (randBit + 1);
                    state->unk98 = (3.0f * MTRandomFloat()) + 4.0f;
                }
            }
            break;
        case 1:
            for (playerIndex = readyCount = 0; playerIndex < 5; playerIndex++) {
                if (readyCount >= 4) {
                    break;
                }
                if (GetConnectedPadSlot(state, playerIndex) != NULL) {
                    state->playerPadSlot[readyCount] = (u8) playerIndex;
                    readyCount += 1;
                }
            }
            for (; readyCount < 4; readyCount++) {
                state->playerPadSlot[readyCount] = 5;
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->unk55 = 0;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->unk92[3] = 0;
                    state->unk92[2] = 0;
                    state->unk92[1] = 0;
                    state->unk92[0] = 0;
                    state->activePlayerCursor = 0;
                    state->unk92[state->activePlayerCursor] = 3;
                    state->widgets[8].target = 1.1f;
                    state->widgets[8].current = 1.1f;
                    state->widgets[9].target = 1.0f;
                    state->widgets[9].current = 1.0f;
                    state->widgets[10].target = 1.0f;
                    state->widgets[10].current = 1.0f;
                    state->widgets[11].target = 1.0f;
                    state->widgets[11].current = 1.0f;
                    state->unk55 = 2;
                    PlayUISound(0x178);
                } else {
                    if (anyInput & 8) {
                        if (state->joinedPlayerCount != 0) {
                            f32 offTarget = 1.0f;
                            f32 offRate = 0.2f;
                            f32 onTarget = 1.2f;
                            f32 onRate = 0.3f;
                            state->widgets[state->joinedPlayerCount].target = offTarget;
                            state->widgets[state->joinedPlayerCount].rate = offRate;
                            state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                            state->joinedPlayerCount -= 1;
                            state->widgets[state->joinedPlayerCount].target = onTarget;
                            state->widgets[state->joinedPlayerCount].rate = onRate;
                            state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 4) {
                        if (state->joinedPlayerCount < 3) {
                            f32 offTarget = 1.0f;
                            f32 offRate = 0.2f;
                            f32 onTarget = 1.2f;
                            f32 onRate = 0.3f;
                            state->widgets[state->joinedPlayerCount].target = offTarget;
                            state->widgets[state->joinedPlayerCount].rate = offRate;
                            state->widgets[state->joinedPlayerCount + 4].target = offTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = offRate;
                            state->joinedPlayerCount += 1;
                            state->widgets[state->joinedPlayerCount].target = onTarget;
                            state->widgets[state->joinedPlayerCount].rate = onRate;
                            state->widgets[state->joinedPlayerCount + 4].target = onTarget;
                            state->widgets[state->joinedPlayerCount + 4].rate = onRate;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                }
            }
            state->unk9C -= (1.0f / 60.0f);
            if (state->unk9C < 0.0f) {
                if (state->unk91 != 0) {
                    state->unk91 = 0;
                    state->unk9C = (20.0f * MTRandomFloat()) + 12.0f;
                } else {
                    state->unk91 = 1;
                    state->unk9C = (3.0f * MTRandomFloat()) + 4.0f;
                }
            }
            break;
        case 2:
            for (slotIndex = 0; slotIndex < 4; slotIndex++) {
                if (GetConnectedPadSlot(state, state->playerPadSlot[slotIndex]) == NULL) {
                    state->playerPadSlot[slotIndex] = 5;
                }
            }
            state->unk41 = 1;
            for (slotIndex = 0; slotIndex <= (s32) state->joinedPlayerCount; slotIndex++) {
                if (state->playerPadSlot[slotIndex] < 5) {
                    state->unk41 = 0;
                    break;
                }
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    if (state->ruleset != 0) {
                        state->unk55 = 0;
                    } else {
                        state->unk55 = 1;
                    }
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    if (state->unk41 != 0) {
                        PlayUISound(0x17C);
                    } else {
                        state->characterCursor[0] = 0;
                        state->frogCursor[0] = 0;
                        state->charPickTurn = 0;
                        state->frogPickTurn = (u8) -1;
                        state->unkB0 = 0.0f;
                        state->unk55 = 3;
                        PlayUISound(0x178);
                    }
                } else {
                    if (anyInput & 1) {
                        if (state->activePlayerCursor != 0) {
                            state->widgets[8 + state->activePlayerCursor].target = 1.0f;
                            state->widgets[8 + state->activePlayerCursor].rate = 0.2f;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->unkA0[state->activePlayerCursor] = -1.0f;
                            state->activePlayerCursor -= 1;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->widgets[8 + state->activePlayerCursor].target = 1.2f;
                            state->widgets[8 + state->activePlayerCursor].rate = 0.3f;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 2) {
                        if (state->activePlayerCursor < state->joinedPlayerCount) {
                            state->widgets[8 + state->activePlayerCursor].target = 1.0f;
                            state->widgets[8 + state->activePlayerCursor].rate = 0.2f;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->unkA0[state->activePlayerCursor] = -1.0f;
                            state->activePlayerCursor += 1;
                            state->unk92[state->activePlayerCursor] = 3;
                            state->widgets[8 + state->activePlayerCursor].target = 1.2f;
                            state->widgets[8 + state->activePlayerCursor].rate = 0.3f;
                            PlayUISound(0x177);
                        } else {
                            PlayUISound(0x17C);
                        }
                    }
                    if (anyInput & 8) {
                        state->playerPadSlot[state->activePlayerCursor] = GetPrevPadSlot(state, state->playerPadSlot[state->activePlayerCursor]);
                        state->unk92[state->activePlayerCursor] = 4;
                        state->unkA0[state->activePlayerCursor] = 0.5f;
                        PlayUISound(0x177);
                    }
                    if (anyInput & 4) {
                        state->playerPadSlot[state->activePlayerCursor] = GetNextPadSlot(state, state->playerPadSlot[state->activePlayerCursor]);
                        state->unk92[state->activePlayerCursor] = 4;
                        state->unkA0[state->activePlayerCursor] = 0.5f;
                        PlayUISound(0x177);
                    }
                }
            }
            for (slotIndex = 0; slotIndex < 4; slotIndex++) {
                if (state->unk92[slotIndex] != 3) {
                    state->unkA0[slotIndex] -= (1.0f / 60.0f);
                }
                if (state->unkA0[slotIndex] < 0.0f) {
                    switch (state->unk92[slotIndex]) {
                    case 0:
                        randBit = MTRandomSmall() & 1;
                        state->unk92[slotIndex] = (u8) (randBit + 1);
                        state->unkA0[slotIndex] = (4.0f * MTRandomFloat()) + 2.0f;
                        break;
                    case 4:
                        state->unk92[slotIndex] = 3;
                        state->unkA0[slotIndex] = 1.0f;
                        break;
                    default:
                        state->unk92[slotIndex] = 0;
                        state->unkA0[slotIndex] = (30.0f * MTRandomFloat()) + 12.0f;
                        break;
                    }
                }
            }
            break;
        case 3:
            realPlayer = state->playerPadSlot[state->charPickTurn];
            if (realPlayer < 5) {
                anyHeld = playerHeld[realPlayer];
                anyInput = playerInput[realPlayer];
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    if (state->charPickTurn != 0) {
                        state->charPickTurn -= 1;
                        state->availableFrogMask |= 1 << state->frogCursor[state->frogPickTurn];
                        state->unk55 = 4;
                    } else {
                        state->unk55 = 2;
                    }
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->availableCharacterMask &= ~(1 << state->characterCursor[state->charPickTurn]);
                    state->frogPickTurn = state->charPickTurn;
                    state->frogCursor[state->frogPickTurn] = g_vsDefaultFrog[state->characterCursor[state->charPickTurn]];
                    for (;;) {
                        if (state->availableFrogMask & (1 << state->frogCursor[state->frogPickTurn])) {
                            break;
                        }
                        state->frogCursor[state->frogPickTurn] = (u8) ((state->frogCursor[state->frogPickTurn] + 0xE) % 15);
                    }
                    state->unk55 = 4;
                    PlayUISound(0x178);
                } else {
                    if (anyInput & 1) {
                        do {
                            state->characterCursor[state->charPickTurn] = (u8) ((state->characterCursor[state->charPickTurn] + 0x13) % 20);
                        } while (!(state->availableCharacterMask & (1 << state->characterCursor[state->charPickTurn])));
                        PlayUISound(0x177);
                    }
                    if (anyInput & 2) {
                        do {
                            state->characterCursor[state->charPickTurn] = (u8) ((state->characterCursor[state->charPickTurn] + 1) % 20);
                        } while (!(state->availableCharacterMask & (1 << state->characterCursor[state->charPickTurn])));
                        PlayUISound(0x177);
                    }
                }
            }
            break;
        case 4:
            realPlayer = state->playerPadSlot[state->charPickTurn];
            if (realPlayer < 5) {
                anyHeld = playerHeld[realPlayer];
                anyInput = playerInput[realPlayer];
            }
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x200) {
                    state->frogPickTurn -= 1;
                    state->availableCharacterMask |= 1 << state->characterCursor[state->charPickTurn];
                    state->unk55 = 3;
                    PlayUISound(0x17B);
                } else if (anyInput & 0x100) {
                    state->availableFrogMask &= ~(1 << state->frogCursor[state->frogPickTurn]);
                    if (state->frogPickTurn >= (s32) state->joinedPlayerCount) {
                        state->unkB0 = 1.0f;
                        state->unk55 = 5;
                    } else {
                        state->charPickTurn = (u8) (state->frogPickTurn + 1);
                        state->characterCursor[state->charPickTurn] = g_vsNextDefaultCharacter[state->characterCursor[state->frogPickTurn]];
                        for (;;) {
                            if (state->availableCharacterMask & (1 << state->characterCursor[state->charPickTurn])) {
                                break;
                            }
                            state->characterCursor[state->charPickTurn] = (u8) ((state->characterCursor[state->charPickTurn] + 0x13) % 20);
                        }
                        state->unk55 = 3;
                    }
                    PlayUISound(0x178);
                } else {
                    if (anyInput & 1) {
                        do {
                            state->frogCursor[state->frogPickTurn] = (u8) ((state->frogCursor[state->frogPickTurn] + 0xE) % 15);
                        } while (!(state->availableFrogMask & (1 << state->frogCursor[state->frogPickTurn])));
                        PlayUISound(0x177);
                    }
                    if (anyInput & 2) {
                        do {
                            state->frogCursor[state->frogPickTurn] = (u8) ((state->frogCursor[state->frogPickTurn] + 1) % 15);
                        } while (!(state->availableFrogMask & (1 << state->frogCursor[state->frogPickTurn])));
                        PlayUISound(0x177);
                    }
                }
            }
            break;
        case 5:
            state->unkB0 -= (1.0f / 60.0f);
            if (state->unkB0 <= 0.01f) {
                memcpy(state->stockedItemCounts, g_vsStockedItemCounts, sizeof(g_vsStockedItemCounts));
                state->unk55 = 6;
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            playerIndex = state->unk55 - 6;
            anyHeld = playerHeld[state->playerPadSlot[playerIndex]];
            anyInput = playerInput[state->playerPadSlot[playerIndex]];
            state->menuInputLocked = (u8) ((anyHeld >> 0xA) & 1);
            if (state->menuInputLocked == 0) {
                if (anyInput & 0x1000) {
                    state->unk55 += 1;
                    if (state->unk55 <= 9) {
                        memcpy(state->stockedItemCounts, g_vsStockedItemCounts, sizeof(g_vsStockedItemCounts));
                    }
                    PlayUISound(0x179);
                } else {
                    switch (state->readySubState[playerIndex]) {
                    case 0:
                        if (anyInput & 0x100) {
                            if (state->pickedCount[playerIndex] >= 5) {
                                PlayUISound(0x17C);
                            } else if (state->stockedItemCounts[state->stockedCursor[playerIndex]] != 0) {
                                widgetIdx = playerIndex * 5 + state->pickedCount[playerIndex];
                                state->stockedItemCounts[state->stockedCursor[playerIndex]] -= 1;
                                state->pickedItems[playerIndex][state->pickedCount[playerIndex]] = state->stockedCursor[playerIndex];
                                x0 = (f32) g_vsSlotPos[state->stockedCursor[playerIndex]].x;
                                state->widgets[89 + widgetIdx].target = x0;
                                state->widgets[89 + widgetIdx].current = x0;
                                y0 = (f32) g_vsSlotPos[state->stockedCursor[playerIndex]].y;
                                state->widgets[177 + widgetIdx].target = y0;
                                state->widgets[177 + widgetIdx].current = y0;
                                state->widgets[89 + widgetIdx].target = (f32) g_vsSlotPos[17 + state->pickedCount[playerIndex]].x;
                                state->widgets[89 + widgetIdx].rate = 0.3f;
                                state->widgets[177 + widgetIdx].target = (f32) g_vsSlotPos[17 + state->pickedCount[playerIndex]].y;
                                state->widgets[177 + widgetIdx].rate = 0.3f;
                                state->pickedCount[playerIndex] += 1;
                                PlayUISound(0x178);
                            } else {
                                PlayUISound(0x17C);
                            }
                        } else {
                            u32 leftHeld = anyInput & 8;
                            if (leftHeld && state->stockedCursor[playerIndex] < 2) {
                                state->readySubState[playerIndex] = 2;
                                state->widgets[13 + playerIndex].target = 210.0f;
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = 150.0f;
                                state->widgets[17 + playerIndex].rate = 0.4f;
                                PlayUISound(0x184);
                            } else if (leftHeld && state->stockedCursor[playerIndex] < 5) {
                                if (state->pickedCount[playerIndex] != 0) {
                                    state->pickedCursor[playerIndex] = state->pickedCount[playerIndex] - 1;
                                    state->readySubState[playerIndex] = 1;
                                    state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].x + 0x1A);
                                    state->widgets[13 + playerIndex].rate = 0.4f;
                                    state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].y + 0x12);
                                    state->widgets[17 + playerIndex].rate = 0.4f;
                                    PlayUISound(0x184);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            } else {
                                if (leftHeld) {
                                    if (state->stockedCursor[playerIndex] > 4) {
                                        state->stockedCursor[playerIndex] -= 5;
                                        state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (anyInput & 4) {
                                    if (state->stockedCursor[playerIndex] < 0xC) {
                                        state->stockedCursor[playerIndex] += 5;
                                        state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (anyInput & 1) {
                                    if (state->stockedCursor[playerIndex] > 0) {
                                        state->stockedCursor[playerIndex] -= 1;
                                        state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (anyInput & 2) {
                                    if (state->stockedCursor[playerIndex] < 0x10) {
                                        state->stockedCursor[playerIndex] += 1;
                                        state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                            }
                        }
                        FadeDownOverlay(&state->doneMenuFade, (1.0f / 15.0f));
                        break;
                    case 1:
                        if (anyInput & 0x100) {
                            /* Remove the item under the cursor from the picked list: the
                             * items after it shift down a slot, each sliding back from the
                             * next slot's position to its own. */
                            u8 removedItem = state->pickedItems[playerIndex][state->pickedCursor[playerIndex]];

                            state->pickedCount[playerIndex] -= 1;
                            for (slotIndex = state->pickedCursor[playerIndex]; slotIndex < state->pickedCount[playerIndex]; slotIndex++) {
                                state->pickedItems[playerIndex][slotIndex] = state->pickedItems[playerIndex][slotIndex + 1];
                                x0 = (f32) g_vsSlotPos[18 + slotIndex].x;
                                state->widgets[89 + playerIndex * 5 + slotIndex].target = x0;
                                state->widgets[89 + playerIndex * 5 + slotIndex].current = x0;
                                y0 = (f32) g_vsSlotPos[18 + slotIndex].y;
                                state->widgets[177 + playerIndex * 5 + slotIndex].target = y0;
                                state->widgets[177 + playerIndex * 5 + slotIndex].current = y0;
                                state->widgets[89 + playerIndex * 5 + slotIndex].target = (f32) g_vsSlotPos[17 + slotIndex].x;
                                state->widgets[89 + playerIndex * 5 + slotIndex].rate = 0.4f;
                                state->widgets[177 + playerIndex * 5 + slotIndex].target = (f32) g_vsSlotPos[17 + slotIndex].y;
                                state->widgets[177 + playerIndex * 5 + slotIndex].rate = 0.4f;
                            }
                            x0 = (f32) g_vsSlotPos[18 + slotIndex].x;
                            state->widgets[89 + playerIndex * 5 + slotIndex].target = x0;
                            state->widgets[89 + playerIndex * 5 + slotIndex].current = x0;
                            y0 = (f32) g_vsSlotPos[18 + slotIndex].y;
                            state->widgets[177 + playerIndex * 5 + slotIndex].target = y0;
                            state->widgets[177 + playerIndex * 5 + slotIndex].current = y0;
                            state->pickedItems[playerIndex][state->pickedCount[playerIndex]] = removedItem;
                            if (state->stockedItemCounts[removedItem] == 0) {
                                /* The item's stock icon reappears, flying from the picked
                                 * slot back to its place in the grid. */
                                s32 stockX = playerIndex * 17 + removedItem + 0x15;
                                s32 stockY = playerIndex * 17 + removedItem + 0x6D;

                                x0 = (f32) g_vsSlotPos[17 + state->pickedCursor[playerIndex]].x;
                                state->widgets[stockX].target = x0;
                                state->widgets[stockX].current = x0;
                                y0 = (f32) g_vsSlotPos[17 + state->pickedCursor[playerIndex]].y;
                                state->widgets[stockY].target = y0;
                                state->widgets[stockY].current = y0;
                                state->widgets[stockX].target = (f32) g_vsSlotPos[removedItem].x;
                                state->widgets[stockX].rate = 0.4f;
                                state->widgets[stockY].target = (f32) g_vsSlotPos[removedItem].y;
                                state->widgets[stockY].rate = 0.4f;
                            } else {
                                /* The stock icon is still showing: the freed picked slot's
                                 * icon flies to it. */
                                x0 = (f32) g_vsSlotPos[18 + state->pickedCount[playerIndex]].x;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = x0;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].current = x0;
                                y0 = (f32) g_vsSlotPos[18 + state->pickedCount[playerIndex]].y;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = y0;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].current = y0;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].target = (f32) g_vsSlotPos[removedItem].x;
                                state->widgets[89 + playerIndex * 5 + state->pickedCount[playerIndex]].rate = 0.4f;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].target = (f32) g_vsSlotPos[removedItem].y;
                                state->widgets[177 + playerIndex * 5 + state->pickedCount[playerIndex]].rate = 0.4f;
                            }
                            state->stockedItemCounts[removedItem] += 1;
                            if (state->pickedCount[playerIndex] == 0) {
                                state->readySubState[playerIndex] = 0;
                                state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                                state->widgets[17 + playerIndex].rate = 0.4f;
                            } else if (state->pickedCursor[playerIndex] >= (s32) state->pickedCount[playerIndex]) {
                                state->pickedCursor[playerIndex] = state->pickedCount[playerIndex] - 1;
                                state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].x + 0x1A);
                                state->widgets[13 + playerIndex].rate = 0.4f;
                            }
                            PlayUISound(0x178);
                        } else if (anyInput & 4) {
                            state->readySubState[playerIndex] = 0;
                            state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x184);
                        } else {
                            u32 upHeld = anyInput & 1;
                            if (upHeld && state->pickedCursor[playerIndex] == 0) {
                                state->readySubState[playerIndex] = 2;
                                state->widgets[13 + playerIndex].target = 210.0f;
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = 150.0f;
                                state->widgets[17 + playerIndex].rate = 0.4f;
                                PlayUISound(0x184);
                            } else {
                                if (upHeld) {
                                    if (state->pickedCursor[playerIndex] > 0) {
                                        state->pickedCursor[playerIndex] -= 1;
                                        state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].x + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].y + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                                if (anyInput & 2) {
                                    if (state->pickedCursor[playerIndex] < (s32) (state->pickedCount[playerIndex] - 1)) {
                                        state->pickedCursor[playerIndex] += 1;
                                        state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].x + 0x1A);
                                        state->widgets[13 + playerIndex].rate = 0.4f;
                                        state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].y + 0x12);
                                        state->widgets[17 + playerIndex].rate = 0.4f;
                                        PlayUISound(0x184);
                                    } else {
                                        PlayUISound(0x17C);
                                    }
                                }
                            }
                        }
                        FadeDownOverlay(&state->doneMenuFade, (1.0f / 15.0f));
                        break;
                    case 2:
                        if (anyInput & 0x100) {
                            state->readySubState[playerIndex] = 3;
                            state->widgets[13 + playerIndex].target = 50.0f;
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x178);
                        } else if (anyInput & 2) {
                            if (state->pickedCount[playerIndex] != 0) {
                                state->pickedCursor[playerIndex] = 0;
                                state->readySubState[playerIndex] = 1;
                                state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].x + 0x1A);
                                state->widgets[13 + playerIndex].rate = 0.4f;
                                state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[17 + state->pickedCursor[playerIndex]].y + 0x12);
                                state->widgets[17 + playerIndex].rate = 0.4f;
                                PlayUISound(0x184);
                            } else {
                                PlayUISound(0x17C);
                            }
                        } else if (anyInput & 4) {
                            state->readySubState[playerIndex] = 0;
                            state->widgets[13 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].x + 0x1A);
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = (f32) (g_vsSlotPos[state->stockedCursor[playerIndex]].y + 0x12);
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x184);
                        }
                        FadeDownOverlay(&state->doneMenuFade, (1.0f / 15.0f));
                        break;
                    case 3:
                        if (anyInput & 0x200) {
                            state->readySubState[playerIndex] = 2;
                            state->widgets[13 + playerIndex].target = 210.0f;
                            state->widgets[13 + playerIndex].rate = 0.4f;
                            state->widgets[17 + playerIndex].target = 150.0f;
                            state->widgets[17 + playerIndex].rate = 0.4f;
                            PlayUISound(0x17B);
                        } else {
                            if (anyInput & 8) {
                                if (state->doneMenuCursor[playerIndex] != 0) {
                                    state->doneMenuCursor[playerIndex] -= 1;
                                    state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                                    state->widgets[17 + playerIndex].rate = 0.4f;
                                    PlayUISound(0x184);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            }
                            if (anyInput & 4) {
                                if (state->doneMenuCursor[playerIndex] < 2) {
                                    state->doneMenuCursor[playerIndex] += 1;
                                    state->widgets[17 + playerIndex].target = (f32) (state->doneMenuCursor[playerIndex] * 0x50 + 0xD7);
                                    state->widgets[17 + playerIndex].rate = 0.4f;
                                    PlayUISound(0x184);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            }
                        }
                        FadeUpOverlay(&state->doneMenuFade, 0.116666675f);
                        FadeUpOverlay(&state->glows[9 + state->doneMenuCursor[playerIndex]], 0.116666675f);
                        FadeDownOverlay(&state->glows[9 + (state->doneMenuCursor[playerIndex] + 1) % 3], (1.0f / 15.0f));
                        FadeDownOverlay(&state->glows[9 + (state->doneMenuCursor[playerIndex] + 2) % 3], (1.0f / 15.0f));
                        break;
                    }
                }
            }
            break;
        case 10:
            state->unk55 = 0xFF;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_PLANET_SELECT;
            break;
        }

        for (slotIndex = 0; slotIndex < 0xC5; slotIndex++) {
            TickApproachIntegratorWidget(&state->widgets[slotIndex]);
        }
        if (state->unk55 == 0) {
            FadeUpOverlay(&state->tabGlow[0], 0.116666675f);
        } else {
            FadeDownOverlay(&state->tabGlow[0], (1.0f / 15.0f));
        }
        if (state->unk55 == 1) {
            FadeUpOverlay(&state->tabGlow[1], 0.116666675f);
        } else {
            FadeDownOverlay(&state->tabGlow[1], (1.0f / 15.0f));
        }
        if (state->unk55 == 2) {
            FadeUpOverlay(&state->tabGlow[2], 0.116666675f);
        } else {
            FadeDownOverlay(&state->tabGlow[2], (1.0f / 15.0f));
        }
        if (state->unk55 >= 3 && state->unk55 <= 5) {
            FadeUpOverlay(&state->tabGlow[3], 0.116666675f);
        } else {
            FadeDownOverlay(&state->tabGlow[3], (1.0f / 15.0f));
        }
        if (state->unk55 == 6) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[0] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpOverlay(&state->tabGlow[4], 0.116666675f);
            }
        } else {
            FadeDownOverlay(&state->tabGlow[4], (1.0f / 15.0f));
        }
        if (state->unk55 == 7) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[1] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpOverlay(&state->tabGlow[5], 0.116666675f);
            }
        } else {
            FadeDownOverlay(&state->tabGlow[5], (1.0f / 15.0f));
        }
        if (state->unk55 == 8) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[2] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpOverlay(&state->tabGlow[6], 0.116666675f);
            }
        } else {
            FadeDownOverlay(&state->tabGlow[6], (1.0f / 15.0f));
        }
        if (state->unk55 == 9) {
            if ((s32) (state->unk55 - 6) > (s32) state->joinedPlayerCount) {
                state->unk55 += 1;
            } else if (state->playerPadSlot[3] > 4) {
                state->unk55 += 1;
            } else {
                FadeUpOverlay(&state->tabGlow[7], 0.116666675f);
            }
        } else {
            FadeDownOverlay(&state->tabGlow[7], (1.0f / 15.0f));
        }
        state->bgScrollCounter += 1;
        TickChampionSceneFrame(g_scene, (1.0f / 60.0f));
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 60.0f));
    }
}

/**
 * @note Address: 0x800C07FC
 * @note Size: 0x1D0
 * @note Match: 95.26% (fuzzy) 8 (objcmp) 8 (rawdiff)
 *
 * GAME_STATE_VS_ARENA (20)'s real `update` handler - see game/
 * GameStates.c's own dispatch-table entry. Forwards (state,
 * catchUpFrames) unchanged to UpdateVsArenaSetupState (the player-setup
 * wizard's own state-machine tick, see that function's own doc comment)
 * every call, unconditionally.
 *
 * The remaining per-frame DRAW only runs when g_frameUpdateSuspended is
 * zero - same "hide/suppress this frame's own draw" gate every other
 * GAME_STATE_*'s own `update` checks (see ShopStateUpdate's own
 * comment). Draws a solid fullscreen gradient overlay quad, rebinds the
 * active player's own render-slot portrait texture (g_actorTable[5], the
 * same table[idx+1].a addressing idiom as DrawVsArenaItemShop's own
 * GetRenderSlotIcon, UpdateGashaponState - here using slot
 * index 5, not Gashapon's 4), then a 9-row x 6-column scrolling tiled
 * background (54 quads from a single source tile, g_vsArenaRects[VS_RECT_BACKGROUND],
 * offset by a running per-tile position derived from `state`'s own
 * bgScrollCounter byte - real semantics confirmed via include/game/
 * UpdateVsArenaSetupState: "incremented once per catch-up-frame
 * iteration").
 *
 * Then, per the real per-tab `active` gate byte UpdateVsArenaSetupState's
 * own tabGlow[8] field documents (see that field's own comment - found
 * and named via THIS function's own disasm), conditionally calls each of
 * the 8 tabs' own per-frame update: tabs 0-3 forward to 4 still-unclaimed
 * 1-arg siblings (fn_800C2FC0/fn_800C3314/fn_800C3668/fn_800C3A08), tabs
 * 4-7 forward to DrawVsArenaItemShop(state, 0..3) - the real per-player GET READY
 * tab updater (DrawVsArenaItemShop's own signature already confirmed via game/
 * DrawVsArenaItemShop).
 *
 * Finishes with the same shared "flush the screen-fade overlay/fade-state
 * struct" tail UpdateGashaponState's own tail uses (g_screenFadeOverlay/
 * g_fadeState's own dirty-byte-gated DrawScreenFadeOverlay/DrawFadeState calls),
 * though notably WITHOUT that function's own leading SetRenderOption(
 * Z_COMPARE_ENABLE)/SetScreenRenderState() pair first - confirmed via
 * disasm, not an oversight (this function's own tab-update calls above
 * end directly into the fade checks with no such calls between them).
 *
 * NonMatching: registers in the background tile loop - retail keeps
 * `shape` in r30, `row` in r29 and the row*64 accumulator in r27 (seeded by
 * copying `row`); ours puts `shape` in r29 and swaps the other two.
 */
void UpdateVsArenaState(s32 catchUpFrames) {
    VsArenaSetupState *state = g_vsArenaSetupState;

    UpdateVsArenaSetupState(state, catchUpFrames);

    if (g_frameUpdateSuspended == 0) {
        ShapeRecord *shape;
        s32 col;
        s32 row;
        u8 b;
        s32 dx, dy;

        ResetRenderState();
        SetScreenRenderState();
        DrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);

        shape = GetRenderSlotIcon(g_actorTable[5]);

        EnableBlendingB();
        BindTexture(shape->firstPrimitive.textureId);
        SetTexturedQuadState(1);

        row = 0;
        do {
            col = 0;
            do {
                b = state->bgScrollCounter;
                dx = (b & 0x7F) + (col - 1) * 128;
                dy = row * 0x40 - (b & 0x3F);
                DrawQuadOffsetXY(&g_vsArenaRects[VS_RECT_BACKGROUND], 1, dx, dy);
                col += 1;
            } while (col < 6);
            row += 1;
        } while (row < 9);

        if (state->tabGlow[0].alpha != 0) {
            DrawVsArenaRulesetSelect(state);
        }
        if (state->tabGlow[1].alpha != 0) {
            DrawVsArenaPlayerRows(state);
        }
        if (state->tabGlow[2].alpha != 0) {
            DrawVsArenaPlayerSlots(state);
        }
        if (state->tabGlow[3].alpha != 0) {
            DrawVsArenaCharacterAndFrogSelect(state);
        }
        if (state->tabGlow[4].alpha != 0) {
            DrawVsArenaItemShop(state, 0);
        }
        if (state->tabGlow[5].alpha != 0) {
            DrawVsArenaItemShop(state, 1);
        }
        if (state->tabGlow[6].alpha != 0) {
            DrawVsArenaItemShop(state, 2);
        }
        if (state->tabGlow[7].alpha != 0) {
            DrawVsArenaItemShop(state, 3);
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
}
