#include <dolphin/types.h>
#include "game/ApproachValue.h"
#include "game/VsSetupWizardState.h"
#include "game/Scene.h"
#include "game/DrawQuad.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/Message.h"
#include "game/VsSetupWizard.h"
#include "game/FadeState.h"


/* Real 640-entry render-slot-handle array, see game/LevelStateUpdateAttractMode.c's
 * own comment ("the SAME 640-entry render-slot-handle array Champion's own
 * code and game/ShopMenuGrid.c already use"). Each element is itself a
 * pointer to some actor/slot record, cast to s32 like every other user of
 * this array in the project. */

/* Shared screen-fade overlay/fade-state pair drawn at the tail of many state
 * draw functions (game/ResultsStateUpdate.c/game/ScorecardStateUpdate.c/
 * game/LevelStateUpdate.c all share this exact idiom - see those files'
 * own comments). */
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/DolphinRuntimeState.h"
#include <string.h>
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/PlayUISound.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include <dolphin/pad.h>
#include "game/MTRandom.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "doom/z_zone.h"
#include <dolphin/mtx.h>
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/CameraMatrices.h"
#include "game/InitDrawItemRecord.h"
#include "game/SceneViewCameras.h"
#include "game/game.h"
#include "game/main.h"
#include "game/LayoutGlyphCells.h"
#include "game/AlignedMtx44.h"
#include "game/Color4f.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/MathConstants.h"

#include "game/LanguageStringTables.h"

FrogRosterEntry *g_activeFrogRosterTable = g_frogRosterTableJapanese;

VsSetupWizard *g_vsSetupState;


/* The frog a character starts on. */
u8 g_vsWizardDefaultFrog[20] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06,
    0x06, 0x07, 0x07, 0x08, 0x08, 0x09, 0x09, 0x0A, 0x00, 0x00,
};

/* The character the next player starts on, by the previous player's. */
u8 g_vsWizardNextCharacter[20] = {
    0x01, 0x02, 0x03, 0x05, 0x05, 0x07, 0x07, 0x09, 0x09, 0x0B,
    0x0B, 0x0D, 0x0D, 0x0F, 0x0F, 0x11, 0x11, 0x00, 0x00, 0x00,
};

/* How many of each item a player may pick. */
u8 g_vsWizardItemCounts[17] = {
    0x03, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01,
};

/* How far right each joined player's panel is drawn, by players joined. */
s16 g_vsWizardJoinSlotX[4][4] = {
    { 228 }, { 76, 228 }, { 0, 76, 152 }, { 0 },
};

/* Where each of VsSetupWizard.icons rests: the item grid for each of the
 * four players, their five picks, and the cursor. */
VsWizardIconPos g_vsWizardIconPos[89] = {
    { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 },
    { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB },
    { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 },
    { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 },
    { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 },
    { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB },
    { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 },
    { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 },
    { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 },
    { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB },
    { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB },
    { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 },
    { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 },
    { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 },
    { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB },
    { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 },
    { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 },
    { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 },
    { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 },
    { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 },
    { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 },
    { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 },
    { 0x0226, 0x00FB },
};

TexturedRect g_vsSetupWizardRects[81] = {
    { 0, 0, 128, 64, 11904, 4096, 13952, 5120 },
    { 0, 0, 320, 56, 2432, 1280, 7552, 2176 },
    { 0, 0, 184, 48, 8192, 2944, 11136, 3712 },
    { 0, 0, 216, 48, 8192, 3712, 11648, 4480 },
    { 0, 0, 176, 48, 2432, 2944, 5248, 3712 },
    { 0, 0, 208, 48, 2432, 3712, 5760, 4480 },
    { 0, 0, 16, 16, 8704, 1664, 8960, 1920 },
    { 0, 0, 16, 32, 8704, 1152, 8960, 1664 },
    { 0, 0, 32, 32, 8960, 1152, 9472, 1664 },
    { 0, 0, 32, 16, 8960, 1664, 9472, 1920 },
    { 0, 0, 32, 32, 8960, 1920, 9472, 2432 },
    { 0, 0, 16, 32, 8704, 1920, 8960, 2432 },
    { 0, 0, 32, 32, 8192, 1920, 8704, 2432 },
    { 0, 0, 32, 16, 8192, 1664, 8704, 1920 },
    { 0, 0, 32, 32, 8192, 1152, 8704, 1664 },
    { 0, 0, 176, 48, 9472, 1152, 12288, 1920 },
    { 0, 0, 208, 48, 9472, 1920, 12800, 2688 },
    { 0, 0, 200, 48, 2432, 2176, 5632, 2944 },
    { 0, 0, 112, 32, 2432, 4480, 4224, 4992 },
    { 0, 0, 112, 32, 4224, 4480, 6016, 4992 },
    { 0, 0, 112, 32, 2432, 4992, 4224, 5504 },
    { 0, 0, 112, 32, 4224, 4992, 6016, 5504 },
    { 0, 0, 40, 48, 5632, 2176, 6272, 2944 },
    { 0, 0, 40, 48, 6272, 2176, 6912, 2944 },
    { 0, 0, 40, 48, 6912, 2176, 7552, 2944 },
    { 0, 0, 40, 48, 7552, 2176, 8192, 2944 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 88, 72, 8192, 0, 9600, 1152 },
    { 0, 0, 88, 72, 9600, 0, 11008, 1152 },
    { 0, 0, 88, 72, 11008, 0, 12416, 1152 },
    { 0, 0, 88, 72, 12416, 0, 13824, 1152 },
    { 0, 0, 88, 72, 13824, 0, 15232, 1152 },
    { 0, 0, 400, 40, 0, 0, 6400, 640 },
    { 0, 0, 56, 40, 6400, 0, 7296, 640 },
    { 0, 0, 56, 40, 7296, 0, 8192, 640 },
    { 0, 0, 56, 40, 6016, 4992, 6912, 5632 },
    { 0, 0, 56, 40, 6912, 4992, 7808, 5632 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 40, 24, 7552, 640, 8192, 1024 },
    { 0, 0, 40, 24, 7552, 1024, 8192, 1408 },
    { 0, 0, 472, 40, 0, 640, 7552, 1280 },
    { 0, 0, 152, 272, 13952, 1152, 16384, 5504 },
    { 0, 0, 152, 272, 0, 1280, 2432, 5632 },
    { 0, 0, 64, 64, 6016, 2944, 7040, 3968 },
    { 0, 0, 64, 64, 7040, 2944, 8064, 3968 },
    { 0, 0, 64, 64, 6016, 3968, 7040, 4992 },
    { 0, 0, 64, 64, 7040, 3968, 8064, 4992 },
    { 0, 0, 80, 64, 11136, 2688, 12416, 3712 },
    { 0, 0, 304, 32, 9344, 7040, 14208, 7552 },
    { 0, 0, 384, 88, 9344, 5632, 15488, 7040 },
    { 0, 0, 584, 248, 0, 5632, 9344, 9600 },
    { 0, 0, 584, 64, 0, 8960, 9344, 9984 },
    { 0, 0, 200, 32, 9344, 7552, 12544, 8064 },
    { 0, 0, 12, 20, 9344, 8192, 9536, 8512 },
    { 0, 0, 12, 20, 9600, 8192, 9792, 8512 },
    { 0, 0, 12, 20, 9856, 8192, 10048, 8512 },
    { 0, 0, 12, 20, 10112, 8192, 10304, 8512 },
    { 0, 0, 12, 20, 10368, 8192, 10560, 8512 },
    { 0, 0, 12, 20, 10624, 8192, 10816, 8512 },
    { 0, 0, 12, 20, 10880, 8192, 11072, 8512 },
    { 0, 0, 12, 20, 11136, 8192, 11328, 8512 },
    { 0, 0, 12, 20, 11392, 8192, 11584, 8512 },
    { 0, 0, 12, 20, 11648, 8192, 11840, 8512 },
    { 0, 0, 160, 160, 0, 0, 2560, 2560 },
    { 0, 0, 160, 160, 2560, 0, 5120, 2560 },
    { 0, 0, 160, 160, 5120, 0, 7680, 2560 },
    { 0, 0, 160, 160, 7680, 0, 10240, 2560 },
    { 0, 0, 160, 160, 10240, 0, 12800, 2560 },
    { 0, 0, 160, 160, 12800, 0, 15360, 2560 },
    { 0, 0, 160, 160, 0, 2560, 2560, 5120 },
    { 0, 0, 160, 160, 2560, 2560, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 2560, 7680, 5120 },
    { 0, 0, 160, 160, 7680, 2560, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 2560, 12800, 5120 },
    { 0, 0, 160, 160, 12800, 2560, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 2560, 7680 },
    { 0, 0, 160, 160, 2560, 5120, 5120, 7680 },
    { 0, 0, 160, 160, 5120, 5120, 7680, 7680 },
    { 0, 0, 160, 160, 7680, 5120, 10240, 7680 },
    { 0, 0, 160, 160, 10240, 5120, 12800, 7680 },
    { 0, 0, 160, 160, 12800, 5120, 15360, 7680 },
};


static void BindSlotMessageTexture(s32 slotIndex);

/**
 * @note Address: 0x80081D48
 * @note Size: 0x4C
 * @note Match: 100.00% (fuzzy)
 *
 * Snaps the scale of each of the player's 17 item icons to 1 if the item
 * is enabled, else 0. The row index is unsigned, which keeps retail's
 * per-entry multiply instead of a strength-reduced pointer.
 */
void ResetVsWizardItemScales(VsSetupWizard *wizard, s32 playerIndex) {
    int i;
    u32 row = playerIndex * 0x11;

    for (i = 0; i < 0x11; i++) {
        f32 value = wizard->itemEnabled[i] != 0 ? 1.0f : 0.0f;

        wizard->icons[row + i].scale.target = value;
        wizard->icons[row + i].scale.current = value;
    }
}

/* Still-unclaimed sibling function living in the same auto blob as this
 * one - real confirmed 5-arg signature and 3 real call sites (each
 * copying one of kVsSetupStateRodata's 3 sub-tables into one of this wizard's
 * own 0x300-byte text-panel buffers) only, out of this function's own
 * scope. Return value is a single confirmed byte (stored to the
 * wizard's own +0x81/+0x82/+0x83), real meaning not determined. */

/**
 * @note Address: 0x800815F4
 * @note Size: 0x754
 * @note Match: 97.24% (fuzzy)
 *
 * Init handler of GAME_STATE_VS_SETUP (13). Allocates and zeroes the
 * wizard (g_vsSetupState) and g_levelTransitionParams, loads the state's
 * scene and catalog, fades the message texture in, builds the unlocked
 * character (unlockedItems) and frog (unlockedGroups) masks from the save
 * slot's Bottle Caps, lays out the three help-text panels, resets the
 * camera, sets every panel and icon tween to its start value (each icon
 * starts on its g_vsWizardIconPos slot), and starts the fade in from black.
 * The rotation matrix built early is never read.
 *
 * Residual: the scheduler places the icon loop's setup a few stores
 * earlier than retail.
 */
void InitVsSetupState(void) {
    Vec zero = {0.0f, 0.0f, 0.0f}; /* unused; its constant still leads this file's .rodata */
    SaveSlotData *saveSlot = g_currentSaveSlot;
    Scene *scene = g_scene;
    VsSetupWizard *w;
    AlignedMtx44 unusedMtx;
    VsWizardIcon *icon;
    int i;
    int saveFlags32;
    u8 saveFlags33;

    w = Z_Malloc(sizeof(*w));
    g_vsSetupState = w;
    memset(w, 0, sizeof(*w));
    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[5], FALSE, NULL);
    RotYXZToMtx44(unusedMtx.m, -0.2f, PI_F, 0.0f);
    InitCatalogDisplay(scene, &w->catalog, 4);

    if (g_actorTable[0] != NULL) {
        Actor *slot = g_actorTable[0];
        int iconId = slot->param2;
        ShapeRecord *shape = scene->shapeTable->entries[iconId].shape;
        int texIndex = shape->firstPrimitive.textureId;
        DrawItemList *msgSlot = GetTextureCacheSlot(g_renderState.texBindingCache, texIndex);
        u8 alpha;

        msgSlot->transparency = 0.1f;
        alpha = (u8) ((1.0f - msgSlot->transparency) * 255.0f);
        msgSlot->defaultChanColor.rgba.a = alpha;
        msgSlot->color0C.rgba.a = alpha;
        msgSlot->unk1C = (u16) (msgSlot->unk1C | 0x10);
        msgSlot->items->unk4 = 3;
    }

    w->phase = 1;
    w->unlockedItems = 0xF;
    if (saveSlot->bottleCaps[0] & 0x08) {
        w->unlockedItems |= 0x10;
    }
    if (saveSlot->bottleCaps[0] & 0x10) {
        w->unlockedItems |= 0x20;
    }
    if (saveSlot->bottleCaps[0] & 0x20) {
        w->unlockedItems |= 0x40;
    }
    if (saveSlot->bottleCaps[1] & 0x10) {
        w->unlockedItems |= 0x80;
    }
    if (saveSlot->bottleCaps[1] & 0x20) {
        w->unlockedItems |= 0x100;
    }
    if (saveSlot->bottleCaps[1] & 0x40) {
        w->unlockedItems |= 0x200;
    }
    if (saveSlot->bottleCaps[1] & 0x80) {
        w->unlockedItems |= 0x400;
    }
    if (saveSlot->bottleCaps[1] & 0x01) {
        w->unlockedItems |= 0x800;
    }
    if (saveSlot->bottleCaps[1] & 0x02) {
        w->unlockedItems |= 0x1000;
    }
    if (saveSlot->bottleCaps[1] & 0x04) {
        w->unlockedItems |= 0x2000;
    }
    if (saveSlot->bottleCaps[1] & 0x08) {
        w->unlockedItems |= 0x4000;
    }
    if (saveSlot->bottleCaps[0] & 0x40) {
        w->unlockedItems |= 0x8000;
    }
    if (saveSlot->bottleCaps[0] & 0x80) {
        w->unlockedItems |= 0x10000;
    }
    if (saveSlot->bottleCaps[2] & 0x01) {
        w->unlockedItems |= 0x20000;
    }

    w->unlockedGroups = 0xF;
    saveFlags32 = saveSlot->bottleCaps[0];
    if ((saveFlags32 & 0x10) || (saveFlags32 & 0x20)) {
        w->unlockedGroups |= 0x10;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x10) || (saveFlags33 & 0x20)) {
        w->unlockedGroups |= 0x20;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x40) || (saveFlags33 & 0x80)) {
        w->unlockedGroups |= 0x40;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x01) || (saveFlags33 & 0x02)) {
        w->unlockedGroups |= 0x80;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & 0x04) || (saveFlags33 & 0x08)) {
        w->unlockedGroups |= 0x100;
    }
    saveFlags32 = saveSlot->bottleCaps[0];
    if ((saveFlags32 & 0x40) || (saveFlags32 & 0x80)) {
        w->unlockedGroups |= 0x200;
    }
    if (saveSlot->bottleCaps[2] & 0x01) {
        w->unlockedGroups |= 0x400;
    }

    /* ４ホールの　トータルスコアが　いちばん たかかった　プレーヤーが　かちます。 （１～４プレーヤーで　あそべます） */
    w->textLineCounts[0] = LayoutGlyphCellsLfLines(w->textCells[0], 
        "\x82\x53\x83\x7A\x81\x5B\x83\x8B\x82\xCC\x81\x40\x83\x67"
        "\x81\x5B\x83\x5E\x83\x8B\x83\x58\x83\x52\x83\x41\x82\xAA"
        "\x81\x40\x82\xA2\x82\xBF\x82\xCE\x82\xF1\x0A\x82\xBD\x82\xA9"
        "\x82\xA9\x82\xC1\x82\xBD\x81\x40\x83\x76\x83\x8C\x81\x5B"
        "\x83\x84\x81\x5B\x82\xAA\x81\x40\x82\xA9\x82\xBF\x82\xDC"
        "\x82\xB7\x81\x42\x0A\x81\x69\x82\x50\x81\x60\x82\x53\x83\x76"
        "\x83\x8C\x81\x5B\x83\x84\x81\x5B\x82\xC5\x81\x40\x82\xA0"
        "\x82\xBB\x82\xD7\x82\xDC\x82\xB7\x81\x6A", 0x80, 0x14B, 0x1A);
    /* ホールごとのスコアで　かちまけをきめていき かったホールが　おおいプレーヤーがかちます。 （２プレーヤーよう） */
    w->textLineCounts[1] = LayoutGlyphCellsLfLines(w->textCells[1], 
        "\x83\x7A\x81\x5B\x83\x8B\x82\xB2\x82\xC6\x82\xCC\x83\x58"
        "\x83\x52\x83\x41\x82\xC5\x81\x40\x82\xA9\x82\xBF\x82\xDC"
        "\x82\xAF\x82\xF0\x82\xAB\x82\xDF\x82\xC4\x82\xA2\x82\xAB"
        "\x0A\x82\xA9\x82\xC1\x82\xBD\x83\x7A\x81\x5B\x83\x8B\x82\xAA"
        "\x81\x40\x82\xA8\x82\xA8\x82\xA2\x83\x76\x83\x8C\x81\x5B"
        "\x83\x84\x81\x5B\x82\xAA\x82\xA9\x82\xBF\x82\xDC\x82\xB7"
        "\x81\x42\x0A\x81\x69\x82\x51\x83\x76\x83\x8C\x81\x5B\x83\x84"
        "\x81\x5B\x82\xE6\x82\xA4\x81\x6A", 0x80, 0x14B, 0x1A);
    /* ＣＯＭキャラクターだけでは　あそべません。 プレーヤ－を　ひとりいじょう　わりあてて ください。 */
    w->textLineCounts[2] = LayoutGlyphCellsLfLines(w->textCells[2], 
        "\x82\x62\x82\x6E\x82\x6C\x83\x4C\x83\x83\x83\x89\x83\x4E"
        "\x83\x5E\x81\x5B\x82\xBE\x82\xAF\x82\xC5\x82\xCD\x81\x40"
        "\x82\xA0\x82\xBB\x82\xD7\x82\xDC\x82\xB9\x82\xF1\x81\x42"
        "\x0A\x83\x76\x83\x8C\x81\x5B\x83\x84\x81\x7C\x82\xF0\x81\x40"
        "\x82\xD0\x82\xC6\x82\xE8\x82\xA2\x82\xB6\x82\xE5\x82\xA4"
        "\x81\x40\x82\xED\x82\xE8\x82\xA0\x82\xC4\x82\xC4\x0A\x82\xAD"
        "\x82\xBE\x82\xB3\x82\xA2\x81\x42", 0x80, 0x15F, 0x1A);

    {
        SceneView *view = scene->activeView;

        view->status = 0;

        SetVec3(&view->camera.eye, 0.0f, 0.5f, -1.4f);
        view->camera.right.x = 1.0f;
        view->camera.right.y = 0.0f;
        view->camera.right.z = 0.0f;
        view->camera.up.x = 0.0f;
        view->camera.up.y = 1.0f;
        view->camera.up.z = 0.0f;
        view->camera.forward.x = 0.0f;
        view->camera.forward.y = 0.0f;
        view->camera.forward.z = 1.0f;
    }

    w->panelX[0].target = 640.0f;
    w->panelX[0].current = 640.0f;
    w->panelX[0].rate = 0.0f;
    w->panelX[0].threshold = 0.5f;
    w->panelX[1].target = 640.0f;
    w->panelX[1].current = 640.0f;
    w->panelX[1].rate = 0.0f;
    w->panelX[1].threshold = 0.5f;
    w->panelX[2].target = 640.0f;
    w->panelX[2].current = 640.0f;
    w->panelX[2].rate = 0.0f;
    w->panelX[2].threshold = 0.5f;
    w->panelX[3].target = 640.0f;
    w->panelX[3].current = 640.0f;
    w->panelX[3].rate = 0.0f;
    w->panelX[3].threshold = 0.5f;
    w->playerPanelX[0].target = 640.0f;
    w->playerPanelX[0].current = 640.0f;
    w->playerPanelX[0].rate = 0.0f;
    w->playerPanelX[0].threshold = 0.5f;
    w->playerPanelX[1].target = 640.0f;
    w->playerPanelX[1].current = 640.0f;
    w->playerPanelX[1].rate = 0.0f;
    w->playerPanelX[1].threshold = 0.5f;
    w->playerPanelX[2].target = 640.0f;
    w->playerPanelX[2].current = 640.0f;
    w->playerPanelX[2].rate = 0.0f;
    w->playerPanelX[2].threshold = 0.5f;
    w->playerPanelX[3].target = 640.0f;
    w->playerPanelX[3].current = 640.0f;
    w->playerPanelX[3].rate = 0.0f;
    w->playerPanelX[3].threshold = 0.5f;
    w->panelX[0].target = 0.0f;
    w->panelX[0].rate = 0.2f;
    w->scoringChoices[0].scale.target = 1.25f;
    w->scoringChoices[0].scale.current = 1.25f;
    w->scoringChoices[0].scale.rate = 0.0f;
    w->scoringChoices[0].scale.threshold = 0.00078125f;
    w->scoringChoices[0].alpha.target = 255.0f;
    w->scoringChoices[0].alpha.current = 255.0f;
    w->scoringChoices[0].alpha.rate = 0.0f;
    w->scoringChoices[1].scale.target = w->scoringChoices[0].alpha.threshold = 1.0f;
    w->scoringChoices[1].scale.current = 1.0f;
    w->scoringChoices[1].scale.rate = 0.0f;
    w->scoringChoices[1].scale.threshold = 0.00078125f;
    w->scoringChoices[1].alpha.target = 0.0f;
    w->scoringChoices[1].alpha.current = 0.0f;
    w->scoringChoices[1].alpha.rate = 0.0f;
    w->scoringChoices[1].alpha.threshold = 1.0f;
    w->optionScale[0].target = 1.25f;
    w->optionScale[0].current = 1.25f;
    w->optionScale[0].rate = 0.0f;
    w->optionScale[0].threshold = 0.00078125f;
    w->optionAlpha[0].target = 255.0f;
    w->optionAlpha[0].current = 255.0f;
    w->optionAlpha[0].rate = 0.0f;
    w->optionAlpha[0].threshold = 1.0f;
    w->optionScale[1].target = 1.0f;
    w->optionScale[1].current = 1.0f;
    w->optionScale[1].rate = 0.0f;
    w->optionScale[1].threshold = 0.00078125f;
    w->optionAlpha[1].target = 128.0f;
    w->optionAlpha[1].current = 128.0f;
    w->optionAlpha[1].rate = 0.0f;
    w->optionAlpha[1].threshold = 1.0f;
    w->optionScale[2].target = 1.0f;
    w->optionScale[2].current = 1.0f;
    w->optionScale[2].rate = 0.0f;
    w->optionScale[2].threshold = 0.00078125f;
    w->optionAlpha[2].target = 128.0f;
    w->optionAlpha[2].current = 128.0f;
    w->optionAlpha[2].rate = 0.0f;
    w->optionAlpha[2].threshold = 1.0f;
    w->optionScale[3].target = 1.0f;
    w->optionScale[3].current = 1.0f;
    w->optionScale[3].rate = 0.0f;
    w->optionScale[3].threshold = 0.00078125f;
    w->optionAlpha[3].target = 128.0f;
    w->optionAlpha[3].current = 128.0f;
    w->optionAlpha[3].rate = 0.0f;
    w->optionAlpha[3].threshold = 1.0f;
    w->slotScale[0].target = 1.25f;
    w->slotScale[0].current = 1.25f;
    w->slotScale[0].rate = 0.0f;
    w->slotScale[0].threshold = 0.00078125f;
    w->slotScale[1].target = 1.0f;
    w->slotScale[1].current = 1.0f;
    w->slotScale[1].rate = 0.0f;
    w->slotScale[1].threshold = 0.00078125f;
    w->slotScale[2].target = 1.0f;
    w->slotScale[2].current = 1.0f;
    w->slotScale[2].rate = 0.0f;
    w->slotScale[2].threshold = 0.00078125f;
    w->slotScale[3].target = 1.0f;
    w->slotScale[3].current = 1.0f;
    w->slotScale[3].rate = 0.0f;
    w->slotScale[3].threshold = 0.00078125f;
    w->gridScale.target = 1.0f;
    w->gridScale.current = 1.0f;
    w->gridScale.rate = 0.0f;
    w->gridScale.threshold = 0.00078125f;

    icon = w->icons;
    for (i = 0; i < 0x59; i++) {
        f32 gx = (f32) g_vsWizardIconPos[i].x;

        icon->x.target = gx;
        icon->x.current = gx;
        icon->x.rate = 0.0f;
        icon->x.threshold = 1.0f;
        {
            f32 gy = (f32) g_vsWizardIconPos[i].y;

            icon->y.target = gy;
            icon->y.current = gy;
        }
        icon->y.rate = 0.0f;
        icon->y.threshold = 1.0f;
        icon->scale.target = 0.0f;
        icon->scale.current = 0.0f;
        icon->scale.rate = 0.0f;
        icon->scale.threshold = 0.015625f;

        icon++;
    }

    ConfigurePadRepeatState(1, 0xF, 8, 4);
    SetSyncDvdRead();

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    if (g_prevGameStateIndex != 0xC) {
        SetAmbientSoundChannel(0, 0);
        UpdateAmbientSoundChannel();
        SetAmbientSoundChannel(0, 3);
    }

    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8008150C
 * @note Size: 0xE8
 * @note Match: 97.24% (fuzzy)
 *
 * Exit handler of GAME_STATE_VS_SETUP (13). Copies each player's stocked
 * items and frog into g_currentSaveSlot (stockedItems, partyFrogs); every
 * player writes the same slot, so the last player's values remain. Then
 * releases the wizard's catalog, resets the scene and frees the wizard.
 *
 * Residual: the save slot and player pointers trade registers (r5/r6).
 */
void ExitVsSetupState(void) {
    LevelTransitionPlayerRecord *players = g_levelTransitionParams.players;
    SaveSlotData *slot = g_currentSaveSlot;
    int i;

    for (i = 0; i < 4; i++) {
        slot->stockedItems[0] = players[i].stockedItems[0];
        slot->stockedItems[1] = players[i].stockedItems[1];
        slot->stockedItems[2] = players[i].stockedItems[2];
        slot->stockedItems[3] = players[i].stockedItems[3];
        slot->stockedItems[4] = players[i].stockedItems[4];
        slot->partyFrogs[0] = players[i].field2 + 1;
        slot->partyFrogs[1] = 0;
        slot->partyFrogs[2] = 0;
    }

    ClearPadSlotFlags(1);
    ReleaseCatalogDisplay(g_scene, &g_vsSetupState->catalog);
    ResetScene(g_scene);
    Z_Free(g_vsSetupState);
    g_vsSetupState = NULL;
}

/**
 * @note Address: 0x80081414
 * @note Size: 0xF8
 * @note Match: 100.00% (fuzzy)
 *
 * Refreshes the GET READY screen's current cursor-highlight widget
 * position within a VS setup wizard record (see
 * game/UpdateVsSetupWizard.c's own struct-layout notes - `wizard`
 * is the same shared per-wizard record, field +0x38 the sub-state byte).
 * Only sub-states 1 and 2 (the 2 GET READY list layouts) compute a new
 * highlight rect at +0x1BA8/+0x1BAC/+0x1BB8/+0x1BBC (x/w/y/h); any other
 * state value is a no-op. State 2's row/column split (`% 5`, `/ 5`) is a
 * real compiler-generated signed-divide-by-5 idiom, not hand-written
 * shift/mask.
 */
void UpdateVsWizardCursorWidgetPos(VsSetupWizard *wizard) {
    int state = wizard->subState;

    switch (state) {
    case 1:
        wizard->cursorIcon.x.target = (f32) (wizard->listCursor * 0x3D + 0x14A);
        wizard->cursorIcon.x.rate = 0.4f;
        wizard->cursorIcon.y.target = 170.0f;
        wizard->cursorIcon.y.rate = 0.4f;
        return;
    case 2:
        wizard->cursorIcon.x.target = (f32) ((wizard->gridCursor % 5) * 0x69 + 0x82);
        wizard->cursorIcon.x.rate = 0.4f;
        wizard->cursorIcon.y.target = (f32) ((wizard->gridCursor / 5) * 0x28 + 0xFA);
        wizard->cursorIcon.y.rate = 0.4f;
        return;
    }
}

/**
 * @note Address: 0x80081290
 * @note Size: 0x184
 * @note Match: 98.76% (fuzzy)
 *
 * Turns pad `slot`'s stick tilt into phantom d-pad bits (1 left, 2 right,
 * 4 down, 8 up), the same accumulate-past-a-threshold idiom as the hole
 * preview and Vs arena screens: per-slot X/Y accumulators at
 * `wizard+0x10`/`wizard+0x20` fire once when the stick first leaves the
 * dead zone and again every 200 units past +/-500.
 */
s32 StickToDpad(VsSetupWizard *wizard, s32 slot) {
    s8 stickX;
    s8 stickY;
    VsSetupWizard *w = wizard;
    PadSlot *pad = w->pads[slot];
    int input = 0;

    if (w == NULL) {
        return 0;
    }

    stickX = pad->prevStickX;
    if (stickX < -0x1E) {
        if (w->stickXAccum[slot] == 0) {
            input |= 1;
        }
        w->stickXAccum[slot] += stickX + 0x1E;
    } else if (stickX > 0x1E) {
        if (w->stickXAccum[slot] == 0) {
            input |= 2;
        }
        w->stickXAccum[slot] += stickX - 0x1E;
    } else {
        w->stickXAccum[slot] = 0;
    }

    stickY = pad->prevStickY;
    if (stickY < -0x1E) {
        if (w->stickYAccum[slot] == 0) {
            input |= 4;
        }
        w->stickYAccum[slot] += stickY + 0x1E;
    } else if (stickY > 0x1E) {
        if (w->stickYAccum[slot] == 0) {
            input |= 8;
        }
        w->stickYAccum[slot] += stickY - 0x1E;
    } else {
        w->stickYAccum[slot] = 0;
    }

    if (w->stickXAccum[slot] < -500) {
        input |= 1;
        w->stickXAccum[slot] += 200;
    } else if (w->stickXAccum[slot] > 500) {
        input |= 2;
        w->stickXAccum[slot] -= 200;
    }

    if (w->stickYAccum[slot] < -500) {
        input |= 4;
        w->stickYAccum[slot] += 200;
    } else if (w->stickYAccum[slot] > 500) {
        input |= 8;
        w->stickYAccum[slot] -= 200;
    }

    return input;
}

/**
 * @note Address: 0x800811C8
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Gives a COM player its items: 1, 2, 3, then two different random ones
 * from 4-17, never 15.
 */
void FillVsPickList(LevelTransitionPlayerRecord *player) {
    int first;
    int second;

    do {
        first = MTRandom() % 14 + 4;
    } while (first == 15);
    do {
        do {
            second = MTRandom() % 14 + 4;
        } while (second == 15);
    } while (second == first);

    player->stockedItems[0] = 1;
    player->stockedItems[1] = 2;
    player->stockedItems[2] = 3;
    player->stockedItems[3] = first;
    player->stockedItems[4] = second;
}

/**
 * @note Address: 0x800810F0
 * @note Size: 0xD8
 * @note Match: 100.00% (fuzzy)
 *
 * Builds the Vs setup wizard's player order at `wizard+0x3C`: the index of
 * every pad slot (`wizard+0`, 4 PadSlot pointers) with a controller
 * plugged in (its raw PADStatus copy's `err`, at PadSlot+0x22, isn't
 * PAD_ERR_NO_CONTROLLER), then 4 for each unused entry.
 */
void BuildVsPlayerOrder(VsSetupWizard *wizard) {
    VsSetupWizard *w = wizard;
    int i;
    int count;

    for (i = count = 0; i < 4; i++) {
        if (w != NULL && w->pads[i]->err != PAD_ERR_NO_CONTROLLER) {
            w->playerOrder[count++] = i;
        }
    }
    for (; count < 4; count++) {
        w->playerOrder[count] = 4;
    }
}

/**
 * @note Address: 0x8007F544
 * @note Size: 0x1BAC
 * @note Match: 99.38% (fuzzy)
 *
 * The per-frame update of the VS mode setup wizard (GAME_STATE_VS_SETUP,
 * state 13): runs `b` catch-up ticks of the phase machine (`phase`: the
 * ruleset picker, ASSIGN PLAYERS, SELECT A CHARACTER AND FROG, a
 * transition tick, and GET READY's per-player item picking), then ticks
 * every icon and widget. It runs once when VS mode starts from the main
 * menu; UpdateVsArenaSetupState is the per-hole setup reached later through
 * the hole preview.
 *
 * GET READY (phase 6): the active player moves a cursor over the item grid
 * (gridIcons, positions from g_vsWizardIconPos) and the pick list
 * (pickIcons); picking an item flies its icon into the next pick slot,
 * and removing a pick shifts the later ones down. When every player is
 * done their picks go to g_levelTransitionParams.players[].stockedItems.
 *
 * Residual: saved-register numbering (the pad trigger bits and the phase 5
 * player loop).
 */
void UpdateVsSetupWizard(VsSetupWizard *wizard, s32 b) {
    int i;
    f32 current2;
    f32 current3;
    f32 current4;
    f32 x3;
    f32 y3;
    f32 x4;
    f32 y4;
    VsWizardIcon *pickIcons;
    VsWizardIcon *gridIcons;
    int trg2;
    int trg3;
    int pickedItem;
    int pickRowBase;
    int tickIndex;
    int tickIndex2;
    int nextActive;
    int nextActive2;
    ApproachValue *iconTicker;
    ApproachValue *tweens2;
    int foundPlayer;
    int orderIndex;
    int padTrig;
    int rowIndex;
    int orderIdx;
    int orderIdx2;
    int orderIdx3;
    int scanIndex;
    int foundNext;
    u8 phase2;
    u8 gridCursor2;
    u8 gridCursor3;
    u8 gridCursor4;
    u8 phase3;
    u8 optionCursor2;
    u8 optionCursor3;
    u8 optionCursor4;
    u8 playerOrder2;
    u8 playerOrder3;
    u8 slotCursor2;
    u8 optionCursor5;
    u8 optionCursor6;
    u8 slotCursor3;
    u8 setupPlayer2;
    u8 playerOrder4;
    u8 setupPlayer3;
    u8 subState2;
    u8 pickCountLeft;
    u8 pickCount3;
    u8 listCursor2;
    u8 enabledLeft;
    u8 slotCursor4;
    u8 slotCursor5;
    u8 slotCursor6;
    u8 optionCursor7;
    u8 playerOrder9;
    u8 gridCursor5;
    u8 orderedPad;
    u8 setupPlayer4;
    u8 listCursor3;
    u8 gridCursor6;
    u8 pickCount4;
    u8 field36Item;
    u8 groupCandidate;
    u8 activePlayer2;
    int padSlotValue;
    u8 listCursor4;
    int padCursor;
    u8 exitReasonValue;
    VsWizardIcon *pickIcon;
    VsWizardIcon *gridIcon;
    VsWizardIcon *lastPickIcon;
    VsWizardIcon *pickedGridIcon;

    for (rowIndex = 0; rowIndex < b; rowIndex++) {
        if (rowIndex > 0) {
            wizard->pads[0] = UpdatePadSystem(0);
        } else {
            wizard->pads[0] = (PadSlot *) g_padStatus;
        }
        wizard->pads[1] = UpdatePadSystem(1);
        wizard->pads[2] = UpdatePadSystem(2);
        wizard->pads[3] = UpdatePadSystem(3);
        phase2 = wizard->phase;
        if (phase2 == 6) {
            playerOrder9 = wizard->playerOrder[wizard->activePlayer];
            trg2 = wizard->pads[playerOrder9]->trg;
            padTrig = trg2 | StickToDpad(wizard, playerOrder9);
        } else if ((phase2 == 4) && (orderedPad = wizard->playerOrder[wizard->setupPlayer], ((orderedPad < 4U) != 0))) {
            trg3 = wizard->pads[orderedPad]->trg;
            padTrig = trg3 | StickToDpad(wizard, orderedPad);
        } else {
            padTrig = wizard->pads[3]->trg | (wizard->pads[2]->trg | (wizard->pads[0]->trg | wizard->pads[1]->trg));
            for (padCursor = 0; padCursor < 4; padCursor++) {
                padTrig |= StickToDpad(wizard, padCursor);
            }
        }
        wizard->frameCount = (u8) (wizard->frameCount + 1);
        wizard->fieldB1A = (u8) (wizard->fieldB1A + 1);
        phase3 = wizard->phase;
        switch (phase3) {                        /* switch 1 - 7-way (states 0-6); state 0 is a no-op fallthrough to the tail, matching retail's own entry 0 target */
        case 0:                                     /* switch 1 */
            break;
        case 1:                                     /* switch 1 */
            BuildVsPlayerOrder(wizard);
            if (padTrig & 0x200) {
                PlayUISound(0x17B);
            } else if (padTrig & 0x100) {
                if ((u8) wizard->scoringMode != 0) {
                    wizard->optionScale[wizard->optionCursor].target = 1.0f;
                    wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                    wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                    wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                    wizard->optionCursor = 1U;
                    wizard->optionScale[wizard->optionCursor].target = 1.25f;
                    wizard->optionScale[wizard->optionCursor].rate = 0.4f;
                    wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                    wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                    slotCursor4 = wizard->slotCursor;
                    if (slotCursor4 > (u8) wizard->optionCursor) {
                        wizard->slotScale[slotCursor4].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) wizard->optionCursor;
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                    }
                    wizard->phase = 3U;
                    wizard->panelX[0].target = (f32) -640.0f;
                    wizard->panelX[0].rate = (f32) 0.3f;
                    wizard->panelX[2].target = (f32) 0.0f;
                    wizard->panelX[2].rate = (f32) 0.2f;
                } else {
                    wizard->phase = 2U;
                    wizard->panelX[0].target = (f32) -640.0f;
                    wizard->panelX[0].rate = (f32) 0.3f;
                    wizard->panelX[1].target = (f32) 0.0f;
                    wizard->panelX[1].rate = (f32) 0.2f;
                }
                PlayUISound(0x178);
            } else {
                if (padTrig & 8) {
                    if ((u8) wizard->scoringMode != 0) {
                        wizard->scoringMode = 0U;
                        wizard->scoringChoices[0].scale.target = (f32) 1.25f;
                        wizard->scoringChoices[0].scale.rate = 0.4f;
                        wizard->scoringChoices[0].alpha.target = (f32) 255.0f;
                        wizard->scoringChoices[0].alpha.rate = (f32) 0.2f;
                        wizard->scoringChoices[1].scale.target = (f32) 1.0f;
                        wizard->scoringChoices[1].scale.rate = (f32) 0.3f;
                        wizard->scoringChoices[1].alpha.target = (f32) 0.0f;
                        wizard->scoringChoices[1].alpha.rate = (f32) 0.3f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (padTrig & 4) {
                    if ((u8) wizard->scoringMode == 0) {
                        wizard->scoringMode = 1U;
                        wizard->scoringChoices[1].scale.target = (f32) 1.25f;
                        wizard->scoringChoices[1].scale.rate = 0.4f;
                        wizard->scoringChoices[1].alpha.target = (f32) 255.0f;
                        wizard->scoringChoices[1].alpha.rate = (f32) 0.2f;
                        wizard->scoringChoices[0].scale.target = (f32) 1.0f;
                        wizard->scoringChoices[0].scale.rate = (f32) 0.3f;
                        wizard->scoringChoices[0].alpha.target = (f32) 0.0f;
                        wizard->scoringChoices[0].alpha.rate = (f32) 0.3f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case 2:                                     /* switch 1 */
            BuildVsPlayerOrder(wizard);
            if (padTrig & 0x200) {
                wizard->phase = 1U;
                wizard->panelX[1].target = (f32) 640.0f;
                wizard->panelX[1].rate = (f32) 0.3f;
                wizard->panelX[0].target = (f32) 0.0f;
                wizard->panelX[0].rate = (f32) 0.2f;
                PlayUISound(0x17B);
            } else if (padTrig & 0x100) {
                optionCursor2 = wizard->optionCursor;
                if (optionCursor2 == 0) {
                    f32 rate4A8 = 0.2f;
                    wizard->phase = 4U;
                    wizard->field31 = 0U;
                    wizard->field36 = 0U;
                    wizard->setupPlayer = 0U;
                    wizard->panelX[1].target = (f32) -640.0f;
                    wizard->panelX[1].rate = rate4A8;
                    wizard->panelX[3].target = (f32) 0.0f;
                    wizard->panelX[3].rate = rate4A8;
                } else {
                    slotCursor5 = wizard->slotCursor;
                    if (slotCursor5 > optionCursor2) {
                        wizard->slotScale[slotCursor5].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) wizard->optionCursor;
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                    }
                    wizard->phase = 3U;
                    wizard->panelX[1].target = (f32) -640.0f;
                    wizard->panelX[1].rate = (f32) 0.2f;
                    wizard->panelX[2].target = (f32) 0.0f;
                    wizard->panelX[2].rate = (f32) 0.2f;
                }
                PlayUISound(0x178);
            } else {
                if (padTrig & 8) {
                    optionCursor3 = wizard->optionCursor;
                    if (optionCursor3 != 0) {
                        wizard->optionScale[optionCursor3].target = 1.0f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                        wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                        wizard->optionCursor = (u8) (wizard->optionCursor - 1);
                        wizard->optionScale[wizard->optionCursor].target = 1.25f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.4f;
                        wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                        slotCursor6 = wizard->slotCursor;
                        if (slotCursor6 > (u8) wizard->optionCursor) {
                            wizard->slotScale[slotCursor6].target = 1.0f;
                            wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                            wizard->slotCursor = (u8) wizard->optionCursor;
                            wizard->slotScale[wizard->slotCursor].target = 1.25f;
                            wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                        }
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (padTrig & 4) {
                    optionCursor4 = wizard->optionCursor;
                    if (optionCursor4 < 3U) {
                        wizard->optionScale[optionCursor4].target = 1.0f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                        wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                        wizard->optionCursor = (u8) (wizard->optionCursor + 1);
                        wizard->optionScale[wizard->optionCursor].target = 1.25f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.4f;
                        wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case 3:                                     /* switch 1 */
            for (orderIdx = 0; orderIdx < 4; orderIdx++) {
                u8 order = wizard->playerOrder[orderIdx];

                if ((order != 4) && (wizard->pads[order]->err == PAD_ERR_NO_CONTROLLER)) {
                    wizard->playerOrder[orderIdx] = 4U;
                }
            }
            wizard->fieldB1B = 1U;
            optionCursor7 = wizard->optionCursor;
            for (orderIdx = 0; orderIdx <= (s32) optionCursor7; orderIdx++) {
                if ((u8) wizard->playerOrder[orderIdx] != 4) {
                    wizard->fieldB1B = 0U;
                    break;
                }
            }
            if (padTrig & 0x200) {
                if ((u8) wizard->scoringMode != 0) {
                    wizard->phase = 1U;
                    wizard->panelX[2].target = (f32) 640.0f;
                    wizard->panelX[2].rate = (f32) 0.3f;
                    wizard->panelX[0].target = (f32) 0.0f;
                    wizard->panelX[0].rate = (f32) 0.2f;
                } else {
                    wizard->phase = 2U;
                    wizard->panelX[2].target = (f32) 640.0f;
                    wizard->panelX[2].rate = (f32) 0.3f;
                    wizard->panelX[1].target = (f32) 0.0f;
                    wizard->panelX[1].rate = (f32) 0.2f;
                }
                wizard->fieldB1B = 0U;
                PlayUISound(0x17B);
            } else if (padTrig & 0x100) {
                if ((u8) wizard->fieldB1B != 0) {
                    PlayUISound(0x17C);
                } else {
                    wizard->phase = 4U;
                    wizard->field31 = 0U;
                    wizard->field36 = 0U;
                    wizard->setupPlayer = 0U;
                    wizard->panelX[2].target = (f32) -640.0f;
                    wizard->panelX[2].rate = (f32) 0.2f;
                    wizard->panelX[3].target = (f32) 0.0f;
                    wizard->panelX[3].rate = (f32) 0.2f;
                    PlayUISound(0x178);
                }
            } else {
                if (padTrig & 8) {
                    do {
                        wizard->playerOrder[wizard->slotCursor] = (wizard->playerOrder[wizard->slotCursor] + 4) % 5;
                        playerOrder2 = wizard->playerOrder[wizard->slotCursor];
                    } while (playerOrder2 != 4 && wizard->pads[playerOrder2]->err == PAD_ERR_NO_CONTROLLER);
                    PlayUISound(0x177);
                    wizard->fieldB1B = 1U;
                    optionCursor5 = wizard->optionCursor;
                    for (orderIdx2 = 0; orderIdx2 <= (s32) optionCursor5; orderIdx2++) {
                        if ((u8) wizard->playerOrder[orderIdx2] != 4) {
                            wizard->fieldB1B = 0U;
                            break;
                        }
                    }
                }
                if (padTrig & 4) {
                    do {
                        wizard->playerOrder[wizard->slotCursor] = (wizard->playerOrder[wizard->slotCursor] + 1) % 5;
                        playerOrder3 = wizard->playerOrder[wizard->slotCursor];
                    } while (playerOrder3 != 4 && wizard->pads[playerOrder3]->err == PAD_ERR_NO_CONTROLLER);
                    PlayUISound(0x177);
                    wizard->fieldB1B = 1U;
                    optionCursor6 = wizard->optionCursor;
                    for (orderIdx3 = 0; orderIdx3 <= (s32) optionCursor6; orderIdx3++) {
                        if ((u8) wizard->playerOrder[orderIdx3] != 4) {
                            wizard->fieldB1B = 0U;
                            break;
                        }
                    }
                }
                if (padTrig & 1) {
                    slotCursor2 = wizard->slotCursor;
                    if (slotCursor2 != 0) {
                        wizard->slotScale[slotCursor2].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) (wizard->slotCursor - 1);
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (padTrig & 2) {
                    slotCursor3 = wizard->slotCursor;
                    if (slotCursor3 < (u8) wizard->optionCursor) {
                        wizard->slotScale[slotCursor3].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (u8) (wizard->slotCursor + 1);
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
            }
            break;
        case 4:                                     /* switch 1 */
            if (padTrig & 0x200) {
                if ((u8) wizard->field31 != 0) {
                    wizard->unlockedItems = (s32) (wizard->unlockedItems | (1 << wizard->field40[wizard->setupPlayer]));
                    wizard->field36 = (u8) wizard->field40[wizard->setupPlayer];
                    wizard->field31 = 0U;
                } else {
                    setupPlayer2 = wizard->setupPlayer;
                    if (setupPlayer2 != 0) {
                        wizard->setupPlayer = (u8) (setupPlayer2 - 1);
                        wizard->unlockedGroups = (s32) (wizard->unlockedGroups | (1 << wizard->field44[wizard->setupPlayer]));
                        wizard->field36 = (u8) wizard->field44[wizard->setupPlayer];
                        wizard->field31 = 1U;
                    } else if ((u8) wizard->optionCursor == 0) {
                        wizard->phase = 2U;
                        wizard->panelX[3].target = (f32) 640.0f;
                        wizard->panelX[3].rate = (f32) 0.3f;
                        wizard->panelX[1].target = (f32) 0.0f;
                        wizard->panelX[1].rate = (f32) 0.2f;
                    } else {
                        wizard->phase = 3U;
                        wizard->panelX[3].target = (f32) 640.0f;
                        wizard->panelX[3].rate = (f32) 0.3f;
                        wizard->panelX[2].target = (f32) 0.0f;
                        wizard->panelX[2].rate = (f32) 0.2f;
                    }
                }
                PlayUISound(0x17B);
            } else if (padTrig & 0x100) {
                PlayUISound(0x179);
                if ((u8) wizard->field31 != 0) {
                    wizard->unlockedGroups = (s32) (wizard->unlockedGroups & ~(1 << wizard->field44[wizard->setupPlayer]));
                    wizard->setupPlayer = (u8) (wizard->setupPlayer + 1);
                    setupPlayer4 = wizard->setupPlayer;
                    if (setupPlayer4 > (u8) wizard->optionCursor) {
                        wizard->phase = 5U;
                        wizard->startDelay = (f32) 1.0f;
                    } else {
                        wizard->field36 = (u8) g_vsWizardNextCharacter[wizard->field40[setupPlayer4 - 1]];
                        for (;;) {
                            field36Item = wizard->field36;
                            if (wizard->unlockedItems & (1 << field36Item)) {
                                break;
                            }
                            wizard->field36 = (u8) ((field36Item + 1) % 18);
                        }
                        wizard->field40[wizard->setupPlayer] = field36Item;
                        wizard->field31 = 0U;
                    }
                } else {
                    wizard->unlockedItems = (s32) (wizard->unlockedItems & ~(1 << wizard->field40[wizard->setupPlayer]));
                    wizard->field36 = (u8) g_vsWizardDefaultFrog[wizard->field40[wizard->setupPlayer]];
                    for (;;) {
                        groupCandidate = wizard->field36;
                        if (wizard->unlockedGroups & (1 << groupCandidate)) {
                            break;
                        }
                        wizard->field36 = (u8) ((groupCandidate + 1) % 11);
                    }
                    wizard->field44[wizard->setupPlayer] = groupCandidate;
                    wizard->field31 = 1U;
                }
            } else {
                if (padTrig & 1) {
                    PlayUISound(0x177);
                    if ((u8) wizard->field31 != 0) {
                        do {
                            wizard->field36 = (wizard->field36 + 0xA) % 11;
                        } while (!(wizard->unlockedGroups & (1 << wizard->field36)));
                        wizard->field44[wizard->setupPlayer] = wizard->field36;
                    } else {
                        do {
                            wizard->field36 = (wizard->field36 + 0x11) % 18;
                        } while (!(wizard->unlockedItems & (1 << wizard->field36)));
                        wizard->field40[wizard->setupPlayer] = wizard->field36;
                    }
                }
                if (padTrig & 2) {
                    PlayUISound(0x177);
                    if ((u8) wizard->field31 != 0) {
                        do {
                            wizard->field36 = (wizard->field36 + 1) % 11;
                        } while (!(wizard->unlockedGroups & (1 << wizard->field36)));
                        wizard->field44[wizard->setupPlayer] = wizard->field36;
                    } else {
                        do {
                            wizard->field36 = (wizard->field36 + 1) % 18;
                        } while (!(wizard->unlockedItems & (1 << wizard->field36)));
                        wizard->field40[wizard->setupPlayer] = wizard->field36;
                    }
                }
            }
            break;
        case 5:                                     /* switch 1 */
            wizard->startDelay = (f32) (wizard->startDelay - (1.0f / 30.0f));
            if (wizard->startDelay < 0.0f) {
                foundPlayer = 0;
                nextActive = 0;
                exitReasonValue = 2;
                if ((u8) wizard->scoringMode != 0) {
                    exitReasonValue = 4;
                }
                orderIndex = 0;
                g_levelTransitionParams.exitReason = exitReasonValue;
                g_levelTransitionParams.playerCount = wizard->setupPlayer;
                while (orderIndex < (s32) wizard->setupPlayer) {
                    if ((u8) wizard->playerOrder[orderIndex] < 4U) {
                        if (foundPlayer == 0) {
                            nextActive = orderIndex;
                            foundPlayer = 1;
                        }
                    } else {
                        FillVsPickList(&g_levelTransitionParams.players[orderIndex]);
                    }
                    padSlotValue = -1;
                    g_levelTransitionParams.players[orderIndex].id = wizard->field40[orderIndex];
                    g_levelTransitionParams.players[orderIndex].field2 = wizard->field44[orderIndex];
                    playerOrder4 = wizard->playerOrder[orderIndex];
                    if (playerOrder4 <= 3U) {
                        padSlotValue = playerOrder4;
                    }
                    g_levelTransitionParams.players[orderIndex].padSlot = padSlotValue;
                    orderIndex += 1;
                }
                if (foundPlayer != 0) {
                    wizard->phase = 6U;
                    wizard->activePlayer = (u8) nextActive;
                    memcpy(wizard->itemEnabled, g_vsWizardItemCounts, sizeof(g_vsWizardItemCounts));
                    wizard->subState = 2U;
                    wizard->gridCursor = 0U;
                    wizard->listCursor = 0U;
                    wizard->pickCount = 0U;
                    ResetVsWizardItemScales(wizard, nextActive);
                    wizard->itemIcons[nextActive][0].scale.target = (f32) 1.5f;
                    wizard->itemIcons[nextActive][0].scale.current = (f32) 1.5f;
                    wizard->panelX[3].target = (f32) -640.0f;
                    wizard->panelX[3].rate = (f32) 0.3f;
                    wizard->playerPanelX[nextActive].target = (f32) 0.0f;
                    wizard->playerPanelX[nextActive].rate = (f32) 0.2f;
                    wizard->gridScale.target = (f32) 0.7f;
                    wizard->gridScale.current = (f32) 0.7f;
                    wizard->cursorIcon.scale.target = (f32) 1.0f;
                    wizard->cursorIcon.scale.current = (f32) 1.0f;
                    UpdateVsWizardCursorWidgetPos(wizard);
                } else {
                    wizard->phase = 0U;
                    g_nextGameStateIndex = GAME_STATE_PLANET_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
            }
            break;
        case 6:                                     /* switch 1 */
            activePlayer2 = wizard->activePlayer;
            pickRowBase = activePlayer2 * 5;
            gridIcons = wizard->itemIcons[activePlayer2];
            pickIcons = &wizard->icons[68 + pickRowBase];
            if (padTrig & 0x1000) {
                wizard->playerPanelX[activePlayer2].target = (f32) -640.0f;
                wizard->playerPanelX[activePlayer2].rate = (f32) 0.3f;
                                scanIndex = activePlayer2 + 1;
                foundNext = 0;
                nextActive2 = 0;
                g_levelTransitionParams.players[activePlayer2].stockedItems[0] = wizard->picks[activePlayer2][0];
                g_levelTransitionParams.players[activePlayer2].stockedItems[1] = wizard->picks[activePlayer2][1];
                g_levelTransitionParams.players[activePlayer2].stockedItems[2] = wizard->picks[activePlayer2][2];
                g_levelTransitionParams.players[activePlayer2].stockedItems[3] = wizard->picks[activePlayer2][3];
                g_levelTransitionParams.players[activePlayer2].stockedItems[4] = wizard->picks[activePlayer2][4];
                setupPlayer3 = wizard->setupPlayer;
                for (; scanIndex < (s32) setupPlayer3; scanIndex++) {
                    if (((u8) wizard->playerOrder[scanIndex] < 4U) && (foundNext == 0)) {
                        nextActive2 = scanIndex;
                        foundNext = 1;
                    }
                }
                if (foundNext != 0) {
                    wizard->phase = 6U;
                    wizard->activePlayer = (u8) nextActive2;
                    memcpy(wizard->itemEnabled, g_vsWizardItemCounts, sizeof(g_vsWizardItemCounts));
                    wizard->subState = 2U;
                    wizard->gridCursor = 0U;
                    wizard->listCursor = 0U;
                    wizard->pickCount = 0U;
                    ResetVsWizardItemScales(wizard, nextActive2);
                    wizard->itemIcons[nextActive2][0].scale.target = (f32) 1.5f;
                    wizard->itemIcons[nextActive2][0].scale.current = (f32) 1.5f;
                    wizard->playerPanelX[nextActive2].target = (f32) 0.0f;
                    wizard->playerPanelX[nextActive2].rate = (f32) 0.2f;
                    wizard->gridScale.target = (f32) 0.7f;
                    wizard->gridScale.current = (f32) 0.7f;
                    UpdateVsWizardCursorWidgetPos(wizard);
                } else {
                    wizard->phase = 0U;
                    g_nextGameStateIndex = GAME_STATE_PLANET_SELECT;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                }
                wizard->field32 = 1;
                PlayUISound(0x179);
            } else {
                subState2 = wizard->subState;
                switch ((s32) subState2) {         /* switch 2; irregular */
                case 1:                             /* switch 2 */
                    if (padTrig & 0x100) {
                        int slot;

                        listCursor4 = wizard->listCursor;
                        pickedItem = wizard->picks[activePlayer2][listCursor4] - 1;
                        lastPickIcon = &pickIcons[(wizard->pickCount - 1)];
                        pickedGridIcon = &gridIcons[pickedItem];
                        for (slot = listCursor4; slot < wizard->pickCount - 1; slot++) {
                            wizard->picks[wizard->activePlayer][slot] = wizard->picks[wizard->activePlayer][slot + 1];
                            wizard->pickMarkers[wizard->activePlayer][slot] = wizard->pickMarkers[wizard->activePlayer][slot + 1];
                            pickIcons[slot].x.current = pickIcons[slot].x.target = (f32) g_vsWizardIconPos[68 + slot + 1].x;
                            pickIcons[slot].y.current = pickIcons[slot].y.target = (f32) g_vsWizardIconPos[68 + slot + 1].y;
                            pickIcons[slot].scale.current = pickIcons[slot].scale.target = 1.0f;
                            pickIcons[slot].x.target = (f32) g_vsWizardIconPos[68 + slot].x;
                            pickIcons[slot].x.rate = 0.4f;
                            pickIcons[slot].y.target = (f32) g_vsWizardIconPos[68 + slot].y;
                            pickIcons[slot].y.rate = 0.4f;
                        }
                        wizard->picks[wizard->activePlayer][wizard->pickCount - 1] = 0;
                        if ((u8) wizard->itemEnabled[pickedItem] == 0) {
                            wizard->pickMarkers[wizard->activePlayer][wizard->pickCount - 1] = 0;
                            x3 = (f32) g_vsWizardIconPos[68 + wizard->listCursor].x;
                            pickedGridIcon->x.target = x3;
                            pickedGridIcon->x.current = x3;
                            y3 = (f32) g_vsWizardIconPos[68 + wizard->listCursor].y;
                            pickedGridIcon->y.target = y3;
                            pickedGridIcon->y.current = y3;
                            pickedGridIcon->scale.target = (f32) 1.0f;
                            pickedGridIcon->scale.current = (f32) 1.0f;
                            pickedGridIcon->x.target = (f32) g_vsWizardIconPos[pickedItem].x;
                            pickedGridIcon->x.rate = 0.4f;
                            pickedGridIcon->y.target = (f32) g_vsWizardIconPos[pickedItem].y;
                            pickedGridIcon->y.rate = 0.4f;
                        } else {
                            wizard->pickMarkers[wizard->activePlayer][wizard->pickCount - 1] = pickedItem + 1;
                            x4 = (f32) g_vsWizardIconPos[68 + wizard->listCursor].x;
                            lastPickIcon->x.target = x4;
                            lastPickIcon->x.current = x4;
                            y4 = (f32) g_vsWizardIconPos[68 + wizard->listCursor].y;
                            lastPickIcon->y.target = y4;
                            lastPickIcon->y.current = y4;
                            lastPickIcon->scale.target = (f32) 1.0f;
                            lastPickIcon->scale.current = (f32) 1.0f;
                            lastPickIcon->x.target = (f32) g_vsWizardIconPos[pickedItem].x;
                            lastPickIcon->x.rate = 0.4f;
                            lastPickIcon->y.target = (f32) g_vsWizardIconPos[pickedItem].y;
                            lastPickIcon->y.rate = 0.4f;
                        }
                        wizard->itemEnabled[pickedItem] = wizard->itemEnabled[pickedItem] + 1;
                        pickCountLeft = wizard->pickCount - 1;
                        wizard->pickCount = pickCountLeft;
                        if (pickCountLeft == 0) {
                            wizard->subState = 2U;
                            if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                            }
                            UpdateVsWizardCursorWidgetPos(wizard);
                        } else {
                            pickCount3 = wizard->pickCount;
                            if ((u8) wizard->listCursor >= pickCount3) {
                                wizard->listCursor = (u8) (pickCount3 - 1);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            }
                        }
                        PlayUISound(0x178);
                        wizard->field32 = 1;
                    } else if (padTrig & 8) {
                        PlayUISound(0x17C);
                    } else if (padTrig & 4) {
                        wizard->subState = 2U;
                        if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                            gridIcons[wizard->gridCursor].scale.target = 1.5f;
                            gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                        }
                        PlayUISound(0x184);
                        UpdateVsWizardCursorWidgetPos(wizard);
                    } else {
                        if (padTrig & 1) {
                            listCursor2 = wizard->listCursor;
                            if (listCursor2 != 0) {
                                wizard->listCursor = (u8) (listCursor2 - 1);
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (padTrig & 2) {
                            listCursor3 = wizard->listCursor;
                            if ((s32) listCursor3 < (s32) (wizard->pickCount - 1)) {
                                wizard->listCursor = (u8) (listCursor3 + 1);
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    if (padTrig & 0x100) {
                        pickCount4 = wizard->pickCount;
                        if (pickCount4 < 5U) {
                            gridCursor6 = wizard->gridCursor;
                            if ((u8) wizard->itemEnabled[gridCursor6] != 0) {
                                                                gridIcon = &gridIcons[gridCursor6];
                                current2 = gridIcon->x.current;
                                pickIcon = &pickIcons[pickCount4];
                                pickIcon->x.target = current2;
                                pickIcon->x.current = current2;
                                current3 = gridIcon->y.current;
                                pickIcon->y.target = current3;
                                pickIcon->y.current = current3;
                                current4 = gridIcon->scale.current;
                                pickIcon->scale.target = current4;
                                pickIcon->scale.current = current4;
                                pickIcon->x.target = (f32) g_vsWizardIconPos[68 + wizard->pickCount].x;
                                pickIcon->x.rate = 0.4f;
                                pickIcon->y.target = (f32) g_vsWizardIconPos[68 + wizard->pickCount].y;
                                pickIcon->y.rate = 0.4f;
                                pickIcon->scale.target = (f32) 1.0f;
                                pickIcon->scale.rate = 0.4f;
                                enabledLeft = wizard->itemEnabled[wizard->gridCursor] - 1;
                                wizard->itemEnabled[wizard->gridCursor] = enabledLeft;
                                if (enabledLeft == 0) {
                                    gridIcon->scale.target = (f32) 0.0f;
                                    gridIcon->scale.current = (f32) 0.0f;
                                }
                                wizard->picks[wizard->activePlayer][wizard->pickCount] = wizard->gridCursor + 1;
                                wizard->pickMarkers[wizard->activePlayer][wizard->pickCount] = wizard->gridCursor + 1;
                                wizard->pickCount = (u8) (wizard->pickCount + 1);
                                wizard->field32 = 1;
                                PlayUISound(0x178);
                            }
                        }
                    } else {
                        if (padTrig & 1) {
                            gridCursor2 = wizard->gridCursor;
                            if (gridCursor2 != 0) {
                                if (0.0f != gridIcons[gridCursor2].scale.target) {
                                    gridIcons[gridCursor2].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor - 1);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (padTrig & 2) {
                            gridCursor3 = wizard->gridCursor;
                            if (gridCursor3 < 0x10U) {
                                if (0.0f != gridIcons[gridCursor3].scale.target) {
                                    gridIcons[gridCursor3].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor + 1);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (padTrig & 4) {
                            gridCursor4 = wizard->gridCursor;
                            if (gridCursor4 < 0xCU) {
                                if (0.0f != gridIcons[gridCursor4].scale.target) {
                                    gridIcons[gridCursor4].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor + 5);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(0x17C);
                            }
                        }
                        if (padTrig & 8) {
                            gridCursor5 = wizard->gridCursor;
                            if (gridCursor5 < 5U) {
                                if ((u8) wizard->picks[wizard->activePlayer][0] != 0) {
                                    if (0.0f != gridIcons[gridCursor5].scale.target) {
                                        gridIcons[gridCursor5].scale.target = 1.0f;
                                        gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                    }
                                    wizard->subState = 1U;
                                    wizard->listCursor = (u8) (wizard->pickCount - 1);
                                    PlayUISound(0x184);
                                    UpdateVsWizardCursorWidgetPos(wizard);
                                } else {
                                    PlayUISound(0x17C);
                                }
                            } else {
                                if (0.0f != gridIcons[gridCursor5].scale.target) {
                                    gridIcons[gridCursor5].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (u8) (wizard->gridCursor - 5);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(0x184);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            }
                        }
                    }
                    break;
                }
            }
            break;
        }
        tickIndex = 0;
        iconTicker = &wizard->icons[0].x;
        do {
            TickApproachIntegratorWidget(iconTicker);
            TickApproachIntegratorWidget(iconTicker + 1);
            TickApproachIntegratorWidget(iconTicker + 2);
            tickIndex += 1;
            iconTicker += 3;
        } while (tickIndex < 0x59);
        tickIndex2 = 0;
        tweens2 = wizard->tweens;
        do {
            TickApproachIntegratorWidget(tweens2);
            tickIndex2 += 1;
            tweens2 += 1;
        } while (tickIndex2 < 0x19);
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
    }
}

/* Real opaque wizard record shared with game/DrawVsSetupWizard.c/
 * game/UpdateVsSetupWizard.c - see that file's own comment ("defers
 * entirely to the sibling DrawVsSetupWizardItemTrackPanel") and extern declaration. */


/**
 * @note Address: 0x8007E94C
 * @note Size: 0xBF8
 * @note Match: 99.26% (fuzzy)
 *
 * Draws the player-order page of the Vs setup wizard, slid by
 * panelX[2]: an optional frame (while fieldB1B is set), the title, then
 * for each joined player (0..optionCursor) its number and, except for the
 * selected one (slotCursor), its slot frame and character icon scaled by
 * slotScale[]. The selected player's frame and icon are drawn last, with
 * the two cursor arrows. The three cases (two, three, four players) differ
 * only in where the row starts.
 *
 * Residual: the panel position and the row centre trade float registers.
 */
void DrawVsSetupWizardItemTrackPanel(VsSetupWizard *wizard) {
    f32 progress = wizard->panelX[2].current;
    int i;

    if (wizard->fieldB1B != 0) {
        int x0 = (s32) (128.0f + progress);
        int x1 = (s32) (512.0f + progress);
        int x2;

        DrawQuadAtCorners(&g_vsSetupWizardRects[6], 1, x0, 0x164, x1, 0x1A4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[7], 1, x0, 0x144, x1, 0x164);
        x2 = (s32) (544.0f + progress);
        DrawQuadAtCorners(&g_vsSetupWizardRects[8], 1, x1, 0x144, x2, 0x164);
        DrawQuadAtCorners(&g_vsSetupWizardRects[9], 1, x1, 0x164, x2, 0x1A4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xA], 1, x1, 0x1A4, x2, 0x1C4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xB], 1, x0, 0x1A4, x1, 0x1C4);
        x1 = (s32) (96.0f + progress);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xC], 1, x1, 0x1A4, x0, 0x1C4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xD], 1, x1, 0x164, x0, 0x1A4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xE], 1, x1, 0x144, x0, 0x164);
    }

    DrawQuadOffsetXY(&g_vsSetupWizardRects[0x20], 1, (s32) (120.0f + progress), 0x46);

    switch (wizard->optionCursor) {
    case 1:
        for (i = 0; i <= (s32) wizard->optionCursor; i++) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21 + i], 1, (s32) (243.0f + (progress + (f32) (i * 0x60))), 0xA1);
            if (i != (s32) wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 dy = 40.0f * spread;
                f32 center = 274.0f + (progress + (f32) (i * 0x60));
                f32 dx = 48.0f * spread;

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dy = 40.0f * spread;
                dx = 48.0f * spread;
                DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + wizard->playerOrder[i]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            }
        }
        {
            int sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dy = 40.0f * spread;
            f32 dx = 48.0f * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = 274.0f + selProgress;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dy = 40.0f * spread;
            dx = 48.0f * spread;
            DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + wizard->playerOrder[sel]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x26], 1, (s32) (250.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x27], 1, (s32) (250.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    case 2:
        for (i = 0; i <= (s32) wizard->optionCursor; i++) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21 + i], 1, (s32) (195.0f + (progress + (f32) (i * 0x60))), 0xA1);
            if (i != (s32) wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 center = 226.0f + (progress + (f32) (i * 0x60));
                f32 dy = 40.0f * spread;
                f32 dx = 48.0f * spread;

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dy = 40.0f * spread;
                dx = 48.0f * spread;
                DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + wizard->playerOrder[i]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            }
        }
        {
            int sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dy = 40.0f * spread;
            f32 dx = 48.0f * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = 226.0f + selProgress;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dy = 40.0f * spread;
            dx = 48.0f * spread;
            DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + wizard->playerOrder[sel]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x26], 1, (s32) (202.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x27], 1, (s32) (202.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    default:
        for (i = 0; i <= (s32) wizard->optionCursor; i++) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21 + i], 1, (s32) (147.0f + (progress + (f32) (i * 0x60))), 0xA1);
            if (i != (s32) wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 center = 178.0f + (progress + (f32) (i * 0x60));
                f32 dx = 48.0f * spread;
                f32 dy = 40.0f * spread;

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dy = 40.0f * spread;
                dx = 48.0f * spread;
                DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + wizard->playerOrder[i]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            }
        }
        {
            int sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dy = 40.0f * spread;
            f32 dx = 48.0f * spread;
            f32 selProgress = progress + (f32) (sel * 0x60);
            f32 center = 178.0f + selProgress;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dy = 40.0f * spread;
            dx = 48.0f * spread;
            DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + wizard->playerOrder[sel]], 1, (s32) (center - dx), (s32) (266.0f - dy), (s32) (center + dx), (s32) (266.0f + dy));
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x26], 1, (s32) (154.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x27], 1, (s32) (154.0f + (progress + (f32) (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    }
}

/**
 * @note Address: 0x8007D718
 * @note Size: 0x1234
 * @note Match: 97.18% (fuzzy)
 *
 * Draws the Vs setup wizard. Each panel is drawn only while its slide-in
 * position (`panelX[]`, `playerPanelX[]`) is on screen, within
 * [-640, 640]: the scrolling 9x6 tiled background, the scoring-rule page,
 * the hole-count page, the item track page (DrawVsSetupWizardItemTrackPanel),
 * the player-order page, and one item-pick panel per player (written out
 * four times; retail does not loop over them). Ends with the screen fade
 * overlays.
 *
 * Residual: in the hole-count page's unused loop retail computes `n * 2`
 * at run time where this build folds it to a constant; the rest is
 * saved-register numbering in the background grid and player-order loops.
 */
void DrawVsSetupWizard(VsSetupWizard *wizard) {
    int col, row;

    ResetRenderState();
    SetTextRenderState();
    BindSlotMessageTexture(4);

    /* Repeating 9x6 tiled background grid, phase-scrolled by +0xB18. */
    for (col = 0; col < 9; col++) {
        for (row = 0; row < 6; row++) {
            int scroll = wizard->frameCount;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0], 1,
                               (scroll & 0x7f) + ((row - 1) << 7), (col << 6) - (scroll & 0x3f),
                               (scroll & 0x7f) + (row << 7), ((col + 1) << 6) - (scroll & 0x3f));
        }
    }

    /* "VS SETTINGS" ruleset picker: hole-count choice (4-way). */
    if (wizard->panelX[0].current < 640.0f && wizard->panelX[0].current > -640.0f) {
        f32 base = wizard->panelX[0].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[1], 1, (s32) (159.0f + base), 0x45);
        {
            int dx = (s32) (24.0f * wizard->scoringChoices[0].scale.current);
            f32 dy = 214.0f + base;

            DrawQuadAtCorners(&g_vsSetupWizardRects[2], 1, (s32) dy, 0xb9 - dx,
                               (s32) (dy + (f32) (s32) (184.0f * wizard->scoringChoices[0].scale.current)), dx + 0xb9);
        }
        {
            int dx = (s32) (24.0f * wizard->scoringChoices[1].scale.current);
            f32 dy = 215.0f + base;

            DrawQuadAtCorners(&g_vsSetupWizardRects[3], 1, (s32) dy, 0xfc - dx,
                               (s32) (dy + (f32) (s32) (216.0f * wizard->scoringChoices[1].scale.current)), dx + 0xfc);
        }
        {
            int dxA = (s32) (24.0f * wizard->scoringChoices[0].scale.current);
            f32 dy = 217.0f + base;
            int dxB;
            int x = (s32) dy;

            DrawQuadAtCorners(&g_vsSetupWizardRects[4], 1, x, 0xb5 - dxA,
                               (s32) (dy + (f32) (s32) (176.0f * wizard->scoringChoices[0].scale.current)), dxA + 0xb5);
            dxB = (s32) (24.0f * wizard->scoringChoices[1].scale.current);
            DrawQuadAtCorners(&g_vsSetupWizardRects[5], 1, x, 0xf7 - dxB,
                               (s32) (dy + (f32) (s32) (208.0f * wizard->scoringChoices[1].scale.current)), dxB + 0xf7);
        }
        {
            int left;
            int right;
            int mid;
            int mid2;

            left = (s32) (128.0f + base);
            right = (s32) (512.0f + base);
            DrawQuadAtCorners(&g_vsSetupWizardRects[6], 1, left, 0x150, right, 0x190);
            DrawQuadAtCorners(&g_vsSetupWizardRects[7], 1, left, 0x130, right, 0x150);
            mid = (s32) (544.0f + base);
            DrawQuadAtCorners(&g_vsSetupWizardRects[8], 1, right, 0x130, mid, 0x150);
            DrawQuadAtCorners(&g_vsSetupWizardRects[9], 1, right, 0x150, mid, 0x190);
            DrawQuadAtCorners(&g_vsSetupWizardRects[10], 1, right, 0x190, mid, 0x1b0);
            DrawQuadAtCorners(&g_vsSetupWizardRects[11], 1, left, 0x190, right, 0x1b0);
            mid2 = (s32) (96.0f + base);
            DrawQuadAtCorners(&g_vsSetupWizardRects[12], 1, mid2, 0x190, left, 0x1b0);
            DrawQuadAtCorners(&g_vsSetupWizardRects[13], 1, mid2, 0x150, left, 0x190);
            DrawQuadAtCorners(&g_vsSetupWizardRects[14], 1, mid2, 0x130, left, 0x150);
        }
    }

    /* "VS SETTINGS" ruleset picker page 2. */
    if (wizard->panelX[1].current < 640.0f && wizard->panelX[1].current > -640.0f) {
        f32 base = wizard->panelX[1].current;
        int i;
        int counter;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x11], 1, (s32) (231.0f + base), 0x1d);
        DrawQuadAtCorners(&g_vsSetupWizardRects[2], 1, (s32) (65.0f + base), 0x11, (s32) (156.0f + (65.0f + base)), 0x39);
        DrawQuadAtCorners(&g_vsSetupWizardRects[4], 1, (s32) (65.0f + base), 0x11, (s32) (149.0f + (65.0f + base)), 0x39);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x12], 1, (s32) (104.0f + base), 0x86);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x13], 1, (s32) (104.0f + base), 0xd6);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x14], 1, (s32) (104.0f + base), 0x126);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x15], 1, (s32) (104.0f + base), 0x176);

        for (i = 0; i < 4; i++) {
            f32 scale = wizard->optionScale[i].current;
            int dy = (s32) (24.0f * scale);
            int dx = (s32) (20.0f * scale);
            int y = 0x94 + i * 0x50;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x16 + i], 1, (s32) ((83.0f + base) - (f32) dx), y - dy,
                               (s32) ((83.0f + base) + (f32) dx), dy + y);
        }

        /* Retail keeps these loops although nothing they compute is used;
         * `counter` is never initialised (an unwritten saved register in
         * retail). */
        {
            int n;
            int i2;

            for (n = 1; n < 5; n++) {
                for (i2 = 0; i2 < (counter >> 1); i2++) {
                    counter = n * 2;
                }
            }
        }
    }

    /* Deferred entirely to the sibling draw function. */
    if (wizard->panelX[2].current < 640.0f && wizard->panelX[2].current > -640.0f) {
        DrawVsSetupWizardItemTrackPanel(wizard);
    }

    /* ASSIGN PLAYERS: 4 per-player join icons. */
    if (wizard->panelX[3].current < 640.0f && wizard->panelX[3].current > -640.0f) {
        f32 base = wizard->panelX[3].current;
        int i;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x28], 1, (s32) (75.0f + base), 0x29);
        for (i = 0; i < wizard->optionCursor + 1; i++) {
            f32 panelY;

            switch (i) {
            case 0:
                panelY = 34.0f + base;
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21], 1,
                                  (s32) (panelY + (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
                break;
            case 1:
                panelY = 186.0f + base;
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x22], 1,
                                  (s32) (panelY + (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
                break;
            case 2:
                panelY = 338.0f + base;
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x23], 1,
                                  (s32) (panelY + (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
                break;
            default:
                panelY = 490.0f + base;
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x24], 1,
                                  (s32) (panelY + (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
                break;
            }

            {
                f32 rowY = (22.0f + base) + (f32) (i * 0x98);

                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x29], 1,
                                  (s32) (rowY + (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x9d);
                rowY = (17.0f + base) + (f32) (i * 0x98);
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x2a], 1,
                                  (s32) (rowY + (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x98);
            }

            {
                int fixedWidth = ((s32) wizard->playerOrder[i] > 3) ? 0x50 : 0x40;
                f32 panelX = (89.0f + base) + (f32) (i * 0x98) +
                             (f32) g_vsWizardJoinSlotX[wizard->optionCursor][i];

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x2b + wizard->playerOrder[i]], 1, (s32) panelX, 0x5a,
                                   (s32) ((f32) (s32) (0.8f * (f32) fixedWidth) + panelX), 0x8d);
            }
        }
    }

    /* GET READY item shop: 4 fully unrolled near-identical panels, one per
     * player slot (confirmed via disasm - NOT a compiled loop, each panel
     * is its own straight-line block, unlike the shared 17-item inner loop
     * each one contains). */
    if (wizard->playerPanelX[0].current < 640.0f && wizard->playerPanelX[0].current > -640.0f) {
        f32 base = wizard->playerPanelX[0].current;
        int i;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            int x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            int x = g_vsWizardIconPos[i].x + 0x20;
            int itemId = wizard->itemEnabled[i];
            int y = g_vsWizardIconPos[i].y - 4;

            if (itemId != 0) {
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) x)), y);
            }
        }
    }
    if (wizard->playerPanelX[1].current < 640.0f && wizard->playerPanelX[1].current > -640.0f) {
        f32 base = wizard->playerPanelX[1].current;
        int i;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            int x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x22], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            int x = g_vsWizardIconPos[i].x + 0x20;
            int itemId = wizard->itemEnabled[i];
            int y = g_vsWizardIconPos[i].y - 4;

            if (itemId != 0) {
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) x)), y);
            }
        }
    }
    if (wizard->playerPanelX[2].current < 640.0f && wizard->playerPanelX[2].current > -640.0f) {
        f32 base = wizard->playerPanelX[2].current;
        int i;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            int x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x23], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            int x = g_vsWizardIconPos[i].x + 0x20;
            int itemId = wizard->itemEnabled[i];
            int y = g_vsWizardIconPos[i].y - 4;

            if (itemId != 0) {
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) x)), y);
            }
        }
    }
    if (wizard->playerPanelX[3].current < 640.0f && wizard->playerPanelX[3].current > -640.0f) {
        f32 base = wizard->playerPanelX[3].current;
        int i;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (s32) (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (s32) (231.0f + base), 0x54);
        {
            int x = (s32) (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x24], 1, (s32) (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (s32) (221.0f + base), 0x1a4);

        for (i = 0; i < 0x11; i++) {
            int x = g_vsWizardIconPos[i].x + 0x20;
            int itemId = wizard->itemEnabled[i];
            int y = g_vsWizardIconPos[i].y - 4;

            if (itemId != 0) {
                DrawQuadOffsetXY(&g_vsSetupWizardRects[0x35 + itemId], 1,
                                  (s32) (12.0f + (base + (f32) x)), y);
            }
        }
    }

    BindSlotMessageTexture(6);

    /* Another loop retail keeps although its count is never used. */
    if (wizard->panelX[3].current < 640.0f && wizard->panelX[3].current > -640.0f) {
        int i;

        for (i = 0; i <= wizard->setupPlayer; i++) {
            if (i > wizard->optionCursor) {
                break;
            }
        }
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

/* Binds the texture of render slot `slotIndex`'s shape (its first
 * primitive's) - `slotIndex` here is always a literal small constant (4 or
 * 6) into g_actorTable's 640-entry array, real per-index meaning
 * not confirmed. */
static void BindSlotMessageTexture(s32 slotIndex) {
    Actor *slot = g_actorTable[slotIndex];
    u16 idx = slot->param2;
    ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

    BindTextTexture(shape->firstPrimitive.textureId);
}
