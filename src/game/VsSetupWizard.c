#include <dolphin/types.h>
#include "game/VsFrog.h"
#include "game/Character.h"
#include "game/BitArray.h"
#include "game/ApproachValue.h"
#include "game/VsSetupWizardState.h"
#include "game/Scene.h"
#include "game/Quads.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/Font.h"
#include "game/VsSetupWizard.h"
#include "game/FadeState.h"
#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/ShapeRecord.h"
#include "musyx/musyx.h"
#include "game/RandomAndFloatSplitUtils.h"
#include <string.h>
#include <dolphin/pad.h>
#include <dolphin/mtx.h>
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/SoundPlayback.h"
#include "game/LevelTransitionParams.h"
#include "game/AssetTables.h"
#include "game/DvdReadMode.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/SaveSlotState.h"
#include "game/AmbientSoundChannel.h"
#include "game/CameraMatrices.h"
#include "game/TexCacheEntries.h"
#include "game/SceneViewCameras.h"
#include "game/LayoutGlyphCells.h"
#include "game/AlignedMtx44.h"
#include "game/Color4f.h"
#include "game/TickApproachIntegratorWidget.h"
#include "game/MathConstants.h"
#include "game/main.h"
#include "game/PollPads.h"
#include "game/SfxIds.h"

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


static void BindSlotShapeTexture(s32 slotIndex);

/**
 * @note Address: 0x80081D48
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Snaps the scale of each of the player's 17 item icons to 1 if the item
 * is enabled, else 0.
 */
void ResetVsWizardItemScales(VsSetupWizard *wizard, s32 playerIndex) {
    s32 i;
    u32 row = playerIndex * 0x11;

    for (i = 0; i < 0x11; i++) {
        f32 value = wizard->itemEnabled[i] != 0 ? 1.0f : 0.0f;

        wizard->icons[row + i].scale.target = value;
        wizard->icons[row + i].scale.current = value;
    }
}

/**
 * @note Address: 0x800815F4
 * @note Size: 0x754
 * @note Match: 100%
 *
 * Init handler of GAME_STATE_VS_SETUP (13). Allocates and zeroes the
 * wizard (g_vsSetupState) and g_levelTransitionParams, loads the state's
 * scene and catalog, fades the message texture in, builds the unlocked
 * character (unlockedCharacters) and frog (unlockedFrogs) masks from the save
 * slot's Bottle Caps, lays out the three help-text panels, resets the
 * camera, sets every panel and icon tween to its start value (each icon
 * starts on its g_vsWizardIconPos slot), and starts the fade in from black.
 * The rotation matrix built early is never read.
 */
void InitVsSetupState(void) {
    Vec zero = {0.0f, 0.0f, 0.0f}; /* unused */
    SaveSlotData *saveSlot = g_currentSaveSlot;
    Scene *scene = g_scene;
    VsSetupWizard *w;
    AlignedMtx44 unusedMtx;
    VsWizardIcon *icon;
    s32 i;
    s32 saveFlags32;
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
        s32 iconId = slot->shapeIndex;
        ShapeRecord *shape = scene->shapeTable->entries[iconId].shape;
        s32 texIndex = shape->firstPrimitive.textureId;
        DrawItemList *msgSlot = GetTextureCacheSlot(g_renderState.texBindingCache, texIndex);
        u8 alpha;

        msgSlot->transparency = 0.1f;
        alpha = ((1.0f - msgSlot->transparency) * 255.0f);
        msgSlot->defaultChanColor.rgba.a = alpha;
        msgSlot->color0C.rgba.a = alpha;
        msgSlot->flags = (msgSlot->flags | DRAW_ITEM_LIST_FLAG_BLEND);
        msgSlot->items->alphaPreset = 3;
    }

    w->phase = VS_WIZARD_PHASE_RULESET;
    w->unlockedCharacters = (1 << CHARACTER_SCOOTER) | (1 << CHARACTER_PICWICK) | (1 << CHARACTER_SLUGGY) | (1 << CHARACTER_PAN_PAN_1);
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_PAN_PAN_2)) {
        w->unlockedCharacters |= 1 << CHARACTER_PAN_PAN_2;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_PRINCESS_TIPPI_1)) {
        w->unlockedCharacters |= 1 << CHARACTER_TIPPI_1;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_PRINCESS_TIPPI_2)) {
        w->unlockedCharacters |= 1 << CHARACTER_TIPPI_2;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_LUNK_1)) {
        w->unlockedCharacters |= 1 << CHARACTER_LUNK_1;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_LUNK_2)) {
        w->unlockedCharacters |= 1 << CHARACTER_LUNK_2;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_PAPPY)) {
        w->unlockedCharacters |= 1 << CHARACTER_PAPPY;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_PEPE_PAPPY_PAPOO)) {
        w->unlockedCharacters |= 1 << CHARACTER_PEPE_PAPPY_PAPOO;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_SIR_WADDLELOT_1)) {
        w->unlockedCharacters |= 1 << CHARACTER_WADDLELOT_1;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_SIR_WADDLELOT_2)) {
        w->unlockedCharacters |= 1 << CHARACTER_WADDLELOT_2;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_SPARKY_WHOOSH_1)) {
        w->unlockedCharacters |= 1 << CHARACTER_SPARKY_WHOOSH_1;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_SPARKY_WHOOSH_2)) {
        w->unlockedCharacters |= 1 << CHARACTER_SPARKY_WHOOSH_2;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_KOSMO_1)) {
        w->unlockedCharacters |= 1 << CHARACTER_KOSMO_1;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_KOSMO_2)) {
        w->unlockedCharacters |= 1 << CHARACTER_KOSMO_2;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_GUMBAH_GOO)) {
        w->unlockedCharacters |= 1 << CHARACTER_GUMBAH_GOO;
    }

    w->unlockedFrogs = 0xF;
    saveFlags32 = saveSlot->bottleCaps[0];
    if ((saveFlags32 & BIT_ARRAY_MASK(BOTTLE_CAP_PRINCESS_TIPPI_1)) || (saveFlags32 & BIT_ARRAY_MASK(BOTTLE_CAP_PRINCESS_TIPPI_2))) {
        w->unlockedFrogs |= 1 << VS_FROG_TIPPI;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_LUNK_1)) || (saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_LUNK_2))) {
        w->unlockedFrogs |= 1 << VS_FROG_LUNK;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_PAPPY)) || (saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_PEPE_PAPPY_PAPOO))) {
        w->unlockedFrogs |= 1 << VS_FROG_PAPPY;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_SIR_WADDLELOT_1)) || (saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_SIR_WADDLELOT_2))) {
        w->unlockedFrogs |= 1 << VS_FROG_WADDLELOT;
    }
    saveFlags33 = saveSlot->bottleCaps[1];
    if ((saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_SPARKY_WHOOSH_1)) || (saveFlags33 & BIT_ARRAY_MASK(BOTTLE_CAP_SPARKY_WHOOSH_2))) {
        w->unlockedFrogs |= 1 << VS_FROG_SPARKY_WHOOSH;
    }
    saveFlags32 = saveSlot->bottleCaps[0];
    if ((saveFlags32 & BIT_ARRAY_MASK(BOTTLE_CAP_KOSMO_1)) || (saveFlags32 & BIT_ARRAY_MASK(BOTTLE_CAP_KOSMO_2))) {
        w->unlockedFrogs |= 1 << VS_FROG_KOSMO;
    }
    if (BOTTLE_CAP_OWNED(saveSlot, BOTTLE_CAP_GUMBAH_GOO)) {
        w->unlockedFrogs |= 1 << VS_FROG_GUMBAH_GOO;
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

        view->status = SCENE_VIEW_IDLE;

        SetVec3(&view->camera.eye, 0.0f, 0.5f, -1.4f);
        view->camera.right.x = 1.0f;
        view->camera.up.x = view->camera.right.z = view->camera.right.y = 0.0f;
        view->camera.up.y = 1.0f;
        view->camera.forward.y = view->camera.forward.x = view->camera.up.z = 0.0f;
        view->camera.forward.z = 1.0f;
    }

    w->panelX[0].current = w->panelX[0].target = 640.0f;
    w->panelX[0].rate = 0.0f;
    w->panelX[0].threshold = 0.5f;
    w->panelX[1].current = w->panelX[1].target = 640.0f;
    w->panelX[1].rate = 0.0f;
    w->panelX[1].threshold = 0.5f;
    w->panelX[2].current = w->panelX[2].target = 640.0f;
    w->panelX[2].rate = 0.0f;
    w->panelX[2].threshold = 0.5f;
    w->panelX[3].current = w->panelX[3].target = 640.0f;
    w->panelX[3].rate = 0.0f;
    w->panelX[3].threshold = 0.5f;
    w->playerPanelX[0].current = w->playerPanelX[0].target = 640.0f;
    w->playerPanelX[0].rate = 0.0f;
    w->playerPanelX[0].threshold = 0.5f;
    w->playerPanelX[1].current = w->playerPanelX[1].target = 640.0f;
    w->playerPanelX[1].rate = 0.0f;
    w->playerPanelX[1].threshold = 0.5f;
    w->playerPanelX[2].current = w->playerPanelX[2].target = 640.0f;
    w->playerPanelX[2].rate = 0.0f;
    w->playerPanelX[2].threshold = 0.5f;
    w->playerPanelX[3].current = w->playerPanelX[3].target = 640.0f;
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
        f32 gx = g_vsWizardIconPos[i].x;

        icon->x.target = gx;
        icon->x.current = gx;
        icon->x.rate = 0.0f;
        icon->x.threshold = 1.0f;
        {
            f32 gy = g_vsWizardIconPos[i].y;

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
    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    if (g_prevGameStateIndex != 0xC) {
        SetAmbientSoundChannel(0, 0);
        UpdateAmbientSoundChannel();
        SetAmbientSoundChannel(0, 3);
    }

    g_frameTimeNeedsReset = 1;
}

/* The save slot being played. */
static inline SaveSlotData *CurrentSaveSlot(void) {
    SaveSlotData *slot = g_currentSaveSlot;

    return slot;
}

/**
 * @note Address: 0x8008150C
 * @note Size: 0xE8
 * @note Match: 100%
 *
 * Exit handler of GAME_STATE_VS_SETUP (13). Copies each player's stocked
 * items and frog into g_currentSaveSlot (stockedItems, partyFrogs); every
 * player writes the same slot, so the last player's values remain. Then
 * releases the wizard's catalog, resets the scene and frees the wizard.
 */
void ExitVsSetupState(void) {
    LevelTransitionPlayerRecord *players = g_levelTransitionParams.players;
    SaveSlotData *slot = CurrentSaveSlot();
    s32 i;

    for (i = 0; i < 4; i++) {
        slot->stockedItems[0] = players[i].stockedItems[0];
        slot->stockedItems[1] = players[i].stockedItems[1];
        slot->stockedItems[2] = players[i].stockedItems[2];
        slot->stockedItems[3] = players[i].stockedItems[3];
        slot->stockedItems[4] = players[i].stockedItems[4];
        slot->partyFrogs[0] = players[i].frogKind + 1;
        slot->partyFrogs[1] = 0;
        slot->partyFrogs[2] = 0;
    }

    ClearPadSlotFlags(1);
    ReleaseCatalogDisplay(g_scene, &g_vsSetupState->catalog);
    ResetScene(g_scene);
    FREE(g_vsSetupState);
}

/**
 * @note Address: 0x80081414
 * @note Size: 0xF8
 * @note Match: 100%
 *
 * Retargets the GET READY screen's cursor icon at the highlighted entry.
 * Only the two GET READY layouts move it: VS_WIZARD_SUB_PICK_LIST targets
 * `listCursor`'s column of a single row, VS_WIZARD_SUB_ITEM_GRID the column
 * and row of `gridCursor` in a 5-wide grid. Any other sub-state does
 * nothing.
 */
void UpdateVsWizardCursorWidgetPos(VsSetupWizard *wizard) {
    s32 state = wizard->subState;

    switch (state) {
    case VS_WIZARD_SUB_PICK_LIST:
        wizard->cursorIcon.x.target = (wizard->listCursor * 0x3D + 0x14A);
        wizard->cursorIcon.x.rate = 0.4f;
        wizard->cursorIcon.y.target = 170.0f;
        wizard->cursorIcon.y.rate = 0.4f;
        return;
    case VS_WIZARD_SUB_ITEM_GRID:
        wizard->cursorIcon.x.target = ((wizard->gridCursor % 5) * 0x69 + 0x82);
        wizard->cursorIcon.x.rate = 0.4f;
        wizard->cursorIcon.y.target = ((wizard->gridCursor / 5) * 0x28 + 0xFA);
        wizard->cursorIcon.y.rate = 0.4f;
        return;
    }
}

/**
 * @note Address: 0x80081290
 * @note Size: 0x184
 * @note Match: 100%
 *
 * Turns pad `slot`'s stick tilt into phantom d-pad bits (1 left, 2 right,
 * 4 down, 8 up), the same accumulate-past-a-threshold idiom as the hole
 * preview and Vs arena screens: per-slot X/Y accumulators at
 * `wizard+0x10`/`wizard+0x20` fire once when the stick first leaves the
 * dead zone and again every 200 units past +/-500.
 */
s32 StickToDpad(VsSetupWizard *wizard, s32 slot) {
    VsSetupWizard *w = wizard;
    PadSlot *pad = w->pads[slot];
    s32 input = 0;

    if (w == NULL) {
        return 0;
    }

    if (pad->prevStickX < -PAD_STICK_THRESHOLD) {
        if (w->stickXAccum[slot] == 0) {
            input |= 1;
        }
        w->stickXAccum[slot] += pad->prevStickX + PAD_STICK_THRESHOLD;
    } else if (pad->prevStickX > PAD_STICK_THRESHOLD) {
        if (w->stickXAccum[slot] == 0) {
            input |= 2;
        }
        w->stickXAccum[slot] += pad->prevStickX - PAD_STICK_THRESHOLD;
    } else {
        w->stickXAccum[slot] = 0;
    }

    if (pad->prevStickY < -PAD_STICK_THRESHOLD) {
        if (w->stickYAccum[slot] == 0) {
            input |= 4;
        }
        w->stickYAccum[slot] += pad->prevStickY + PAD_STICK_THRESHOLD;
    } else if (pad->prevStickY > PAD_STICK_THRESHOLD) {
        if (w->stickYAccum[slot] == 0) {
            input |= 8;
        }
        w->stickYAccum[slot] += pad->prevStickY - PAD_STICK_THRESHOLD;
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
 * @note Match: 100%
 *
 * Gives a COM player its items: 1, 2, 3, then two different random ones
 * from 4-17, never 15.
 */
void FillVsPickList(LevelTransitionPlayerRecord *player) {
    s32 first;
    s32 second;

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
 * @note Match: 100%
 *
 * Builds the Vs setup wizard's player order at `wizard+0x3C`: the index of
 * every pad slot (`wizard+0`, 4 PadSlot pointers) with a controller
 * plugged in (its raw PADStatus copy's `err`, at PadSlot+0x22, isn't
 * PAD_ERR_NO_CONTROLLER), then 4 for each unused entry.
 */
void BuildVsPlayerOrder(VsSetupWizard *wizard) {
    VsSetupWizard *w = wizard;
    s32 i;
    s32 count;

    for (i = count = 0; i < 4; i++) {
        if (w != NULL && w->pads[i]->err != PAD_ERR_NO_CONTROLLER) {
            w->playerOrder[count++] = i;
        }
    }
    for (; count < 4; count++) {
        w->playerOrder[count] = 4;
    }
}

static inline u8 GetOrderedPad(VsSetupWizard *wizard, int index) {
    return wizard->playerOrder[index];
}

/**
 * @note Address: 0x8007F544
 * @note Size: 0x1BAC
 * @note Match: 100%
 * @note The pick-removal loop reuses `i` (its own web, so a temporary the
 *       compiler can merge with the listCursor read), and pickedGridIcon is
 *       declared in that block: both set the colouring order retail has.
 *
 * The per-frame update of the VS mode setup wizard (GAME_STATE_VS_SETUP,
 * state 13): runs `catchUpFrames` catch-up ticks of the phase machine (`phase`: the
 * ruleset picker, ASSIGN PLAYERS, SELECT A CHARACTER AND FROG, a
 * transition tick, and GET READY's per-player item picking), then ticks
 * every icon and widget. It runs once when VS mode starts from the main
 * menu; UpdateVsArenaSetupState is the per-hole setup reached later through
 * the hole preview.
 *
 * GET READY (VS_WIZARD_PHASE_GET_READY): the active player moves a cursor over the item grid
 * (gridIcons, positions from g_vsWizardIconPos) and the pick list
 * (pickIcons); picking an item flies its icon into the next pick slot,
 * and removing a pick shifts the later ones down. When every player is
 * done their picks go to g_levelTransitionParams.players[].stockedItems.
 */
void UpdateVsSetupWizard(VsSetupWizard *wizard, s32 catchUpFrames) {
    s32 padTrig;
    f32 current;
    f32 x;
    f32 y;
    VsWizardIcon *pickIcons;
    VsWizardIcon *gridIcons;
    s32 pickedItem;
    s32 pickRowBase;
    s32 tickIndex;
    s32 tick;
    ApproachValue *iconTicker;
    ApproachValue *tween;
    int orderIndex;
    s32 rowIndex;
    s32 i;
    s32 scanIndex;
    s32 foundNext;
    u8 phase;
    u8 gridCursor;
    u8 optionCursor;
    u8 playerOrder;
    u8 slotCursor;
    u8 setupPlayer;
    u8 subState;
    u8 listCursor;
    u8 orderedPad;
    u8 pickCount;
    u8 pickerItem;
    u8 groupCandidate;
    u8 activePlayer;
    s32 padCursor;
    u8 exitReasonValue;
    VsWizardIcon *pickIcon;
    VsWizardIcon *gridIcon;
    s32 foundPlayer;
    VsWizardIcon *lastPickIcon;

    for (rowIndex = 0; rowIndex < catchUpFrames; rowIndex++) {
        PollPads(wizard->pads, rowIndex);
        phase = wizard->phase;
        if (phase == VS_WIZARD_PHASE_GET_READY) {
            playerOrder = GetOrderedPad(wizard, wizard->activePlayer);
            padTrig = wizard->pads[playerOrder]->trg;
            padTrig |= StickToDpad(wizard, playerOrder);
        } else if (phase == VS_WIZARD_PHASE_SELECT_CHARACTER && (orderedPad = GetOrderedPad(wizard, wizard->setupPlayer)) < 4U) {
            padTrig = wizard->pads[orderedPad]->trg;
            padTrig |= StickToDpad(wizard, orderedPad);
        } else {
            padTrig = wizard->pads[3]->trg | (wizard->pads[2]->trg | (wizard->pads[0]->trg | wizard->pads[1]->trg));
            for (padCursor = 0; padCursor < 4; padCursor++) {
                padTrig |= StickToDpad(wizard, padCursor);
            }
        }
        wizard->frameCount = (wizard->frameCount + 1);
        wizard->unused1A = (wizard->unused1A + 1);
        phase = wizard->phase;
        switch (phase) {
        case VS_WIZARD_PHASE_IDLE:
            break;
        case VS_WIZARD_PHASE_RULESET:
            BuildVsPlayerOrder(wizard);
            if (padTrig & PAD_BUTTON_B) {
                PlayUISound(SFX_MENU_CANCEL);
            } else if (padTrig & PAD_BUTTON_A) {
                if (wizard->scoringMode != 0) {
                    wizard->optionScale[wizard->optionCursor].target = 1.0f;
                    wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                    wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                    wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                    wizard->optionCursor = 1U;
                    wizard->optionScale[wizard->optionCursor].target = 1.25f;
                    wizard->optionScale[wizard->optionCursor].rate = 0.4f;
                    wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                    wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                    slotCursor = wizard->slotCursor;
                    if (slotCursor > wizard->optionCursor) {
                        wizard->slotScale[slotCursor].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = wizard->optionCursor;
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                    }
                    wizard->phase = VS_WIZARD_PHASE_ASSIGN_PLAYERS;
                    wizard->panelX[0].target = -640.0f;
                    wizard->panelX[0].rate = 0.3f;
                    wizard->panelX[2].target = 0.0f;
                    wizard->panelX[2].rate = 0.2f;
                } else {
                    wizard->phase = VS_WIZARD_PHASE_OPTIONS;
                    wizard->panelX[0].target = -640.0f;
                    wizard->panelX[0].rate = 0.3f;
                    wizard->panelX[1].target = 0.0f;
                    wizard->panelX[1].rate = 0.2f;
                }
                PlayUISound(SFX_MENU_SELECT);
            } else {
                if (padTrig & PAD_BUTTON_UP) {
                    if (wizard->scoringMode != 0) {
                        wizard->scoringMode = 0U;
                        wizard->scoringChoices[0].scale.target = 1.25f;
                        wizard->scoringChoices[0].scale.rate = 0.4f;
                        wizard->scoringChoices[0].alpha.target = 255.0f;
                        wizard->scoringChoices[0].alpha.rate = 0.2f;
                        wizard->scoringChoices[1].scale.target = 1.0f;
                        wizard->scoringChoices[1].scale.rate = 0.3f;
                        wizard->scoringChoices[1].alpha.target = 0.0f;
                        wizard->scoringChoices[1].alpha.rate = 0.3f;
                        PlayUISound(SFX_MENU_CURSOR);
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
                if (padTrig & PAD_BUTTON_DOWN) {
                    if (wizard->scoringMode == 0) {
                        wizard->scoringMode = 1U;
                        wizard->scoringChoices[1].scale.target = 1.25f;
                        wizard->scoringChoices[1].scale.rate = 0.4f;
                        wizard->scoringChoices[1].alpha.target = 255.0f;
                        wizard->scoringChoices[1].alpha.rate = 0.2f;
                        wizard->scoringChoices[0].scale.target = 1.0f;
                        wizard->scoringChoices[0].scale.rate = 0.3f;
                        wizard->scoringChoices[0].alpha.target = 0.0f;
                        wizard->scoringChoices[0].alpha.rate = 0.3f;
                        PlayUISound(SFX_MENU_CURSOR);
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
            }
            break;
        case VS_WIZARD_PHASE_OPTIONS:
            BuildVsPlayerOrder(wizard);
            if (padTrig & PAD_BUTTON_B) {
                wizard->phase = VS_WIZARD_PHASE_RULESET;
                wizard->panelX[1].target = 640.0f;
                wizard->panelX[1].rate = 0.3f;
                wizard->panelX[0].target = 0.0f;
                wizard->panelX[0].rate = 0.2f;
                PlayUISound(SFX_MENU_CANCEL);
            } else if (padTrig & PAD_BUTTON_A) {
                optionCursor = wizard->optionCursor;
                if (optionCursor == 0) {
                    f32 slideRate = 0.2f;
                    wizard->phase = VS_WIZARD_PHASE_SELECT_CHARACTER;
                    wizard->pickingFrog = 0U;
                    wizard->pickerValue = 0U;
                    wizard->setupPlayer = 0U;
                    wizard->panelX[1].target = -640.0f;
                    wizard->panelX[1].rate = slideRate;
                    wizard->panelX[3].target = 0.0f;
                    wizard->panelX[3].rate = slideRate;
                } else {
                    u8 previous = wizard->slotCursor;

                    if (previous > optionCursor) {
                        wizard->slotScale[previous].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = wizard->optionCursor;
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                    }
                    wizard->phase = VS_WIZARD_PHASE_ASSIGN_PLAYERS;
                    wizard->panelX[1].target = -640.0f;
                    wizard->panelX[1].rate = 0.2f;
                    wizard->panelX[2].target = 0.0f;
                    wizard->panelX[2].rate = 0.2f;
                }
                PlayUISound(SFX_MENU_SELECT);
            } else {
                if (padTrig & PAD_BUTTON_UP) {
                    optionCursor = wizard->optionCursor;
                    if (optionCursor != 0) {
                        wizard->optionScale[optionCursor].target = 1.0f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                        wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                        wizard->optionCursor = (wizard->optionCursor - 1);
                        wizard->optionScale[wizard->optionCursor].target = 1.25f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.4f;
                        wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                        slotCursor = wizard->slotCursor;
                        if (slotCursor > wizard->optionCursor) {
                            wizard->slotScale[slotCursor].target = 1.0f;
                            wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                            wizard->slotCursor = wizard->optionCursor;
                            wizard->slotScale[wizard->slotCursor].target = 1.25f;
                            wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                        }
                        PlayUISound(SFX_MENU_CURSOR);
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
                if (padTrig & PAD_BUTTON_DOWN) {
                    optionCursor = wizard->optionCursor;
                    if (optionCursor < 3U) {
                        wizard->optionScale[optionCursor].target = 1.0f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.3f;
                        wizard->optionAlpha[wizard->optionCursor].target = 128.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.3f;
                        wizard->optionCursor = (wizard->optionCursor + 1);
                        wizard->optionScale[wizard->optionCursor].target = 1.25f;
                        wizard->optionScale[wizard->optionCursor].rate = 0.4f;
                        wizard->optionAlpha[wizard->optionCursor].target = 255.0f;
                        wizard->optionAlpha[wizard->optionCursor].rate = 0.2f;
                        PlayUISound(SFX_MENU_CURSOR);
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
            }
            break;
        case VS_WIZARD_PHASE_ASSIGN_PLAYERS:
            for (i = 0; i < 4; i++) {
                u8 order = GetOrderedPad(wizard, i);

                if ((order != 4) && (wizard->pads[order]->err == PAD_ERR_NO_CONTROLLER)) {
                    wizard->playerOrder[i] = 4U;
                }
            }
            wizard->noHumanPlayer = 1U;
            optionCursor = wizard->optionCursor;
            for (i = 0; i <= optionCursor; i++) {
                if (GetOrderedPad(wizard, i) != 4) {
                    wizard->noHumanPlayer = 0U;
                    break;
                }
            }
            if (padTrig & PAD_BUTTON_B) {
                if (wizard->scoringMode != 0) {
                    wizard->phase = VS_WIZARD_PHASE_RULESET;
                    wizard->panelX[2].target = 640.0f;
                    wizard->panelX[2].rate = 0.3f;
                    wizard->panelX[0].target = 0.0f;
                    wizard->panelX[0].rate = 0.2f;
                } else {
                    wizard->phase = VS_WIZARD_PHASE_OPTIONS;
                    wizard->panelX[2].target = 640.0f;
                    wizard->panelX[2].rate = 0.3f;
                    wizard->panelX[1].target = 0.0f;
                    wizard->panelX[1].rate = 0.2f;
                }
                wizard->noHumanPlayer = 0U;
                PlayUISound(SFX_MENU_CANCEL);
            } else if (padTrig & PAD_BUTTON_A) {
                if (wizard->noHumanPlayer != 0) {
                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                } else {
                    wizard->phase = VS_WIZARD_PHASE_SELECT_CHARACTER;
                    wizard->pickingFrog = 0U;
                    wizard->pickerValue = 0U;
                    wizard->setupPlayer = 0U;
                    wizard->panelX[2].target = -640.0f;
                    wizard->panelX[2].rate = 0.2f;
                    wizard->panelX[3].target = 0.0f;
                    wizard->panelX[3].rate = 0.2f;
                    PlayUISound(SFX_MENU_SELECT);
                }
            } else {
                if (padTrig & PAD_BUTTON_UP) {
                    do {
                        wizard->playerOrder[wizard->slotCursor] = (GetOrderedPad(wizard, wizard->slotCursor) + 4) % 5;
                        playerOrder = GetOrderedPad(wizard, wizard->slotCursor);
                    } while (playerOrder != 4 && wizard->pads[playerOrder]->err == PAD_ERR_NO_CONTROLLER);
                    PlayUISound(SFX_MENU_CURSOR);
                    wizard->noHumanPlayer = 1U;
                    optionCursor = wizard->optionCursor;
                    for (i = 0; i <= optionCursor; i++) {
                        if (GetOrderedPad(wizard, i) != 4) {
                            wizard->noHumanPlayer = 0U;
                            break;
                        }
                    }
                }
                if (padTrig & PAD_BUTTON_DOWN) {
                    do {
                        wizard->playerOrder[wizard->slotCursor] = (GetOrderedPad(wizard, wizard->slotCursor) + 1) % 5;
                        playerOrder = GetOrderedPad(wizard, wizard->slotCursor);
                    } while (playerOrder != 4 && wizard->pads[playerOrder]->err == PAD_ERR_NO_CONTROLLER);
                    PlayUISound(SFX_MENU_CURSOR);
                    wizard->noHumanPlayer = 1U;
                    optionCursor = wizard->optionCursor;
                    for (i = 0; i <= optionCursor; i++) {
                        if (GetOrderedPad(wizard, i) != 4) {
                            wizard->noHumanPlayer = 0U;
                            break;
                        }
                    }
                }
                if (padTrig & PAD_BUTTON_LEFT) {
                    slotCursor = wizard->slotCursor;
                    if (slotCursor != 0) {
                        wizard->slotScale[slotCursor].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (wizard->slotCursor - 1);
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                        PlayUISound(SFX_MENU_CURSOR);
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
                if (padTrig & PAD_BUTTON_RIGHT) {
                    slotCursor = wizard->slotCursor;
                    if (slotCursor < wizard->optionCursor) {
                        wizard->slotScale[slotCursor].target = 1.0f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.3f;
                        wizard->slotCursor = (wizard->slotCursor + 1);
                        wizard->slotScale[wizard->slotCursor].target = 1.25f;
                        wizard->slotScale[wizard->slotCursor].rate = 0.4f;
                        PlayUISound(SFX_MENU_CURSOR);
                    } else {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    }
                }
            }
            break;
        case VS_WIZARD_PHASE_SELECT_CHARACTER:
            if (padTrig & PAD_BUTTON_B) {
                if (wizard->pickingFrog != 0) {
                    wizard->unlockedCharacters = (wizard->unlockedCharacters | (1 << wizard->character[wizard->setupPlayer]));
                    wizard->pickerValue = wizard->character[wizard->setupPlayer];
                    wizard->pickingFrog = 0U;
                } else {
                    setupPlayer = wizard->setupPlayer;
                    if (setupPlayer != 0) {
                        wizard->setupPlayer = (setupPlayer - 1);
                        wizard->unlockedFrogs = (wizard->unlockedFrogs | (1 << wizard->frogKind[wizard->setupPlayer]));
                        wizard->pickerValue = wizard->frogKind[wizard->setupPlayer];
                        wizard->pickingFrog = 1U;
                    } else if (wizard->optionCursor == 0) {
                        wizard->phase = VS_WIZARD_PHASE_OPTIONS;
                        wizard->panelX[3].target = 640.0f;
                        wizard->panelX[3].rate = 0.3f;
                        wizard->panelX[1].target = 0.0f;
                        wizard->panelX[1].rate = 0.2f;
                    } else {
                        wizard->phase = VS_WIZARD_PHASE_ASSIGN_PLAYERS;
                        wizard->panelX[3].target = 640.0f;
                        wizard->panelX[3].rate = 0.3f;
                        wizard->panelX[2].target = 0.0f;
                        wizard->panelX[2].rate = 0.2f;
                    }
                }
                PlayUISound(SFX_MENU_CANCEL);
            } else if (padTrig & PAD_BUTTON_A) {
                PlayUISound(SFX_MENU_DECIDE);
                if (wizard->pickingFrog != 0) {
                    wizard->unlockedFrogs = (wizard->unlockedFrogs & ~(1 << wizard->frogKind[wizard->setupPlayer]));
                    wizard->setupPlayer = (wizard->setupPlayer + 1);
                    setupPlayer = wizard->setupPlayer;
                    if (setupPlayer > wizard->optionCursor) {
                        wizard->phase = VS_WIZARD_PHASE_TRANSITION;
                        wizard->startDelay = 1.0f;
                    } else {
                        wizard->pickerValue = g_vsWizardNextCharacter[wizard->character[setupPlayer - 1]];
                        for (;;) {
                            pickerItem = wizard->pickerValue;
                            if (wizard->unlockedCharacters & (1 << pickerItem)) {
                                break;
                            }
                            wizard->pickerValue = ((pickerItem + 1) % 18);
                        }
                        wizard->character[wizard->setupPlayer] = pickerItem;
                        wizard->pickingFrog = 0U;
                    }
                } else {
                    wizard->unlockedCharacters = (wizard->unlockedCharacters & ~(1 << wizard->character[wizard->setupPlayer]));
                    wizard->pickerValue = g_vsWizardDefaultFrog[wizard->character[wizard->setupPlayer]];
                    for (;;) {
                        groupCandidate = wizard->pickerValue;
                        if (wizard->unlockedFrogs & (1 << groupCandidate)) {
                            break;
                        }
                        wizard->pickerValue = ((groupCandidate + 1) % 11);
                    }
                    wizard->frogKind[wizard->setupPlayer] = groupCandidate;
                    wizard->pickingFrog = 1U;
                }
            } else {
                if (padTrig & PAD_BUTTON_LEFT) {
                    PlayUISound(SFX_MENU_CURSOR);
                    if (wizard->pickingFrog != 0) {
                        do {
                            wizard->pickerValue = (wizard->pickerValue + 0xA) % 11;
                        } while (!(wizard->unlockedFrogs & (1 << wizard->pickerValue)));
                        wizard->frogKind[wizard->setupPlayer] = wizard->pickerValue;
                    } else {
                        do {
                            wizard->pickerValue = (wizard->pickerValue + 0x11) % 18;
                        } while (!(wizard->unlockedCharacters & (1 << wizard->pickerValue)));
                        wizard->character[wizard->setupPlayer] = wizard->pickerValue;
                    }
                }
                if (padTrig & PAD_BUTTON_RIGHT) {
                    PlayUISound(SFX_MENU_CURSOR);
                    if (wizard->pickingFrog != 0) {
                        do {
                            wizard->pickerValue = (wizard->pickerValue + 1) % 11;
                        } while (!(wizard->unlockedFrogs & (1 << wizard->pickerValue)));
                        wizard->frogKind[wizard->setupPlayer] = wizard->pickerValue;
                    } else {
                        do {
                            wizard->pickerValue = (wizard->pickerValue + 1) % 18;
                        } while (!(wizard->unlockedCharacters & (1 << wizard->pickerValue)));
                        wizard->character[wizard->setupPlayer] = wizard->pickerValue;
                    }
                }
            }
            break;
        case VS_WIZARD_PHASE_TRANSITION:
            wizard->startDelay = (wizard->startDelay - (1.0f / 30.0f));
            if (wizard->startDelay < 0.0f) {
                s32 nextActive;

                foundPlayer = 0;
                nextActive = 0;
                exitReasonValue = LEVEL_MODE_VS_STROKE_PLAY;
                if (wizard->scoringMode != 0) {
                    exitReasonValue = LEVEL_MODE_VS_MATCH_PLAY;
                }
                orderIndex = 0;
                g_levelTransitionParams.exitReason = exitReasonValue;
                g_levelTransitionParams.playerCount = wizard->setupPlayer;
                while (orderIndex < wizard->setupPlayer) {
                    if (GetOrderedPad(wizard, orderIndex) < 4U) {
                        if (foundPlayer == 0) {
                            nextActive = orderIndex;
                            foundPlayer = 1;
                        }
                    } else {
                        FillVsPickList(&g_levelTransitionParams.players[orderIndex]);
                    }
                    g_levelTransitionParams.players[orderIndex].id = wizard->character[orderIndex];
                    g_levelTransitionParams.players[orderIndex].frogKind = wizard->frogKind[orderIndex];
                    playerOrder = GetOrderedPad(wizard, orderIndex);
                    g_levelTransitionParams.players[orderIndex].padSlot = (playerOrder <= 3U) ? playerOrder : -1;
                    orderIndex += 1;
                }
                if (foundPlayer != 0) {
                    wizard->phase = VS_WIZARD_PHASE_GET_READY;
                    wizard->activePlayer = nextActive;
                    memcpy(wizard->itemEnabled, g_vsWizardItemCounts, sizeof(g_vsWizardItemCounts));
                    wizard->subState = VS_WIZARD_SUB_ITEM_GRID;
                    wizard->gridCursor = 0U;
                    wizard->listCursor = 0U;
                    wizard->pickCount = 0U;
                    ResetVsWizardItemScales(wizard, nextActive);
                    wizard->itemIcons[nextActive][0].scale.target = 1.5f;
                    wizard->itemIcons[nextActive][0].scale.current = 1.5f;
                    wizard->panelX[3].target = -640.0f;
                    wizard->panelX[3].rate = 0.3f;
                    wizard->playerPanelX[nextActive].target = 0.0f;
                    wizard->playerPanelX[nextActive].rate = 0.2f;
                    wizard->gridScale.target = 0.7f;
                    wizard->gridScale.current = 0.7f;
                    wizard->cursorIcon.scale.target = 1.0f;
                    wizard->cursorIcon.scale.current = 1.0f;
                    UpdateVsWizardCursorWidgetPos(wizard);
                } else {
                    wizard->phase = VS_WIZARD_PHASE_IDLE;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_PLANET_SELECT;
                }
            }
            break;
        case VS_WIZARD_PHASE_GET_READY:
            activePlayer = wizard->activePlayer;
            pickRowBase = activePlayer * 5;
            gridIcons = wizard->itemIcons[activePlayer];
            pickIcons = &wizard->icons[68 + pickRowBase];
            if (padTrig & PAD_BUTTON_START) {
                s32 nextActive;

                wizard->playerPanelX[activePlayer].target = -640.0f;
                wizard->playerPanelX[activePlayer].rate = 0.3f;
                scanIndex = activePlayer + 1;
                foundNext = 0;
                nextActive = 0;
                g_levelTransitionParams.players[activePlayer].stockedItems[0] = wizard->picks[activePlayer][0];
                g_levelTransitionParams.players[activePlayer].stockedItems[1] = wizard->picks[activePlayer][1];
                g_levelTransitionParams.players[activePlayer].stockedItems[2] = wizard->picks[activePlayer][2];
                g_levelTransitionParams.players[activePlayer].stockedItems[3] = wizard->picks[activePlayer][3];
                g_levelTransitionParams.players[activePlayer].stockedItems[4] = wizard->picks[activePlayer][4];
                setupPlayer = wizard->setupPlayer;
                for (; scanIndex < setupPlayer; scanIndex++) {
                    if ((GetOrderedPad(wizard, scanIndex) < 4U) && (foundNext == 0)) {
                        nextActive = scanIndex;
                        foundNext = 1;
                    }
                }
                if (foundNext != 0) {
                    wizard->phase = VS_WIZARD_PHASE_GET_READY;
                    wizard->activePlayer = nextActive;
                    memcpy(wizard->itemEnabled, g_vsWizardItemCounts, sizeof(g_vsWizardItemCounts));
                    wizard->subState = VS_WIZARD_SUB_ITEM_GRID;
                    wizard->gridCursor = 0U;
                    wizard->listCursor = 0U;
                    wizard->pickCount = 0U;
                    ResetVsWizardItemScales(wizard, nextActive);
                    wizard->itemIcons[nextActive][0].scale.target = 1.5f;
                    wizard->itemIcons[nextActive][0].scale.current = 1.5f;
                    wizard->playerPanelX[nextActive].target = 0.0f;
                    wizard->playerPanelX[nextActive].rate = 0.2f;
                    wizard->gridScale.target = 0.7f;
                    wizard->gridScale.current = 0.7f;
                    UpdateVsWizardCursorWidgetPos(wizard);
                } else {
                    wizard->phase = VS_WIZARD_PHASE_IDLE;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    g_nextGameStateIndex = GAME_STATE_PLANET_SELECT;
                }
                wizard->unused32 = 1;
                PlayUISound(SFX_MENU_DECIDE);
            } else {
                subState = wizard->subState;
                switch (subState) {
                case VS_WIZARD_SUB_PICK_LIST:
                    if (padTrig & PAD_BUTTON_A) {
                        VsWizardIcon *pickedGridIcon;

                        pickedItem = wizard->picks[activePlayer][wizard->listCursor] - 1;
                        lastPickIcon = &pickIcons[(wizard->pickCount - 1)];
                        pickedGridIcon = &gridIcons[pickedItem];
                        for (i = wizard->listCursor; i < wizard->pickCount - 1; i++) {
                            wizard->picks[wizard->activePlayer][i] = wizard->picks[wizard->activePlayer][i + 1];
                            wizard->pickMarkers[wizard->activePlayer][i] = wizard->pickMarkers[wizard->activePlayer][i + 1];
                            pickIcons[i].x.current = pickIcons[i].x.target = g_vsWizardIconPos[68 + i + 1].x;
                            pickIcons[i].y.current = pickIcons[i].y.target = g_vsWizardIconPos[68 + i + 1].y;
                            pickIcons[i].scale.current = pickIcons[i].scale.target = 1.0f;
                            pickIcons[i].x.target = g_vsWizardIconPos[68 + i].x;
                            pickIcons[i].x.rate = 0.4f;
                            pickIcons[i].y.target = g_vsWizardIconPos[68 + i].y;
                            pickIcons[i].y.rate = 0.4f;
                        }
                        wizard->picks[wizard->activePlayer][wizard->pickCount - 1] = 0;
                        if (wizard->itemEnabled[pickedItem] == 0) {
                            wizard->pickMarkers[wizard->activePlayer][wizard->pickCount - 1] = 0;
                            x = g_vsWizardIconPos[68 + wizard->listCursor].x;
                            pickedGridIcon->x.target = x;
                            pickedGridIcon->x.current = x;
                            y = g_vsWizardIconPos[68 + wizard->listCursor].y;
                            pickedGridIcon->y.target = y;
                            pickedGridIcon->y.current = y;
                            pickedGridIcon->scale.target = 1.0f;
                            pickedGridIcon->scale.current = 1.0f;
                            pickedGridIcon->x.target = g_vsWizardIconPos[pickedItem].x;
                            pickedGridIcon->x.rate = 0.4f;
                            pickedGridIcon->y.target = g_vsWizardIconPos[pickedItem].y;
                            pickedGridIcon->y.rate = 0.4f;
                        } else {
                            wizard->pickMarkers[wizard->activePlayer][wizard->pickCount - 1] = pickedItem + 1;
                            x = g_vsWizardIconPos[68 + wizard->listCursor].x;
                            lastPickIcon->x.target = x;
                            lastPickIcon->x.current = x;
                            y = g_vsWizardIconPos[68 + wizard->listCursor].y;
                            lastPickIcon->y.target = y;
                            lastPickIcon->y.current = y;
                            lastPickIcon->scale.target = 1.0f;
                            lastPickIcon->scale.current = 1.0f;
                            lastPickIcon->x.target = g_vsWizardIconPos[pickedItem].x;
                            lastPickIcon->x.rate = 0.4f;
                            lastPickIcon->y.target = g_vsWizardIconPos[pickedItem].y;
                            lastPickIcon->y.rate = 0.4f;
                        }
                        wizard->itemEnabled[pickedItem] += 1;
                        if (--wizard->pickCount == 0) {
                            wizard->subState = VS_WIZARD_SUB_ITEM_GRID;
                            if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                            }
                            UpdateVsWizardCursorWidgetPos(wizard);
                        } else {
                            if (wizard->listCursor >= wizard->pickCount) {
                                wizard->listCursor = wizard->pickCount - 1;
                                UpdateVsWizardCursorWidgetPos(wizard);
                            }
                        }
                        PlayUISound(SFX_MENU_SELECT);
                        wizard->unused32 = 1;
                    } else if (padTrig & PAD_BUTTON_UP) {
                        PlayUISound(SFX_MENU_NOT_ALLOWED);
                    } else if (padTrig & PAD_BUTTON_DOWN) {
                        wizard->subState = VS_WIZARD_SUB_ITEM_GRID;
                        if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                            gridIcons[wizard->gridCursor].scale.target = 1.5f;
                            gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                        }
                        PlayUISound(SFX_MENU_CHANGE);
                        UpdateVsWizardCursorWidgetPos(wizard);
                    } else {
                        if (padTrig & PAD_BUTTON_LEFT) {
                            listCursor = wizard->listCursor;
                            if (listCursor != 0) {
                                wizard->listCursor = (listCursor - 1);
                                PlayUISound(SFX_MENU_CHANGE);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(SFX_MENU_NOT_ALLOWED);
                            }
                        }
                        if (padTrig & PAD_BUTTON_RIGHT) {
                            listCursor = wizard->listCursor;
                            if ((s32) listCursor < (s32) (wizard->pickCount - 1)) {
                                wizard->listCursor = (listCursor + 1);
                                PlayUISound(SFX_MENU_CHANGE);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(SFX_MENU_NOT_ALLOWED);
                            }
                        }
                    }
                    break;
                case VS_WIZARD_SUB_ITEM_GRID:
                    if (padTrig & PAD_BUTTON_A) {
                        pickCount = wizard->pickCount;
                        if (pickCount < 5U) {
                            gridCursor = wizard->gridCursor;
                            if (wizard->itemEnabled[gridCursor] != 0) {
                                                                gridIcon = &gridIcons[gridCursor];
                                current = gridIcon->x.current;
                                pickIcon = &pickIcons[pickCount];
                                pickIcon->x.target = current;
                                pickIcon->x.current = current;
                                current = gridIcon->y.current;
                                pickIcon->y.target = current;
                                pickIcon->y.current = current;
                                current = gridIcon->scale.current;
                                pickIcon->scale.target = current;
                                pickIcon->scale.current = current;
                                pickIcon->x.target = g_vsWizardIconPos[68 + wizard->pickCount].x;
                                pickIcon->x.rate = 0.4f;
                                pickIcon->y.target = g_vsWizardIconPos[68 + wizard->pickCount].y;
                                pickIcon->y.rate = 0.4f;
                                pickIcon->scale.target = 1.0f;
                                pickIcon->scale.rate = 0.4f;
                                if (--wizard->itemEnabled[wizard->gridCursor] == 0) {
                                    gridIcon->scale.target = 0.0f;
                                    gridIcon->scale.current = 0.0f;
                                }
                                wizard->picks[wizard->activePlayer][wizard->pickCount] = wizard->gridCursor + 1;
                                wizard->pickMarkers[wizard->activePlayer][wizard->pickCount] = wizard->gridCursor + 1;
                                wizard->pickCount = (wizard->pickCount + 1);
                                wizard->unused32 = 1;
                                PlayUISound(SFX_MENU_SELECT);
                            }
                        }
                    } else {
                        if (padTrig & PAD_BUTTON_LEFT) {
                            gridCursor = wizard->gridCursor;
                            if (gridCursor != 0) {
                                if (0.0f != gridIcons[gridCursor].scale.target) {
                                    gridIcons[gridCursor].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (wizard->gridCursor - 1);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(SFX_MENU_CHANGE);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(SFX_MENU_NOT_ALLOWED);
                            }
                        }
                        if (padTrig & PAD_BUTTON_RIGHT) {
                            gridCursor = wizard->gridCursor;
                            if (gridCursor < 0x10U) {
                                if (0.0f != gridIcons[gridCursor].scale.target) {
                                    gridIcons[gridCursor].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (wizard->gridCursor + 1);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(SFX_MENU_CHANGE);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(SFX_MENU_NOT_ALLOWED);
                            }
                        }
                        if (padTrig & PAD_BUTTON_DOWN) {
                            gridCursor = wizard->gridCursor;
                            if (gridCursor < 0xCU) {
                                if (0.0f != gridIcons[gridCursor].scale.target) {
                                    gridIcons[gridCursor].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (wizard->gridCursor + 5);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(SFX_MENU_CHANGE);
                                UpdateVsWizardCursorWidgetPos(wizard);
                            } else {
                                PlayUISound(SFX_MENU_NOT_ALLOWED);
                            }
                        }
                        if (padTrig & PAD_BUTTON_UP) {
                            gridCursor = wizard->gridCursor;
                            if (gridCursor < 5U) {
                                if (wizard->picks[wizard->activePlayer][0] != 0) {
                                    if (0.0f != gridIcons[gridCursor].scale.target) {
                                        gridIcons[gridCursor].scale.target = 1.0f;
                                        gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                    }
                                    wizard->subState = VS_WIZARD_SUB_PICK_LIST;
                                    wizard->listCursor = (wizard->pickCount - 1);
                                    PlayUISound(SFX_MENU_CHANGE);
                                    UpdateVsWizardCursorWidgetPos(wizard);
                                } else {
                                    PlayUISound(SFX_MENU_NOT_ALLOWED);
                                }
                            } else {
                                if (0.0f != gridIcons[gridCursor].scale.target) {
                                    gridIcons[gridCursor].scale.target = 1.0f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.4f;
                                }
                                wizard->gridCursor = (wizard->gridCursor - 5);
                                if (0.0f != gridIcons[wizard->gridCursor].scale.target) {
                                    gridIcons[wizard->gridCursor].scale.target = 1.5f;
                                    gridIcons[wizard->gridCursor].scale.rate = 0.6f;
                                }
                                PlayUISound(SFX_MENU_CHANGE);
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
        tick = 0;
        tween = wizard->tweens;
        do {
            TickApproachIntegratorWidget(tween);
            tick += 1;
            tween += 1;
        } while (tick < 0x19);
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
    }
}

/**
 * @note Match: not in retail (the linker strips it)
 *
 * Artificial: never called, kept for the constant layout.
 */
static f32 PoolCursorY(void) { return 170.0f; }

/* The item track's slot centre for a row `offset` along it. */
static inline f32 VsTrackCenter(f32 offset) {
    return 178.0f + offset;
}

/**
 * @note Address: 0x8007E94C
 * @note Size: 0xBF8
 * @note Match: 100%
 *
 * Draws the player-order page of the Vs setup wizard, slid by
 * panelX[2]: an optional frame (while noHumanPlayer is set), the title, then
 * for each joined player (0..optionCursor) its number and, except for the
 * selected one (slotCursor), its slot frame and character icon scaled by
 * slotScale[]. The selected player's frame and icon are drawn last, with
 * the two cursor arrows. The three cases (two, three, four players) differ
 * only in where the row starts.
 */
void DrawVsSetupWizardItemTrackPanel(VsSetupWizard *wizard) {
    f32 progress = wizard->panelX[2].current;
    s32 i;

    if (wizard->noHumanPlayer != 0) {
        int x0 = (128.0f + progress);
        int x1 = (512.0f + progress);
        s32 x2;
        s32 x3;

        DrawQuadAtCorners(&g_vsSetupWizardRects[6], 1, x0, 0x164, x1, 0x1A4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[7], 1, x0, 0x144, x1, 0x164);
        x2 = (544.0f + progress);
        DrawQuadAtCorners(&g_vsSetupWizardRects[8], 1, x1, 0x144, x2, 0x164);
        DrawQuadAtCorners(&g_vsSetupWizardRects[9], 1, x1, 0x164, x2, 0x1A4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xA], 1, x1, 0x1A4, x2, 0x1C4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xB], 1, x0, 0x1A4, x1, 0x1C4);
        x3 = (96.0f + progress);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xC], 1, x3, 0x1A4, x0, 0x1C4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xD], 1, x3, 0x164, x0, 0x1A4);
        DrawQuadAtCorners(&g_vsSetupWizardRects[0xE], 1, x3, 0x144, x0, 0x164);
    }

    DrawQuadOffsetXY(&g_vsSetupWizardRects[0x20], 1, (120.0f + progress), 0x46);

    switch (wizard->optionCursor) {
    case 1:
        for (i = 0; i <= wizard->optionCursor; i++) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21 + i], 1, (243.0f + (progress + (i * 0x60))), 0xA1);
            if (i != wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 dy = 40.0f * spread;
                f32 center = 274.0f + (progress + (i * 0x60));
                f32 dx = 48.0f * spread;

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dy = 40.0f * spread;
                dx = 48.0f * spread;
                DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + GetOrderedPad(wizard, i)], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            }
        }
        {
            s32 sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dy = 40.0f * spread;
            f32 selProgress = progress + (sel * 0x60);
            f32 center = 274.0f + selProgress;
            f32 dx = 48.0f * spread;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dy = 40.0f * spread;
            dx = 48.0f * spread;
            DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + GetOrderedPad(wizard, sel)], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x26], 1, (250.0f + (progress + (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x27], 1, (250.0f + (progress + (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    case 2:
        for (i = 0; i <= wizard->optionCursor; i++) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21 + i], 1, (195.0f + (progress + (i * 0x60))), 0xA1);
            if (i != wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 dy = 40.0f * spread;
                f32 center = 226.0f + (progress + (i * 0x60));
                f32 dx = 48.0f * spread;

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dy = 40.0f * spread;
                dx = 48.0f * spread;
                DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + GetOrderedPad(wizard, i)], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            }
        }
        {
            s32 sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dy = 40.0f * spread;
            f32 selProgress = progress + (sel * 0x60);
            f32 center = 226.0f + selProgress;
            f32 dx = 48.0f * spread;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dy = 40.0f * spread;
            dx = 48.0f * spread;
            DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + GetOrderedPad(wizard, sel)], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x26], 1, (202.0f + (progress + (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x27], 1, (202.0f + (progress + (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    default:
        for (i = 0; i <= wizard->optionCursor; i++) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21 + i], 1, (147.0f + (progress + (i * 0x60))), 0xA1);
            if (i != wizard->slotCursor) {
                f32 spread = wizard->slotScale[i].current;
                f32 dy = 40.0f * spread;
                f32 center = VsTrackCenter(progress + (i * 0x60));
                f32 dx = 48.0f * spread;

                DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
                spread = wizard->slotScale[i].current;
                dy = 40.0f * spread;
                dx = 48.0f * spread;
                DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + GetOrderedPad(wizard, i)], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            }
        }
        {
            s32 sel = wizard->slotCursor;
            f32 spread = wizard->slotScale[sel].current;
            f32 dy = 40.0f * spread;
            f32 selProgress = progress + (sel * 0x60);
            f32 center = VsTrackCenter(selProgress);
            f32 dx = 48.0f * spread;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x25], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            spread = wizard->slotScale[sel].current;
            dy = 40.0f * spread;
            dx = 48.0f * spread;
            DrawQuadAtCorners(&g_vsSetupWizardRects[0x1B + GetOrderedPad(wizard, sel)], 1, (center - dx), (266.0f - dy), (dx + center), (266.0f + dy));
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x26], 1, (154.0f + (progress + (wizard->slotCursor * 0x60))), 0xC8);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x27], 1, (154.0f + (progress + (wizard->slotCursor * 0x60))), 0x12D);
        }
        return;
    }
}

/* The 9x6 tiled background grid, phase-scrolled by the frame count. */
static inline void DrawVsSetupWizardBackdrop(VsSetupWizard *wizard) {
    s32 row, col;

    for (col = 0; col < 9; col++) {
        for (row = 0; row < 6; row++) {
            s32 scroll = wizard->frameCount;

            DrawQuadAtCorners(&g_vsSetupWizardRects[0], 1,
                               (scroll & 0x7f) + ((row - 1) << 7), (col << 6) - (scroll & 0x3f),
                               (scroll & 0x7f) + (row << 7), ((col + 1) << 6) - (scroll & 0x3f));
        }
    }
}

/* Loops that compute nothing: `counter` is read before it is ever written. */
static inline void RunVsSetupWizardIdleLoops(void) {
    s32 counter;
    s32 n;
    s32 i2;

    for (n = 0; n < 4; n++) {
        for (i2 = 0; i2 < (counter >> 1); i2++) {
            counter = (n + 1) * 2;
        }
    }
}

/* ASSIGN PLAYERS page: one join icon, row strip and pad badge per player. */
static inline void DrawVsSetupWizardJoinSlots(VsSetupWizard *wizard, f32 base) {
    s32 i;

    for (i = 0; i < wizard->optionCursor + 1; i++) {
        f32 panelY;

        switch (i) {
        case 0:
            panelY = 34.0f + base;
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21], 1,
                              (panelY + g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
            break;
        case 1:
            panelY = 186.0f + base;
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x22], 1,
                              (panelY + g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
            break;
        case 2:
            panelY = 338.0f + base;
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x23], 1,
                              (panelY + g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
            break;
        default:
            panelY = 490.0f + base;
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x24], 1,
                              (panelY + g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x67);
            break;
        }

        {
            f32 rowY = (22.0f + base) + (i * 0x98);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x29], 1,
                              (rowY + g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x9d);
            rowY = (17.0f + base) + (i * 0x98);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x2a], 1,
                              (rowY + g_vsWizardJoinSlotX[wizard->optionCursor][i]), 0x98);
        }

        {
            s32 order = wizard->playerOrder[i];
            s32 fixedWidth = (order > 3) ? 0x50 : 0x40;
            f32 panelX = (89.0f + base) + (i * 0x98) +
                         g_vsWizardJoinSlotX[wizard->optionCursor][i];

            DrawQuadAtCorners(&g_vsSetupWizardRects[0x2b + order], 1, panelX, 0x5a,
                               ((s32) (0.8f * fixedWidth) + panelX), 0x8d);
        }
    }
}

/* One item-pick panel's 17 enabled-item icons. */
static inline void DrawVsSetupWizardItemIcons(VsSetupWizard *wizard, f32 base) {
    s32 i;

    for (i = 0; i < 0x11; i++) {
        s32 x = g_vsWizardIconPos[i].x + 0x20;
        s32 itemId = wizard->itemEnabled[i];
        s32 y = g_vsWizardIconPos[i].y - 4;

        if (itemId != 0) {
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x35 + itemId], 1,
                              (12.0f + (base + x)), y);
        }
    }
}

/* The ruleset page's four option toggles, each scaled by its ApproachValue. */
static inline void DrawVsSetupWizardOptionToggles(VsSetupWizard *wizard, f32 base) {
    s32 i;

    for (i = 0; i < 4; i++) {
        int y = 0x94 + i * 0x50;
        f32 scale = wizard->optionScale[i].current;
        s32 dy = (24.0f * scale);
        s32 dx = (20.0f * scale);

        DrawQuadAtCorners(&g_vsSetupWizardRects[0x16 + i], 1, ((83.0f + base) - dx), y - dy,
                           ((83.0f + base) + dx), dy + y);
    }
}

/**
 * @note Address: 0x8007D718
 * @note Size: 0x1234
 * @note Match: 100%
 *
 * Draws the Vs setup wizard. Each panel is drawn only while its slide-in
 * position (`panelX[]`, `playerPanelX[]`) is on screen, within
 * [-640, 640]: the scrolling 9x6 tiled background, the scoring-rule page,
 * the hole-count page, the item track page (DrawVsSetupWizardItemTrackPanel),
 * the player-order page, and one item-pick panel per player (written out
 * four times, not looped over). Ends with the screen fade
 * overlays.
 */
void DrawVsSetupWizard(VsSetupWizard *wizard) {

    ResetRenderState();
    SetScreenRenderState();
    BindSlotShapeTexture(4);

    DrawVsSetupWizardBackdrop(wizard);

    /* "VS SETTINGS" ruleset picker: hole-count choice (4-way). */
    if (wizard->panelX[0].current < 640.0f && wizard->panelX[0].current > -640.0f) {
        f32 base = wizard->panelX[0].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[1], 1, (159.0f + base), 0x45);
        {
            s32 dx = (24.0f * wizard->scoringChoices[0].scale.current);
            f32 dy = 214.0f + base;

            DrawQuadAtCorners(&g_vsSetupWizardRects[2], 1, dy, 0xb9 - dx,
                               (dy + (s32) (184.0f * wizard->scoringChoices[0].scale.current)), dx + 0xb9);
        }
        {
            s32 dx = (24.0f * wizard->scoringChoices[1].scale.current);
            f32 dy = 215.0f + base;

            DrawQuadAtCorners(&g_vsSetupWizardRects[3], 1, dy, 0xfc - dx,
                               (dy + (s32) (216.0f * wizard->scoringChoices[1].scale.current)), dx + 0xfc);
        }
        {
            s32 dxA = (24.0f * wizard->scoringChoices[0].scale.current);
            f32 dy = 217.0f + base;
            s32 dxB;
            s32 x = dy;

            DrawQuadAtCorners(&g_vsSetupWizardRects[4], 1, x, 0xb5 - dxA,
                               (dy + (s32) (176.0f * wizard->scoringChoices[0].scale.current)), dxA + 0xb5);
            dxB = (24.0f * wizard->scoringChoices[1].scale.current);
            DrawQuadAtCorners(&g_vsSetupWizardRects[5], 1, x, 0xf7 - dxB,
                               (dy + (s32) (208.0f * wizard->scoringChoices[1].scale.current)), dxB + 0xf7);
        }
        {
            int left;
            int right;
            s32 mid;
            s32 mid2;

            left = (128.0f + base);
            right = (512.0f + base);
            DrawQuadAtCorners(&g_vsSetupWizardRects[6], 1, left, 0x150, right, 0x190);
            DrawQuadAtCorners(&g_vsSetupWizardRects[7], 1, left, 0x130, right, 0x150);
            mid = (544.0f + base);
            DrawQuadAtCorners(&g_vsSetupWizardRects[8], 1, right, 0x130, mid, 0x150);
            DrawQuadAtCorners(&g_vsSetupWizardRects[9], 1, right, 0x150, mid, 0x190);
            DrawQuadAtCorners(&g_vsSetupWizardRects[10], 1, right, 0x190, mid, 0x1b0);
            DrawQuadAtCorners(&g_vsSetupWizardRects[11], 1, left, 0x190, right, 0x1b0);
            mid2 = (96.0f + base);
            DrawQuadAtCorners(&g_vsSetupWizardRects[12], 1, mid2, 0x190, left, 0x1b0);
            DrawQuadAtCorners(&g_vsSetupWizardRects[13], 1, mid2, 0x150, left, 0x190);
            DrawQuadAtCorners(&g_vsSetupWizardRects[14], 1, mid2, 0x130, left, 0x150);
        }
    }

    /* "VS SETTINGS" ruleset picker page 2. */
    if (wizard->panelX[1].current < 640.0f && wizard->panelX[1].current > -640.0f) {
        f32 base = wizard->panelX[1].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x11], 1, (231.0f + base), 0x1d);
        DrawQuadAtCorners(&g_vsSetupWizardRects[2], 1, (65.0f + base), 0x11, (156.0f + (65.0f + base)), 0x39);
        DrawQuadAtCorners(&g_vsSetupWizardRects[4], 1, (65.0f + base), 0x11, (149.0f + (65.0f + base)), 0x39);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x12], 1, (104.0f + base), 0x86);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x13], 1, (104.0f + base), 0xd6);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x14], 1, (104.0f + base), 0x126);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x15], 1, (104.0f + base), 0x176);

        DrawVsSetupWizardOptionToggles(wizard, base);

        RunVsSetupWizardIdleLoops();
    }

    /* Deferred entirely to the sibling draw function. */
    if (wizard->panelX[2].current < 640.0f && wizard->panelX[2].current > -640.0f) {
        DrawVsSetupWizardItemTrackPanel(wizard);
    }

    /* ASSIGN PLAYERS: 4 per-player join icons. */
    if (wizard->panelX[3].current < 640.0f && wizard->panelX[3].current > -640.0f) {
        f32 base = wizard->panelX[3].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x28], 1, (75.0f + base), 0x29);
        DrawVsSetupWizardJoinSlots(wizard, base);
    }

    /* GET READY item shop: 4 fully unrolled near-identical panels, one per
     * player slot. */
    if (wizard->playerPanelX[0].current < 640.0f && wizard->playerPanelX[0].current > -640.0f) {
        f32 base = wizard->playerPanelX[0].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (231.0f + base), 0x54);
        {
            s32 x = (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x21], 1, (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (221.0f + base), 0x1a4);

        DrawVsSetupWizardItemIcons(wizard, base);
    }
    if (wizard->playerPanelX[1].current < 640.0f && wizard->playerPanelX[1].current > -640.0f) {
        f32 base = wizard->playerPanelX[1].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (231.0f + base), 0x54);
        {
            s32 x = (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x22], 1, (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (221.0f + base), 0x1a4);

        DrawVsSetupWizardItemIcons(wizard, base);
    }
    if (wizard->playerPanelX[2].current < 640.0f && wizard->playerPanelX[2].current > -640.0f) {
        f32 base = wizard->playerPanelX[2].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (231.0f + base), 0x54);
        {
            s32 x = (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x23], 1, (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (221.0f + base), 0x1a4);

        DrawVsSetupWizardItemIcons(wizard, base);
    }
    if (wizard->playerPanelX[3].current < 640.0f && wizard->playerPanelX[3].current > -640.0f) {
        f32 base = wizard->playerPanelX[3].current;

        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x30], 1, (267.0f + base), 0x31);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x31], 1, (231.0f + base), 0x54);
        {
            s32 x = (29.0f + base);

            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x32], 1, x, 0xad);
            DrawQuadOffsetXY(&g_vsSetupWizardRects[0x33], 1, x, 0x17f);
        }
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x24], 1, (154.0f + base), 0x30);
        DrawQuadOffsetXY(&g_vsSetupWizardRects[0x34], 1, (221.0f + base), 0x1a4);

        DrawVsSetupWizardItemIcons(wizard, base);
    }

    BindSlotShapeTexture(6);

    /* Another loop whose count is never used. */
    if (wizard->panelX[3].current < 640.0f && wizard->panelX[3].current > -640.0f) {
        s32 i;
        s32 limit = wizard->setupPlayer;

        for (i = 0; i <= limit; i++) {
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
 * 6) into g_actorTable's 640-entry array; what those slots hold is
 * unknown. */
static void BindSlotShapeTexture(s32 slotIndex) {
    Actor *slot = g_actorTable[slotIndex];
    u16 idx = slot->shapeIndex;
    ShapeRecord *shape = g_scene->shapeTable->entries[idx].shape;

    BindTexture(shape->firstPrimitive.textureId);
}

/**
 * @note Address: 0x8007D6CC
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Per-frame update for GAME_STATE_VS_SETUP (state 13, loads vsset.db),
 * entered through RequestVsSetupTransition (script op 369) when "VS Mode"
 * is confirmed on the SELECT MODE screen. Like UpdatePicwickState and
 * UpdateBottleCapState: steps the wizard (UpdateVsSetupWizard: the "VS
 * SETTINGS" ruleset picker, Assign Players, Character+Frog select and the
 * Get Ready item shop, one continuous wizard), then draws it
 * (DrawVsSetupWizard) unless frame updates are suspended. Each of the
 * wizard's screen panels is gated by its own slide-in position, so several
 * panels can be moving at once during a transition.
 */
void UpdateVsSetupState(s32 elapsedFrames) {
    VsSetupWizard *w = g_vsSetupState;

    UpdateVsSetupWizard(g_vsSetupState, elapsedFrames);
    if (g_frameUpdateSuspended == 0) {
        DrawVsSetupWizard(w);
    }
}
