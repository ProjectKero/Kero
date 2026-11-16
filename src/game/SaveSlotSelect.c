/* The save slot select screen and its memory card UI: the confirm popup, the
 * text drawers, the slot picker's phase handlers and its init/update/exit. */
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <string.h>
#include <stdio.h>
#include <dolphin/card.h>

#include "game/ByteSwap.h"
#include "game/TextureCatalog.h"
#include "game/SaveSlotSelect.h"
#include "game/PadTriggerPopup.h"
#include "game/GameSettings.h"
#include "game/ResourceSlotTable.h"
#include "game/TexBindingCache.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/Quads.h"
#include "game/FontAtlas.h"
#include "game/TexCacheEntries.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/SaveSlotState.h"
#include "game/SaveSlotSelectState.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/LocalizedText.h"
#include "game/CardWorker.h"
#include "game/SaveScreen.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "zlib/crc32.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/Color4f.h"
#include "game/SoundPlayback.h"
#include "game/AssetTables.h"
#include "game/Scene.h"
#include "game/StreamBuffer.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/FadeState.h"
#include "game/HelpPopup.h"
#include "game/LoadLevelThread.h"
#include "game/Movie.h"
#include "game/MathConstants.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/pad.h>
#include "game/DrawItemList.h"
#include "musyx/musyx.h"
#include "game/ScaleFloatUvRect.h"
#include "game/VertexFormats.h"
#include "game/SfxIds.h"
#include <dolphin/gx/GXStruct.h>
#include "game/TextLinePair.h"
#include "game/PortHooks.h"

/* The save slot picker's (GAME_STATE_SAVE_SLOT_SELECT's and
 * GAME_STATE_SAVE_SLOT_DELETE's) phase: an index into
 * g_saveSlotSelectPhaseHandlers. Each tick UpdateSaveSlotSelectState calls
 * the current phase's handler and moves to the phase it returns (-1 stays).
 * Stored as a u8 (SaveSlotSelectState.phase/.prevPhase). The save screen
 * (SaveScreen.c) uses the same state struct with its own phase table. */
typedef enum SaveSlotSelectPhase {
    SAVE_SLOT_SELECT_PHASE_INIT = 0,                /* SaveSlotPhaseInit: resets the picker and unmounts the card */
    SAVE_SLOT_SELECT_PHASE_PROBE_CARD = 1,          /* SaveSlotPhaseProbeCard: waits for a card to show up in slot A */
    SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW = 2, /* SaveSlotPhaseExit: fade out, then GAME_STATE_HOLE_PREVIEW */
    SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END = 3,   /* SaveSlotPhaseExit: fade out, then back to GAME_STATE_FRONT_END */
    SAVE_SLOT_SELECT_PHASE_MOUNT_CARD = 4,          /* SaveSlotPhaseMountCard */
    SAVE_SLOT_SELECT_PHASE_SCAN_CARD = 5,           /* SaveSlotPhaseScanCard: lists the card's files */
    SAVE_SLOT_SELECT_PHASE_READ_SAVE_FILE = 6,      /* SaveSlotPhaseReadSaveFile: loads "RibbitKing" into g_saveDataBuffer */
    SAVE_SLOT_SELECT_PHASE_PICK_SLOT = 7,           /* SaveSlotPhasePickSlot: the slot picker itself */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_DELETE_FILE = 8, /* SaveSlotPhaseConfirmDeleteFile: offers to delete a broken save file */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT = 9,      /* SaveSlotPhaseConfirmFormat: offers to format an unreadable card */
    SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON = 10,    /* SaveSlotPhaseWaitForButton: shows an error until A or B */
    SAVE_SLOT_SELECT_PHASE_HOLD_11 = 11,            /* SaveSlotPhaseHold11: always stays; nothing goes here */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE = 12,      /* SaveSlotPhaseConfirmErase: "Erase Ribbit King save data?" (delete mode) */
    SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE = 13,    /* SaveSlotPhaseWriteSaveFile */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_SAVE = 14,       /* SaveSlotPhaseConfirmSave: "Do you want to save your game data...?" */
    SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE = 15,   /* SaveSlotPhaseConfirmContinue: "you won't be able to save" - start anyway? */
    SAVE_SLOT_SELECT_PHASE_HOLD_16 = 16,            /* SaveSlotPhaseHold16: always stays; nothing goes here */
    SAVE_SLOT_SELECT_PHASE_HOLD_17 = 17             /* SaveSlotPhaseHold17: always stays; nothing goes here */
} SaveSlotSelectPhase;

/* One save slot select phase: returns the next phase, or -1 to stay. */
typedef s32 (*SaveSlotSelectPhaseHandler)(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

/* Opens the Memory Card Manager's two-item confirmation popup (g_confirmPrompts's
 * line pair for the current language) at (`x`, `y`), with item `selected`
 * (0 or 1) highlighted. The popup is already fully open and stays open once
 * answered; MemoryCardConfirmPopupCallback draws it. OpenMemoryCardConfirmPopupAt
 * is its out-of-line copy. */
static inline PadTriggerPopupRecord *OpenMemoryCardConfirmPopup(s32 x, s32 y, s32 selected) {
    s32 language = g_gameSettings.language;
    PadTriggerPopupRecord *popup = AllocPadTriggerPopupRecord();

    if (popup != NULL) {
        AddPadTriggerPopupItem(popup, 0, g_confirmPrompts[language].line0, selected == 0 ? PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED : 0);
        AddPadTriggerPopupItem(popup, 1, g_confirmPrompts[language].line1, selected == 1 ? PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED : 0);
        SetPadTriggerPopupPos(popup, x, y, 1);
        SetPadTriggerPopupSlidePos(popup, x, y, 1);
        popup->flags = popup->flags & ~0x4005;
        InitPadTriggerPopupRecord(popup, MemoryCardConfirmPopupCallback, 0x10, 0);
        popup->openness = 1.0f;
    }
    return popup;
}

SaveDataBuffer g_saveDataBuffer;

SaveSlotSelectState *g_saveSlotSelectState;

/* The save picker's fades: in from black (InitSaveSlotSelectState) and out
 * to black (SaveSlotPhaseExit). */
const Color4f kSaveSlotSelectFadeInColorStart = {0.0f, 0.0f, 0.0f, 1.0f};
const Color4f kSaveSlotSelectFadeInColorEnd = {0.0f, 0.0f, 0.0f, 0.0f};
const Color4f kSaveSlotSelectFadeOutColorStart = {0.0f, 0.0f, 0.0f, 0.0f};
const Color4f kSaveSlotSelectFadeOutColorEnd = {0.0f, 0.0f, 0.0f, 1.0f};

/* The phase handlers in SaveSlotSelectPhase order, indexed by
 * SaveSlotSelectState.phase (UpdateSaveSlotSelectState). */
static SaveSlotSelectPhaseHandler g_saveSlotSelectPhaseHandlers[18] = {
    SaveSlotPhaseInit,
    SaveSlotPhaseProbeCard,
    SaveSlotPhaseExit,
    SaveSlotPhaseExit,
    SaveSlotPhaseMountCard,
    SaveSlotPhaseScanCard,
    SaveSlotPhaseReadSaveFile,
    SaveSlotPhasePickSlot,
    SaveSlotPhaseConfirmDeleteFile,
    SaveSlotPhaseConfirmFormat,
    SaveSlotPhaseWaitForButton,
    SaveSlotPhaseHold11,
    SaveSlotPhaseConfirmErase,
    SaveSlotPhaseWriteSaveFile,
    SaveSlotPhaseConfirmSave,
    SaveSlotPhaseConfirmContinue,
    SaveSlotPhaseHold16,
    SaveSlotPhaseHold17,
};

/* The save slot frames and the backdrop drawn behind each. */
static struct {
    FloatUvRect boxes[4][2]; /* each slot's frame, and a rect placed relative to it */
    FloatUvRect backdrop;    /* drawn behind each slot, placed relative to its frame */
} kSaveSlotRects = {
    {
        {{15.0f, 113.0f, 167.0f, 313.0f, {0, 7680, 4864, 14080}},
         {55.0f, 17.0f, 95.0f, 65.0f, {5632, 3072, 6912, 4608}}},
        {{167.0f, 113.0f, 319.0f, 313.0f, {0, 7680, 4864, 14080}},
         {55.0f, 17.0f, 95.0f, 65.0f, {6912, 3072, 8192, 4608}}},
        {{319.0f, 113.0f, 471.0f, 313.0f, {0, 7680, 4864, 14080}},
         {55.0f, 17.0f, 95.0f, 65.0f, {8192, 3072, 9472, 4608}}},
        {{471.0f, 113.0f, 623.0f, 313.0f, {0, 7680, 4864, 14080}},
         {55.0f, 17.0f, 95.0f, 65.0f, {9472, 3072, 10752, 4608}}},
    },
    {0.0f, 0.0f, 160.0f, 208.0f, {4864, 7680, 9984, 14336}},
};

/* The screen's fixed decorations and prompts. */
static TexturedRect kSaveSlotSelectDecor[18] = {
    {92, 43, 548, 91, 0, 0, 14592, 1536},
    {92, 43, 548, 91, 0, 1536, 14592, 3072},
    {442, 345, 482, 385, 14592, 0, 15872, 1280},
    {442, 345, 482, 385, 9984, 12288, 11264, 13568},
    {486, 346, 598, 386, 0, 6400, 3584, 7680},
    {484, 344, 604, 392, 9984, 7680, 13824, 9216},
    {478, 393, 518, 433, 14592, 1280, 15872, 2560},
    {478, 393, 518, 433, 9984, 12288, 11264, 13568},
    {486, 346, 598, 386, 7168, 6400, 10752, 7680},
    {484, 344, 604, 392, 9984, 10752, 13824, 12288},
    {74, 344, 314, 368, 0, 4608, 7680, 5376},
    {46, 340, 346, 444, 16128, 0, 16384, 3328},
    {0, 0, 128, 128, 27648, 1280, 31744, 5376},
    {477, 345, 549, 393, 0, 3072, 2304, 4608},
    {461, 392, 565, 440, 2304, 3072, 5632, 4608},
    {46, 340, 346, 438, 15360, 9216, 15616, 9472},
    {522, 394, 634, 434, 3584, 6400, 7168, 7680},
    {520, 392, 630, 440, 9984, 9216, 13504, 10752},

};

/* Shown under the selected slot for its beaten rivals (nonzero rivalWins). */
static TexturedRect kRivalBadgeIcons[18] = {
    {0, 0, 40, 32, 0, 5376, 1280, 6400},
    {0, 0, 40, 32, 10752, 3072, 12032, 4096},
    {0, 0, 40, 32, 0, 5376, 1280, 6400},
    {0, 0, 40, 32, 0, 5376, 1280, 6400},
    {0, 0, 40, 32, 1280, 5376, 2560, 6400},
    {0, 0, 40, 32, 2560, 5376, 3840, 6400},
    {0, 0, 40, 32, 3840, 5376, 5120, 6400},
    {0, 0, 40, 32, 5120, 5376, 6400, 6400},
    {0, 0, 40, 32, 6400, 5376, 7680, 6400},
    {0, 0, 40, 32, 7680, 5376, 8960, 6400},
    {0, 0, 40, 32, 8960, 5376, 10240, 6400},
    {0, 0, 40, 32, 10240, 5376, 11520, 6400},
    {0, 0, 40, 32, 12032, 3072, 13312, 4096},
    {0, 0, 40, 32, 13312, 3072, 14592, 4096},
    {0, 0, 40, 32, 14592, 3072, 15872, 4096},
    {0, 0, 40, 32, 12032, 4096, 13312, 5120},
    {0, 0, 40, 32, 13312, 4096, 14592, 5120},
    {0, 0, 40, 32, 14592, 4096, 15872, 5120},

};

/* The scrolling background tile. */
static TexturedRect kSaveSlotSelectBgTile = {0, 0, 128, 64, 11776, 5376, 15872, 7424};

/* The confirm popup's six row pieces, each drawn with DrawQuadOffsetXY. */
static TexturedRect kConfirmPopupRowRects[6] = {
    { 0, 0, 64, 48, 0, 0, 4096, 6144 },
    { 64, 0, 136, 48, 4096, 0, 4608, 6144 },
    { 136, 0, 160, 48, 4608, 0, 6144, 6144 },
    { 0, 0, 64, 48, 6144, 0, 10240, 6144 },
    { 64, 0, 136, 48, 10240, 0, 10752, 6144 },
    { 136, 0, 160, 48, 10752, 0, 12288, 6144 },
};

static void DrawSaveSlotBox(FloatUvRect *frame, FloatUvRect *plate, f32 depth, s32 unused0, BOOL isSelected,
                            SaveSlotData *slot);

/* The texture cache slot of `font`'s texture. */
static inline DrawItemList *GetFontTextureSlot(FontAtlasContext *font) {
    return GetTextureCacheSlot(g_renderState.texBindingCache, font->textureId);
}

/* Copies `src` to `dst`, moved by (`x`, `y`). */
static inline void PlaceFloatUvRect(FloatUvRect *dst, FloatUvRect *src, f32 x, f32 y) {
    *dst = *src;
    dst->x0 += x;
    dst->x1 += x;
    dst->y0 += y;
    dst->y1 += y;
}

/**
 * @note Address: 0x8009DA84
 * @note Size: 0x80
 *
 * Loads the save-slot-select screen's own small DVD sub-asset group via
 * LoadDvdAssetEntry(&g_loadTexCatPath, &size) - a "LZ"-tagged blob whose own
 * header word is a sub-asset count, followed by a cumulative byte-offset
 * table (each sub-asset spans [offsets[i], offsets[i + 1])). For each of the `count` sub-assets, evicts/(re)binds one
 * `ctx->textures[i]` via
 * LoadTextureCacheImage, pointing it at that sub-asset's own
 * byte range inside the loaded blob. Finally stores the raw loaded-blob
 * pointer into `ctx->dvdAssetList` (+0x50) so ExitSaveSlotSelectState
 * can free it later. Sole caller: InitSaveSlotSelectState below, with
 * `&g_loadTexCatPath`. Same body as SaveScreen.c's
 * LoadSaveScreenTextureAssets.
 */
#pragma dont_inline on
void LoadSaveSlotSelectTextureAssets(char **path, SaveSlotSelectState *ctx) {
    TextureCatalog *list;
    s32 i;
    s32 size;

    list = LoadDvdAssetEntry(path, &size);
    KERO_BYTESWAP(TextureCatalog, list);
    if (list != NULL) {
        s32 count = list->count;

        for (i = 0; i < count; i++) {
            s32 start = list->offsets[i];
            s32 end = list->offsets[i + 1];

            LoadTextureCacheImage(&ctx->textures[i], TextureCatalogImage(list, i), end - start, 0x530);
        }
    }
    ctx->dvdAssetList = list;
}
#pragma dont_inline reset

/**
 * @note Address: 0x8009D864
 * @note Size: 0x220
 *
 * `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE].init`
 * (include/game/GameState.h) - the real "PLAY WHICH GAME?"/"Delete a saved
 * game" 4-save-slot picker screen's init entry point.
 *
 * Allocates the 0x2E39E0-byte SaveSlotSelectState (`g_saveSlotSelectState`)
 * and zeroes everything before its card file, resets the scene and font
 * atlases, opens a UI widget (AllocWidgetRecord(6, 0xE0, 0x14, 8), the same
 * allocator PlanetSelectState.widget uses) and configures it
 * via SetWidgetRecordCellSize(widget, 0xA, 0x16), switches to async DVD-read
 * mode for its own asset load (`SetDvdReadMode(1)`/`SetSyncDvdRead`), loads the
 * screen's own small DVD sub-asset group via LoadSaveSlotSelectTextureAssets above, and
 * finally starts a fade from opaque to transparent black on
 * g_screenFadeOverlay before enabling ambient sound channel 3 and
 * requesting a frame-time reset.
 *
 * `state->deleteMode` is set here to `(g_gameStateIndex ==
 * GAME_STATE_SAVE_SLOT_DELETE)`: ONE shared init/update/exit triple serves
 * both the "pick a slot to play" and "pick a slot to delete" entry points.
 * Also starts the card worker thread on `workerStack` and builds the
 * save file's CRC-32 table.
 */
void InitSaveSlotSelectState(void) {

    Scene *scene = g_scene;
    SaveSlotSelectState *ctx;

    g_currentSaveSlot = NULL;
    ctx = g_saveSlotSelectState = Z_Malloc(sizeof(*g_saveSlotSelectState));

    if (ctx != NULL) {
        memset(ctx, 0, 0x2DF9E0);
        ResetScene(scene);
        ResetFontAtlases();
        FreeAllWidgetRecords();
        ReleaseAllPadTriggerPopupRecords();
        SetDvdReadMode(1);
        LoadSaveSlotSelectTextureAssets(&g_loadTexCatPath, ctx);
        SetSyncDvdRead();

        ctx->widget = AllocWidgetRecord(6, 0xE0, 0x14, 8);
        if (ctx->widget != NULL) {
            ctx->widget->flags &= ~WIDGET_FLAG_OPENING;
            ctx->widget->flags |= WIDGET_FLAG_NO_WAIT | WIDGET_FLAG_REVEAL_ALL;
            {
                WidgetRecord *widget = ctx->widget;

                SetWidgetTextOrigin(widget, 0x14, 0x10);
            }
            ctx->widget->color = 0xC8FF;
            SetWidgetRecordCellSize(ctx->widget, 0xA, 0x16);
            ctx->widget->boxWidth += 0xA;
            ctx->widget->flags |= WIDGET_FLAG_HIDDEN;
        }

        ctx->fileLength = 0x4000;
        StartCardWorkerThread(ctx->workerStack + sizeof(ctx->workerStack), sizeof(ctx->workerStack), 0x12);
        make_crc_table(ctx->crcTable);
        ctx->newSaveFile = 1;
        ctx->deleteMode = (g_gameStateIndex == GAME_STATE_SAVE_SLOT_DELETE);
    }

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveSlotSelectFadeInColorStart;
        colorEnd.c = kSaveSlotSelectFadeInColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }
    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 3);
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8009D74C
 * @note Size: 0x118
 *
 * Exit for the save-slot select state. Leaving for the front end (GAME_STATE_FRONT_END)
 * silences the ambient channel; otherwise, if the chosen slot has a BGM
 * volume, applies its sound settings and copies them into g_gameSettings.
 * Then frees the state's widget, help popup, movie and DVD asset list, the
 * shared widget/popup records, and the state block itself.
 */
void ExitSaveSlotSelectState(void) {
    if (g_nextGameStateIndex == GAME_STATE_FRONT_END) {
        SetAmbientSoundChannel(0, 0);
    } else if (g_currentSaveSlot->bgmVolume != 0) {
        SetSoundMode((g_currentSaveSlot->flags & OPTION_FLAG_MONO) ^ 1);
        SetBgmVolume(g_currentSaveSlot->bgmVolume);
        SetSeVolume(g_currentSaveSlot->seVolume);
        SetAmbientSoundChannel(0, 3);
        g_gameSettings.optionFlags = g_currentSaveSlot->flags;
        g_gameSettings.bgmVolume = g_currentSaveSlot->bgmVolume;
        g_gameSettings.seVolume = g_currentSaveSlot->seVolume;
        g_gameSettings.controllerLayout = g_currentSaveSlot->controllerLayout;
    }

    if (g_saveSlotSelectState->widget != NULL) {
        FreeRecordHeapBuffers(g_saveSlotSelectState->widget);
    }
    if (g_saveSlotSelectState->helpPopup != NULL) {
        ReleasePadTriggerPopupRecord(g_saveSlotSelectState->helpPopup);
    }
    if (g_saveSlotSelectState->movie != NULL) {
        DestroyMovie(g_saveSlotSelectState->movie);
    }
    FREE_IF_USED(g_saveSlotSelectState->dvdAssetList);

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    FREE(g_saveSlotSelectState);
}

/**
 * @note Address: 0x8009D3E4
 * @note Size: 0x368
 *
 * Per-frame update of the save slot select state. Advances `pulsePhase` by
 * the elapsed time (wrapping at 12*pi), then runs one step per elapsed
 * frame: advances `bgScrollPhase` (wrapping at 0x780), re-polls the pad on
 * every step but the first, runs the phase handler
 * (g_saveSlotSelectPhaseHandlers) and moves to the phase it returns,
 * refreshes the message widget when `messageKind` changes (hidden for SAVE_MESSAGE_NONE),
 * opens or closes the help popup (kind 1, or 2 in delete mode), re-rolls
 * the two decorative random timers when they run out, and advances the
 * widgets, popups and both fades. Then draws the screen, the widgets,
 * popups and fades, and finishes the frame.
 */
void UpdateSaveSlotSelectState(s32 elapsedFrames) {
    SaveSlotSelectPhaseHandler *handlers;
    s32 i;
    SaveSlotSelectState *item = g_saveSlotSelectState;
    f32 dt = 1.0f / 30.0f;

    item->pulsePhase += KERO_FRAME_TICKS(elapsedFrames) * dt;
    if (item->pulsePhase > (12.0f * PI_F)) {
        item->pulsePhase -= (12.0f * PI_F);
    }

    handlers = g_saveSlotSelectPhaseHandlers;

    for (i = 0; i < elapsedFrames; i++) {
        s32 result;
        u8 phase;

        {
            u32 newPhase = item->bgScrollPhase + 1U;

            item->bgScrollPhase = newPhase;
            if (newPhase >= 0x780U) {
                item->bgScrollPhase = 0U;
            }
        }

        if (i > 0) {
            g_padStatus = GetPadState(0);
        }

        phase = item->phase;
        result = handlers[phase](item, g_padStatus, dt);
        if (result >= 0 && result != item->phase) {
            item->prevPhase = item->phase;
            item->phase = result;
            item->subStep = 0;
            item->showHelpOverlay = 0;
        }

        if (item->messageKind != item->prevMessageKind) {
            ClearWidgetRecordText(item->widget);
            if (item->messageKind > SAVE_MESSAGE_NONE) {
                SetWidgetRecordText(item->widget, SAVEMESSAGETEXT(item->messageKind));
                item->widget->flags &= ~WIDGET_FLAG_HIDDEN;
            } else {
                item->widget->flags |= WIDGET_FLAG_HIDDEN;
            }
            item->prevMessageKind = item->messageKind;
        }

        if (item->showHelpOverlay != 0) {
            if (item->helpPopup == NULL) {
                s32 kind = (item->deleteMode == 0) ? 1 : 2;

                item->helpPopup = SetupHelpPopupWidget(kind, -1, GetResourceSlot(9));
            }
        } else if (item->helpPopup != NULL) {
            ReleasePadTriggerPopupRecord(item->helpPopup);
            item->helpPopup = NULL;
        }

        if (item->randTimerA == 0) {
            s32 roll = MTRandomSmall();
            s32 phaseRoll;

            item->randTimerA = (roll % 240 + 0xB4);
            phaseRoll = MTRandomSmall();
            item->randPhaseA = (phaseRoll % 3);
        } else {
            item->randTimerA -= 1;
        }

        if (item->randTimerB == 0) {
            s32 roll = MTRandomSmall();
            s32 phaseRoll;

            item->randTimerB = (roll % 240 + 0xB4);
            phaseRoll = MTRandomSmall();
            item->randPhaseB = (phaseRoll & 1);
        } else {
            item->randTimerB -= 1;
        }

        UpdateActiveWidgetRecords(g_padStatus->trg, dt);
        UpdateActivePadTriggerPopupRecords(dt, g_padStatus->trg);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, dt);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, dt);
        }
    }

    ResetRenderState();
    SetScreenRenderState();
    DrawSaveSlotSelectScreen(item);
    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();
    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }
    RestoreRenderState();
    FinishFrameCopy();
    if (item->movie != NULL) {
        MovieDrawDone(item->movie);
    }
}

/**
 * @note Address: 0x8009D334
 * @note Size: 0xB0
 *
 * Probes `channel`'s Memory Card and classifies the result for the save
 * screens' `cardStatus`: 1 ready (caching its memSize/sectorSize in
 * `state`), 2 wrong device, 3 no card or a fatal error, 0 busy or anything
 * else. This file's own calls are inlined (-inline auto); SaveScreen calls it.
 */
s32 ProbeCardStatus(SaveSlotSelectState *state, s32 channel) {
    s32 memSize;
    s32 sectorSize;

    switch (CARDProbeEx(channel, &memSize, &sectorSize)) {
    case CARD_RESULT_BUSY:
        return 0;
    case CARD_RESULT_FATAL_ERROR:
    case CARD_RESULT_NOCARD:
        return 3;
    case CARD_RESULT_WRONGDEVICE:
        return 2;
    case CARD_RESULT_READY:
        state->cardMemSize[channel] = memSize;
        state->cardSectorSize[channel] = sectorSize;
        return 1;
    default:
        return 0;
    }
}

/**
 * @note Address: 0x8009D238
 * @note Size: 0xFC
 *
 * First-time init (`subStep` guard byte): masks `flags` with 0xFFF0FFC0,
 * resets the card/slot bookkeeping bytes and `foundFileLength`, zeros a s16
 * +0x18 field inside each of g_saveDataBuffer's 4
 * save-slot records (+0x18/+0x118/+0x218/+0x318), and calls
 * SubmitCardUnmountJob(0) if `cardMounted` is set. Afterward, if it is still set,
 * reads GetCardWorkerResult and clears `cardMounted` (result 0 or -3), waits
 * (result -1), or calls SubmitCardUnmountJob(0) again (any other result).
 * Stays (-1) while `cardMounted` is set, else moves to
 * SAVE_SLOT_SELECT_PHASE_PROBE_CARD. This is SAVE_SLOT_SELECT_PHASE_INIT.
 */
s32 SaveSlotPhaseInit(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;
    s32 nextPhase;

    if (state->subStep == 0) {
        state->flags &= ~(SAVE_SELECT_FLAGS_CLEARED_ON_RESTART | SAVE_SELECT_FLAG_YES_NO | SAVE_SELECT_FLAG_OVERLAY_QUAD_9 | SAVE_SELECT_FLAG_SAVED_SLOTS | SAVE_SELECT_FLAG_MESSAGE_PHASE | SAVE_SELECT_FLAG_CONFIRM_A | SAVE_SELECT_FLAG_CONFIRM_B);
        state->recordCount = 0;
        state->unused69 = 0;
        state->cardStatus = 0;
        g_saveDataBuffer.slots[3].kdMagic = 0;
        g_saveDataBuffer.slots[2].kdMagic = 0;
        g_saveDataBuffer.slots[1].kdMagic = 0;
        g_saveDataBuffer.slots[0].kdMagic = 0;
        state->cursor = 0;
        state->newSaveFile = 1;
        state->unused6E = 1;
        state->savedSlotCount = 0;
        state->foundFileLength = 0;
        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }
        state->subStep = 1;
    }
    if (state->cardMounted != 0) {
        getCardWorkerResult = GetCardWorkerResult();
        switch (getCardWorkerResult) {
        case -1:
            break;
        case -3:
        case 0:
            state->cardMounted = 0;
            break;
        default:
            SubmitCardUnmountJob(0);
            break;
        }
    }
    nextPhase = SAVE_SLOT_SELECT_PHASE_PROBE_CARD;
    if (state->cardMounted != 0) {
        nextPhase = -1;
    }
    return nextPhase;
}

/**
 * @note Address: 0x8009D064
 * @note Size: 0x1D4
 *
 * SAVE_SLOT_SELECT_PHASE_PROBE_CARD: moves the slot cursor (wrapping over
 * the 4 slots), leaves through SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END on
 * B, and otherwise probes channel 0's Memory Card. When its classification
 * (`cardStatus`) changes, a ready card goes on to
 * SAVE_SLOT_SELECT_PHASE_MOUNT_CARD and a missing card or a wrong device to
 * SAVE_SLOT_SELECT_PHASE_PICK_SLOT with the matching message.
 */
s32 SaveSlotPhaseProbeCard(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds) {
    s32 nextPhase = -1;
    s32 step;
    s32 status;

    if (state->subStep == 0) {
        state->recordCount = 0;
        state->unused69 = 0;
        state->cardStatus = 0;
        g_saveDataBuffer.slots[3].kdMagic = 0;
        g_saveDataBuffer.slots[2].kdMagic = 0;
        g_saveDataBuffer.slots[1].kdMagic = 0;
        g_saveDataBuffer.slots[0].kdMagic = 0;
        state->subStep = 1;
    }

    {
        u32 trg = pad->trg;

        step = 0;
        if (trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            step = -1;
        }
        if (trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            step = 1;
        }
    }
    if (step != 0) {
        step += state->cursor;
        if (step < 0) {
            step = 3;
        } else if (step > 3) {
            step = 0;
        }
        state->cursor = step;
        PlayUISound(SFX_MENU_CURSOR);
    }

    if (pad->trg & PAD_BUTTON_B) {
        PlayUISound(SFX_MENU_CANCEL);
        return SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END;
    }

    status = ProbeCardStatus(state, 0);
    if (state->cardStatus != status) {
        state->cardStatus = status;
        switch (status) {
        case 1:
            nextPhase = SAVE_SLOT_SELECT_PHASE_MOUNT_CARD;
            state->messageKind = SAVE_MESSAGE_NONE;
            break;
        case 3:
            nextPhase = SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
            state->messageKind = SAVE_MESSAGE_NO_CARD;
            break;
        case 2:
            nextPhase = SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
            state->messageKind = SAVE_MESSAGE_WRONG_DEVICE;
            break;
        }
    }

    return nextPhase;
}

/**
 * @note Address: 0x8009CEDC
 * @note Size: 0x188
 *
 * SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW and
 * SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END: fades to black, unmounts the
 * Memory Card (or just stops the card worker thread if none is mounted),
 * and once the fade has finished and the worker is idle requests the next
 * game state - GAME_STATE_HOLE_PREVIEW or, for the B-button exit, back to
 * GAME_STATE_FRONT_END. The save picker's counterpart of SaveScreenPhaseExit.
 */
s32 SaveSlotPhaseExit(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds) {
    s32 nextState;

    if (state->subStep == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveSlotSelectFadeOutColorStart;
        colorEnd.c = kSaveSlotSelectFadeOutColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, 1.0f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        } else {
            StopCardWorkerThread(0);
        }

        state->subStep = 1;
    }

    if (state->cardMounted != 0) {
        if (GetCardWorkerResult() == 0) {
            state->cardMounted = 0;
            StopCardWorkerThread(0);
        } else {
            return -1;
        }
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration && GetCardWorkerResult() == 0) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        if (state->phase == SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW) {
            nextState = GAME_STATE_HOLE_PREVIEW;
        } else {
            nextState = GAME_STATE_FRONT_END;
        }
        g_nextGameStateIndex = nextState;
    }

    return -1;
}

/**
 * @note Address: 0x8009CDCC
 * @note Size: 0x110
 *
 * SAVE_SLOT_SELECT_PHASE_MOUNT_CARD: mounts the memory card and goes on to
 * SAVE_SLOT_SELECT_PHASE_SCAN_CARD. On failure it sets a message and goes
 * back to the start (SAVE_SLOT_SELECT_PHASE_INIT), to the slot picker
 * without a card (SAVE_SLOT_SELECT_PHASE_PICK_SLOT), or offers to format
 * (SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT).
 */
s32 SaveSlotPhaseMountCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;

    if (state->subStep == 0) {
        SubmitCardMountJob(0, state->workArea);
        state->subStep = 1;
    }
    getCardWorkerResult = GetCardWorkerResult();
    switch (getCardWorkerResult) {
    case 0:
        state->messageKind = SAVE_MESSAGE_NONE;
        state->cardMounted = 1;
        return SAVE_SLOT_SELECT_PHASE_SCAN_CARD;
    case -6:
        state->messageKind = SAVE_MESSAGE_CARD_CORRUPTED;
        return SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT;
    case -13:
        state->messageKind = SAVE_MESSAGE_CARD_CORRUPTED;
        return SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT;
    case -3:
        state->messageKind = SAVE_MESSAGE_NO_CARD;
    default:
        return SAVE_SLOT_SELECT_PHASE_INIT;
    case -2:
        state->messageKind = SAVE_MESSAGE_WRONG_DEVICE;
        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
    case -5:
    case -128:
        state->messageKind = SAVE_MESSAGE_CARD_DAMAGED;
        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009CCE8
 * @note Size: 0xE4
 *
 * SAVE_SLOT_SELECT_PHASE_SCAN_CARD: lists the card's files; with files goes
 * on to SAVE_SLOT_SELECT_PHASE_READ_SAVE_FILE, else to the slot picker
 * (SAVE_SLOT_SELECT_PHASE_PICK_SLOT) with a message about the free space.
 */
s32 SaveSlotPhaseScanCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;
    s32 recordCount;

    if (state->subStep == 0) {
        SubmitCardScanRecordsJob(0, state->records);
        state->subStep = 1;
    }
    getCardWorkerResult = GetCardWorkerResult();
    switch (getCardWorkerResult) {
    case -3:
        state->messageKind = SAVE_MESSAGE_NO_CARD;
    default:
        return SAVE_SLOT_SELECT_PHASE_INIT;
    case 0:
        recordCount = GetCardRecordCount();
        if (recordCount > 0) {
            state->recordCount = recordCount;
            return SAVE_SLOT_SELECT_PHASE_READ_SAVE_FILE;
        }
        if (GetCardFreeFileCount() >= 2) {
            if (GetCardFreeBlockCount() >= 4) {
                state->messageKind = SAVE_MESSAGE_NONE;
                return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
            }
            state->messageKind = SAVE_MESSAGE_NO_FREE_BLOCKS;
            return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
        }
        state->messageKind = SAVE_MESSAGE_NO_FREE_FILES;
        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009C960
 * @note Size: 0x388
 *
 * SAVE_SLOT_SELECT_PHASE_READ_SAVE_FILE: reads the "RibbitKing" save file
 * (by name if the card scan didn't list it). A file of the right length
 * whose CRC checks out is copied into g_saveDataBuffer, and slots whose used
 * bit is clear lose their KD magic; then the slot picker
 * (SAVE_SLOT_SELECT_PHASE_PICK_SLOT) with a message about the free space.
 * A bad file offers to delete it (SAVE_SLOT_SELECT_PHASE_CONFIRM_DELETE_FILE,
 * message 3), a missing one starts a new save file in the slot picker, and
 * card errors go to SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT, the slot picker
 * or back to SAVE_SLOT_SELECT_PHASE_INIT.
 */
s32 SaveSlotPhaseReadSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 i;
    s32 j;
    SaveDataBuffer *data;

    if (state->subStep == 0) {
        for (i = 0; i < state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= state->recordCount) {
            memset(&state->cardStat, 0, sizeof(CARDStat));
            strcpy(state->cardStat.fileName, "RibbitKing");
            state->cardStat.length = state->fileLength;
            SubmitCardReadByNameJob(0, &state->cardStat, &state->cardFile);
        } else {
            SubmitCardReadByIdJob(0, state->records[i].fileNo, &state->cardFile);
        }
        state->subStep = 1;
    }
    switch (GetCardWorkerResult()) {
    case 0:
        state->foundFileLength = GetCardJobSize();
        if (state->foundFileLength == state->fileLength) {
            data = &state->cardFile.saveData;
            if (crc32_with_table(state->crcTable, 0, (const u8 *) &data->saveId, 0x414) == data->crc) {
                memcpy(&g_saveDataBuffer, data, sizeof(SaveDataBuffer));
                state->savedSlotCount = 0;
                for (j = 0; j < 4; j++) {
                    if (g_saveDataBuffer.slots[j].kdMagic == SAVE_SLOT_MAGIC_KD) {
                        if (g_saveDataBuffer.usedSlotMask & (1 << j)) {
                            state->savedSlotCount = (state->savedSlotCount + 1);
                        } else {
                            g_saveDataBuffer.slots[j].kdMagic = 0;
                        }
                    }
                }
                state->newSaveFile = 0;
                if (GetCardFreeFileCount() >= 1) {
                    if (GetCardFreeBlockCount() >= 2) {
                        state->messageKind = SAVE_MESSAGE_NONE;
                        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
                    }
                    state->messageKind = SAVE_MESSAGE_NO_FREE_BLOCKS;
                    return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
                }
                state->messageKind = SAVE_MESSAGE_NO_FREE_FILES;
                return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
            }
        }
        state->messageKind = SAVE_MESSAGE_SAVE_FILE_CORRUPTED;
        return SAVE_SLOT_SELECT_PHASE_CONFIRM_DELETE_FILE;
    case -4:
    case -10:
        state->newSaveFile = 1;
        if (GetCardFreeFileCount() >= 2) {
            if (GetCardFreeBlockCount() >= 4) {
                state->messageKind = SAVE_MESSAGE_NONE;
            } else {
                state->messageKind = SAVE_MESSAGE_NO_FREE_BLOCKS;
            }
        } else {
            state->messageKind = SAVE_MESSAGE_NO_FREE_FILES;
        }
        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
    case -6:
    case -13:
        state->messageKind = SAVE_MESSAGE_CARD_CORRUPTED;
        return SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT;
    case -3:
        state->messageKind = SAVE_MESSAGE_NO_CARD;
    default:
        return SAVE_SLOT_SELECT_PHASE_INIT;
    case -2:
        state->messageKind = SAVE_MESSAGE_WRONG_DEVICE;
        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
    case -5:
    case -128:
        state->messageKind = SAVE_MESSAGE_CARD_DAMAGED;
        return SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009C48C
 * @note Size: 0x4D4
 *
 * SAVE_SLOT_SELECT_PHASE_PICK_SLOT: picks a save slot with the cursor and
 * points g_currentSaveSlot at it. A changed card starts over
 * (SAVE_SLOT_SELECT_PHASE_INIT) and B leaves
 * (SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END). On A, delete mode asks to
 * erase a used slot (SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE); otherwise an
 * existing file on a ready card goes straight to the game
 * (SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW), a card with a problem
 * warns that saving won't work (SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE),
 * and a new file asks whether to save (SAVE_SLOT_SELECT_PHASE_CONFIRM_SAVE).
 */
s32 SaveSlotPhasePickSlot(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 sectorSize;
    s32 memSize;
    s16 messageKind2;
    s32 probeResult;
    s32 trg2;
    s32 result;
    s32 trg3;
    s32 cardState;
    s64 now;
    u8 newSaveFile2;

    if (state->subStep == 0) {
        messageKind2 = state->messageKind;
        switch (messageKind2) {
        case SAVE_MESSAGE_CARD_DAMAGED:
            state->flags |= SAVE_SELECT_FLAG_SEEN_CARD_DAMAGED;
            state->newSaveFile = 1U;
            break;
        case SAVE_MESSAGE_NO_CARD:
            state->newSaveFile = 1U;
            state->cardStatus = 3U;
            break;
        case SAVE_MESSAGE_WRONG_DEVICE:
            state->flags |= SAVE_SELECT_FLAG_SEEN_WRONG_DEVICE;
            state->cardStatus = 2U;
            state->newSaveFile = 1U;
            break;
        case SAVE_MESSAGE_NO_FREE_FILES:
            state->flags |= SAVE_SELECT_FLAG_SEEN_NO_FREE_FILES;
            state->cardStatus = 1U;
            break;
        case SAVE_MESSAGE_NO_FREE_BLOCKS:
            state->flags |= SAVE_SELECT_FLAG_SEEN_NO_FREE_BLOCKS;
            state->cardStatus = 1U;
            break;
        }
        state->flags |= SAVE_SELECT_FLAG_MESSAGE_PHASE | SAVE_SELECT_FLAG_OVERLAY_QUAD_9 | SAVE_SELECT_FLAG_YES_NO;
        if ((state->newSaveFile == 0) && (state->savedSlotCount != 0)) {
            state->flags |= SAVE_SELECT_FLAG_SAVED_SLOTS;
        }
        state->subStep += 1;
    }
    trg3 = pad->trg;
    result = 0;
    if (trg3 & (PAD_BUTTON_LEFT | PAD_SYNTH_STICK_LEFT)) {
        result = -1;
    }
    if (trg3 & (PAD_BUTTON_RIGHT | PAD_SYNTH_STICK_RIGHT)) {
        result = 1;
    }
    if (result != 0) {
        result += state->cursor;
        if (result < 0) {
            result = 3;
        } else if (result > 3) {
            result = 0;
        }
        state->cursor = result;
        PlayUISound(SFX_MENU_CURSOR);
    }
    probeResult = CARDProbeEx(0, &memSize, &sectorSize);
    switch (probeResult) {
    case -1:
        cardState = 0;
        break;
    case -128:
    case -3:
        cardState = 3;
        break;
    case -2:
        cardState = 2;
        break;
    case 0:
        cardState = 1;
        state->cardMemSize[0] = memSize;
        state->cardSectorSize[0] = sectorSize;
        break;
    default:
        cardState = 0;
        break;
    }
    if ((cardState != 0) && (state->cardStatus != cardState)) {
        return SAVE_SLOT_SELECT_PHASE_INIT;
    }
    if (pad->held & PAD_BUTTON_X) {
        state->showHelpOverlay = 1;
        return -1;
    }
    state->showHelpOverlay = 0;
    trg2 = pad->trg;
    if (trg2 & PAD_BUTTON_B) {
        return SAVE_SLOT_SELECT_PHASE_EXIT_TO_FRONT_END;
    }
    if (trg2 & PAD_BUTTON_A) {
        s32 cursor2;

        cursor2 = state->cursor;
        g_currentSaveSlot = &g_saveDataBuffer.slots[cursor2];
        if (state->cardStatus != 1) {
            state->newSaveFile = 1U;
        }
        if (state->deleteMode != 0) {
            if ((state->newSaveFile == 0) && (g_saveDataBuffer.usedSlotMask & (1 << state->cursor))) {
                PlayUISound(SFX_MENU_DECIDE);
                return SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE;
            }
            PlayUISound(SFX_MENU_NOT_ALLOWED);
            return -1;
        }
        if (state->newSaveFile != 0) {
            memset(&g_saveDataBuffer, 0, sizeof(SaveDataBuffer));
            now = OSGetTime() / OS_TIMER_CLOCK;
            g_saveDataBuffer.createdTime = now;
            g_saveDataBuffer.saveId = MTRandom();
        }
        if (!(g_saveDataBuffer.usedSlotMask & (1 << cursor2))) {
            memset(g_currentSaveSlot, 0, sizeof(*g_currentSaveSlot));
            g_currentSaveSlot->leadFrog = 0;
            g_currentSaveSlot->partyFrogs[0] = 1;
            g_currentSaveSlot->kdMagic = 0x4B44;
            g_currentSaveSlot->version = 0x104;
            g_currentSaveSlot->money = 0x7D0;
            g_currentSaveSlot->rivalsBeatenMask = 3;
            g_currentSaveSlot->flags = g_gameSettings.optionFlags;
            g_currentSaveSlot->bgmVolume = g_gameSettings.bgmVolume;
            g_currentSaveSlot->seVolume = g_gameSettings.seVolume;
            g_currentSaveSlot->controllerLayout = g_gameSettings.controllerLayout;
            g_currentSaveSlot->playSeconds = 0;
            state->unused6E = 1;
        } else {
            state->newSaveFile = 0U;
        }
        PlayUISound(SFX_MENU_DECIDE);
        if (OSGetSoundMode() != 0U) {
            g_currentSaveSlot->flags |= OPTION_FLAG_MONO;
        } else {
            g_currentSaveSlot->flags &= ~OPTION_FLAG_MONO;
        }
        g_saveDataBuffer.usedSlotMask |= (1 << cursor2);
        g_saveDataBuffer.selectedSlot = cursor2;
        g_saveDataBuffer.language = g_gameSettings.language;
        g_playTimeSaveSlot = g_currentSaveSlot;
        newSaveFile2 = state->newSaveFile;
        if ((newSaveFile2 == 0) && (state->cardStatus == 1)) {
            g_saveDataBuffer.isNewFile = 0U;
            return SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW;
        }
        g_saveDataBuffer.isNewFile = newSaveFile2;
        if ((state->flags & SAVE_SELECT_FLAGS_MESSAGES_SEEN) || (state->cardStatus != 1)) {
            return SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE;
        }
        return SAVE_SLOT_SELECT_PHASE_CONFIRM_SAVE;
    }
    return -1;
}

/**
 * @note Address: 0x8009C40C
 * @note Size: 0x80
 *
 * Shows save-screen message `message` in the state's widget right
 * away. Called by several `g_saveScreenStateHandlers` entries
 * (SaveScreenPhaseConfirmFormat, SaveScreenPhaseConfirmSave, SaveScreenPhaseConfirmOverwrite,
 * SaveScreenPhaseConfirmDeleteFile). It is the same lookup
 * UpdateSaveScreenState makes when `messageKind` changes, done directly:
 * it clears `messageKind`/`prevMessageKind` so nothing stays pending.
 */
void ShowSaveScreenMessage(SaveSlotSelectState *state, SaveMessage message) {
    ClearWidgetRecordText(state->widget);
    SetWidgetRecordText(state->widget, SAVEMESSAGETEXT(message));
    state->widget->flags &= ~WIDGET_FLAG_HIDDEN;
    state->prevMessageKind = 0;
    state->messageKind = SAVE_MESSAGE_NONE;
}

/* Clears the message and opens the memory-card confirm popup with choice
 * `selected` highlighted, moving to sub-step 1. */
static inline void OpenSaveSlotConfirm(SaveSlotSelectState *state, s32 selected) {
    state->prevMessageKind = 0;
    state->messageKind = SAVE_MESSAGE_NONE;
    state->flags &= ~(SAVE_SELECT_FLAG_SAVED_SLOTS | SAVE_SELECT_FLAG_OVERLAY_QUAD_9 | SAVE_SELECT_FLAG_YES_NO);
    state->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, selected);
    state->subStep = 1;
}

/**
 * @note Address: 0x8009C1A4
 * @note Size: 0x268
 *
 * SAVE_SLOT_SELECT_PHASE_CONFIRM_SAVE: asks "Do you want to save your game
 * data on the Memory Card?" (message 10) with a yes/no popup (yes
 * highlighted) while watching the card - no card sets message 1 and, like a
 * wrong device, starts over (SAVE_SLOT_SELECT_PHASE_INIT). Once answered:
 * yes writes the file (SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE); no warns
 * that saving won't be possible (SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE)
 * if a card-problem message was shown (SAVE_SELECT_FLAGS_MESSAGES_SEEN),
 * else goes straight to the game (SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW).
 */
s32 SaveSlotPhaseConfirmSave(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 answer;
    s32 result;

    result = -1;
    if (state->subStep == 0) {
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, SAVEMESSAGETEXT(SAVE_MESSAGE_CREATE_SAVE_PROMPT));
        state->widget->flags = (state->widget->flags & ~WIDGET_FLAG_HIDDEN);
        OpenSaveSlotConfirm(state, 0);
    }
    switch (ProbeCardStatus(state, 0)) {
    case 3:
        state->messageKind = SAVE_MESSAGE_NO_CARD;
        /* fallthrough */
    default:
    case 2:
        result = SAVE_SLOT_SELECT_PHASE_INIT;
        break;
    case 0:
    case 1:
        break;
    }
    if (result == -1 && GetPadTriggerPopupResult(state->popup, &answer) != 0) {
        if (answer == 0) {
            result = SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE;
        } else if (state->flags & SAVE_SELECT_FLAGS_MESSAGES_SEEN) {
            result = SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE;
        } else {
            result = SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW;
        }
    }
    if (result != -1) {
        state->widget->flags |= WIDGET_FLAG_HIDDEN;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }
    return result;
}

/**
 * @note Address: 0x8009BF64
 * @note Size: 0x240
 *
 * SAVE_SLOT_SELECT_PHASE_CONFIRM_CONTINUE: warns "Once you start the game,
 * you won't be able to save." (message 9) with a yes/no popup; yes goes
 * on to the game (SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW), no - or a
 * card that changed - starts over (SAVE_SLOT_SELECT_PHASE_INIT).
 */
s32 SaveSlotPhaseConfirmContinue(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 popupAnswer;
    s32 sectorSize;
    s32 memSize;
    s32 probeResult;
    s32 result;
    s32 cardState;
    s32 widgetFlags;
    WidgetRecord *widget2;
    WidgetRecord *widget3;

    result = -1;
    if (state->subStep == 0) {
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, SAVEMESSAGETEXT(SAVE_MESSAGE_CANNOT_SAVE_WARNING));
        widget3 = state->widget;
        widgetFlags = widget3->flags & ~WIDGET_FLAG_HIDDEN;
        widget3->flags = widgetFlags;
        OpenSaveSlotConfirm(state, 1);
    }
    probeResult = CARDProbeEx(0, &memSize, &sectorSize);
    switch (probeResult) {
    case -1:
        cardState = 0;
        break;
    case -128:
    case -3:
        cardState = 3;
        break;
    case -2:
        cardState = 2;
        break;
    case 0:
        cardState = 1;
        state->cardMemSize[0] = memSize;
        state->cardSectorSize[0] = sectorSize;
        break;
    default:
        cardState = 0;
        break;
    }
    if ((cardState != 0) && (state->cardStatus != cardState)) {
        result = SAVE_SLOT_SELECT_PHASE_INIT;
    }
    if ((result == -1) && (GetPadTriggerPopupResult(state->popup, &popupAnswer) != 0)) {
        if (popupAnswer == 0) {
            result = SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW;
        } else {
            result = SAVE_SLOT_SELECT_PHASE_INIT;
        }
    }
    if (result != -1) {
        widget2 = state->widget;
        widget2->flags |= WIDGET_FLAG_HIDDEN;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }
    return result;
}

/**
 * @note Address: 0x8009BC80
 * @note Size: 0x2E4
 *
 * SAVE_SLOT_SELECT_PHASE_CONFIRM_FORMAT: asks (message 2) whether to format
 * the card; yes formats it (message 8) and starts over
 * (SAVE_SLOT_SELECT_PHASE_INIT), or shows message 14 and waits
 * (SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON) on failure; no goes to the
 * slot picker (SAVE_SLOT_SELECT_PHASE_PICK_SLOT) with flag 0x20000.
 */
s32 SaveSlotPhaseConfirmFormat(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 popupAnswer;
    s32 sectorSize;
    s32 memSize;
    s32 probeResult;
    s32 getCardWorkerResult;
    s32 result;
    s32 cardState;
    s32 widgetFlags;
    u8 subStep2;
    WidgetRecord *widget;
    WidgetRecord *widget2;

    result = -1;
    subStep2 = state->subStep;
    switch (subStep2) {
    case 0:
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, SAVEMESSAGETEXT(SAVE_MESSAGE_CARD_CORRUPTED));
        widget2 = state->widget;
        widgetFlags = widget2->flags & ~WIDGET_FLAG_HIDDEN;
        widget2->flags = widgetFlags;
        OpenSaveSlotConfirm(state, 1);
        break;
    case 1:
        probeResult = CARDProbeEx(0, &memSize, &sectorSize);
        switch (probeResult) {
        case -1:
            cardState = 0;
            break;
        case -128:
        case -3:
            cardState = 3;
            break;
        case -2:
            cardState = 2;
            break;
        case 0:
            cardState = 1;
            state->cardMemSize[0] = memSize;
            state->cardSectorSize[0] = sectorSize;
            break;
        default:
            cardState = 0;
            break;
        }
        if ((cardState >= 2) || (cardState < 0)) {
            result = SAVE_SLOT_SELECT_PHASE_INIT;
        }
        if ((result == -1) && (GetPadTriggerPopupResult(state->popup, &popupAnswer) != 0)) {
            if (popupAnswer == 0) {
                state->subStep += 1;
            } else {
                result = SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
                state->flags |= 0x20000;
            }
        }
        if ((result != -1) || (state->subStep != 1)) {
            widget = state->widget;
            widget->flags |= WIDGET_FLAG_HIDDEN;
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }
        break;
    case 2:
        SubmitCardFormatJob(0);
        state->messageKind = SAVE_MESSAGE_FORMATTING;
        state->subStep += 1;
        break;
    case 3:
        getCardWorkerResult = GetCardWorkerResult();
        switch (getCardWorkerResult) {
        case -1:
            break;
        case 0:
        case -3:
            result = SAVE_SLOT_SELECT_PHASE_INIT;
            state->messageKind = SAVE_MESSAGE_NONE;
            break;
        default:
            result = SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON;
            state->messageKind = SAVE_MESSAGE_FORMAT_FAILED;
            break;
        }
        break;
    }
    return result;
}

/**
 * @note Address: 0x8009B8C4
 * @note Size: 0x3BC
 *
 * SAVE_SLOT_SELECT_PHASE_CONFIRM_DELETE_FILE: asks whether to delete the
 * card's broken "RibbitKing" save file. Step 0 finds the file (starting
 * over at SAVE_SLOT_SELECT_PHASE_INIT if it's gone), shows message 3 and
 * opens the yes/no popup. Step 1 watches the card (a missing or broken card
 * starts over) and, once answered, either goes on to delete it (step 2) or
 * starts a new save file in memory: the slot picker
 * (SAVE_SLOT_SELECT_PHASE_PICK_SLOT) with message 6 (no free file entry),
 * 7 (not enough free blocks for the file) or none. Step 2 submits the
 * delete job; step 3 waits for it: back to SAVE_SLOT_SELECT_PHASE_INIT
 * when done or failed, or message 13 and
 * SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON on error -5.
 */
s32 SaveSlotPhaseConfirmDeleteFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 answer;
    s32 i;
    s32 result;
    s32 cardStatus;

    result = -1;
    switch (state->subStep) {
    case 0:
        for (i = 0; i < state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= state->recordCount) {
            return SAVE_SLOT_SELECT_PHASE_INIT;
        }
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, SAVEMESSAGETEXT(SAVE_MESSAGE_SAVE_FILE_CORRUPTED));
        state->widget->flags = (state->widget->flags & ~WIDGET_FLAG_HIDDEN);
        OpenSaveSlotConfirm(state, 1);
        break;
    case 1:
        cardStatus = ProbeCardStatus(state, 0);
        if (cardStatus >= 2 || cardStatus < 0) {
            result = SAVE_SLOT_SELECT_PHASE_INIT;
        }
        if (result == -1 && GetPadTriggerPopupResult(state->popup, &answer) != 0) {
            if (answer == 0) {
                state->subStep += 1;
            } else {
                u32 length = state->foundFileLength;
                u32 pages;
                u32 pagesLeft;

                result = SAVE_SLOT_SELECT_PHASE_PICK_SLOT;
                state->newSaveFile = 1;
                pages = (length + 0x1FFF) >> 13;
                pagesLeft = 4 - pages;
                state->savedSlotCount = 0;
                if (GetCardFreeFileCount() >= 1) {
                    if (GetCardFreeBlockCount() >= pagesLeft) {
                        state->messageKind = SAVE_MESSAGE_NONE;
                    } else {
                        state->messageKind = SAVE_MESSAGE_NO_FREE_BLOCKS;
                    }
                } else {
                    state->messageKind = SAVE_MESSAGE_NO_FREE_FILES;
                }
            }
        }
        if (result != -1 || state->subStep != 1) {
            state->widget->flags |= WIDGET_FLAG_HIDDEN;
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }
        break;
    case 2:
        for (i = 0; i < state->recordCount; i++) {
            if (strcmp(state->records[i].stat.fileName, "RibbitKing") == 0) {
                break;
            }
        }
        if (i >= state->recordCount) {
            result = SAVE_SLOT_SELECT_PHASE_INIT;
        } else {
            SubmitCardDeleteJob(0, state->records[i].fileNo);
            state->subStep += 1;
        }
        break;
    case 3:
        switch (GetCardWorkerResult()) {
        case -1:
            break;
        case 0:
            state->messageKind = SAVE_MESSAGE_NONE;
        default:
            result = SAVE_SLOT_SELECT_PHASE_INIT;
            break;
        case -5:
            result = SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON;
            state->messageKind = SAVE_MESSAGE_ERASE_FAILED;
            break;
        }
        break;
    }
    return result;
}

/**
 * @note Address: 0x8009B8AC
 * @note Size: 0x18
 *
 * SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON: waits for A or B, then starts
 * over (SAVE_SLOT_SELECT_PHASE_INIT, which is 0).
 */
s32 SaveSlotPhaseWaitForButton(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    return -(((pad->trg & (PAD_BUTTON_A | PAD_BUTTON_B)) == 0) & 1);
}

/**
 * @note Address: 0x8009B638
 * @note Size: 0x274
 *
 * SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE (delete mode only): asks "Erase
 * Ribbit King save data?" (message 12) about the slot under the cursor;
 * yes clears its used bit and KD magic and writes the file
 * (SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE), no (or a missing card) starts
 * over (SAVE_SLOT_SELECT_PHASE_INIT).
 */
s32 SaveSlotPhaseConfirmErase(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 popupAnswer;
    s32 sectorSize;
    s32 memSize;
    s32 probeResult;
    s32 result;
    s32 cardState;
    s32 cursor2;
    WidgetRecord *widget;
    WidgetRecord *widget2;
    s32 widgetFlags;

    if (state->subStep == 0) {
        ClearWidgetRecordText(state->widget);
        SetWidgetRecordText(state->widget, SAVEMESSAGETEXT(SAVE_MESSAGE_ERASE_PROMPT));
        widget = state->widget;
        widgetFlags = widget->flags & ~WIDGET_FLAG_HIDDEN;
        widget->flags = widgetFlags;
        state->prevMessageKind = 0;
        state->messageKind = SAVE_MESSAGE_NONE;
        state->flags &= ~(SAVE_SELECT_FLAG_MESSAGE_PHASE | SAVE_SELECT_FLAG_SAVED_SLOTS | SAVE_SELECT_FLAG_OVERLAY_QUAD_9);
        state->flags |= SAVE_SELECT_FLAG_CONFIRM_B | SAVE_SELECT_FLAG_CONFIRM_A;
        state->popup = OpenMemoryCardConfirmPopup(0x1B3, 0x154, 1);
        state->unused6F = 1;
        state->subStep = 1U;
    }
    result = -1;
    probeResult = CARDProbeEx(0, &memSize, &sectorSize);
    switch (probeResult) {
    case -1:
        cardState = 0;
        break;
    case -128:
    case -3:
        cardState = 3;
        break;
    case -2:
        cardState = 2;
        break;
    case 0:
        cardState = 1;
        state->cardMemSize[0] = memSize;
        state->cardSectorSize[0] = sectorSize;
        break;
    default:
        cardState = 0;
        break;
    }
    if ((cardState != 1) && (cardState != 0)) {
        result = SAVE_SLOT_SELECT_PHASE_INIT;
    }
    if ((result == -1) && (GetPadTriggerPopupResult(state->popup, &popupAnswer) != 0)) {
        if (popupAnswer == 0) {
            cursor2 = state->cursor;
            result = SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE;
            g_saveDataBuffer.usedSlotMask &= ~(1 << cursor2);
            g_saveDataBuffer.slots[cursor2].kdMagic = 0;
        } else {
            result = SAVE_SLOT_SELECT_PHASE_INIT;
        }
    }
    if (result != -1) {
        widget2 = state->widget;
        widget2->flags |= WIDGET_FLAG_HIDDEN;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }
    return result;
}

/**
 * @note Address: 0x8009B51C
 * @note Size: 0x11C
 *
 * SAVE_SLOT_SELECT_PHASE_WRITE_SAVE_FILE: writes the save file
 * (PrepareSaveCardFile, then a write by name) and reports the result. On
 * success an erase (coming from SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE)
 * starts over at SAVE_SLOT_SELECT_PHASE_INIT and a save goes on to the game
 * (SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW). No card shows message 1
 * and starts over; any other error shows message 11 and waits
 * (SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON).
 */
s32 SaveSlotPhaseWriteSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 getCardWorkerResult;
    u8 prevPhase2;

    if (state->subStep == 0) {
        state->flags &= ~(SAVE_SELECT_FLAG_CONFIRM_B | SAVE_SELECT_FLAG_SAVED_SLOTS | SAVE_SELECT_FLAG_OVERLAY_QUAD_9);
        state->prevMessageKind = 0;
        if (state->deleteMode != 0) {
            state->messageKind = SAVE_MESSAGE_ERASING;
        } else {
            state->messageKind = SAVE_MESSAGE_SAVING;
        }
        PrepareSaveCardFile(state);
        g_resetHandled = TRUE;
        SubmitCardWriteByNameJob(0, &state->cardStat, &state->cardFile);
        state->subStep = 1;
    }
    getCardWorkerResult = GetCardWorkerResult();
    switch (getCardWorkerResult) {
    case 0:
        state->messageKind = SAVE_MESSAGE_NONE;
        g_resetHandled = FALSE;
        prevPhase2 = state->prevPhase;
        return (prevPhase2 == SAVE_SLOT_SELECT_PHASE_CONFIRM_ERASE) ? (s32)SAVE_SLOT_SELECT_PHASE_INIT
                                                                    : (s32)SAVE_SLOT_SELECT_PHASE_EXIT_TO_HOLE_PREVIEW;
    case -3:
        g_resetHandled = FALSE;
        state->messageKind = SAVE_MESSAGE_NO_CARD;
        return SAVE_SLOT_SELECT_PHASE_INIT;
    default:
        state->messageKind = SAVE_MESSAGE_SAVE_FAILED;
        g_resetHandled = FALSE;
        return SAVE_SLOT_SELECT_PHASE_WAIT_FOR_BUTTON;
    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009B514
 * @note Size: 0x8
 *
 * SAVE_SLOT_SELECT_PHASE_HOLD_16: does nothing and stays.
 */
s32 SaveSlotPhaseHold16(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x8009B50C
 * @note Size: 0x8
 *
 * SAVE_SLOT_SELECT_PHASE_HOLD_17: does nothing and stays.
 */
s32 SaveSlotPhaseHold17(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x8009AFFC
 * @note Size: 0x510
 *
 * Draws one save slot: the shared slot backdrop and `plate`, both placed
 * relative to `frame`, and `frame` itself. The selected slot draws at full
 * size and colour; the others shrink about the frame's centre and are
 * tinted. An occupied slot then shows its localized "Play Time" label
 * with an H:MM readout and its "Money" label with the amount; an empty one
 * shows the localized "NEW" label. `unused0` is never read.
 */
static void DrawSaveSlotBox(FloatUvRect *frame, FloatUvRect *plate, f32 depth, s32 unused0, BOOL isSelected,
                            SaveSlotData *slot) {
    char buf[40];
    FloatUvRect backdrop;
    FloatUvRect scaled;
    FloatUvRect placed;
    f32 pivot[2];
    f32 scale;
    u32 tint;

    pivot[0] = (frame->x0 + frame->x1) / 2.0f;
    pivot[1] = (frame->y0 + frame->y1) / 2.0f;
    scale = 1.0f;
    if (!isSelected) {
        scale = 0.9f;
        tint = 0xE6E6FFFF;
    } else {
        tint = 0xFFFFFFFF;
    }

    BindTexture(g_saveSlotSelectState->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    PlaceFloatUvRect(&backdrop, &kSaveSlotRects.backdrop, frame->x0, frame->y0);
    if (1.0f != scale) {
        ScaleFloatUvRect(&backdrop, pivot, scale);
    }
    DrawColoredFloatUvRectQuad(&backdrop, tint, 1.0f + depth);

    if (1.0f == scale) {
        DrawColoredFloatUvRectQuad(frame, tint, depth);
    } else {
        scaled = *frame;
        ScaleFloatUvRect(&scaled, pivot, scale);
        DrawColoredFloatUvRectQuad(&scaled, tint, depth);
    }

    PlaceFloatUvRect(&placed, plate, frame->x0, frame->y0);
    if (1.0f != scale) {
        ScaleFloatUvRect(&placed, pivot, scale);
    }
    DrawColoredFloatUvRectQuad(&placed, tint, depth);

    {
        FontAtlasContext *font = g_activeFontAtlas;
        s32 language = g_gameSettings.language;
        f32 labelY;

        GetFontTextureSlot(font)->defaultChanColor.packed = 0xFFFFFFFF;
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGB, GX_RGB8, 0);
        BindTexture(font->textureId);
        SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
        SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);

        if (slot->kdMagic == SAVE_SLOT_MAGIC_KD) {
            u32 minutes = slot->playSeconds / 60;

            labelY = 75.0f + frame->y0;
            DrawText(scale, pivot[0], labelY, g_saveSlotLabels[language][0], 0x7DFFFF);
            sprintf(buf, "%3d:%02d", minutes / 60, minutes % 60);
            DrawText(scale, pivot[0], 25.0f + labelY, buf, 0x7DFFFF);

            labelY = 1.3e+02f + frame->y0;
            DrawText(scale, pivot[0], labelY, g_saveSlotLabels[language][1], 0x7DFFFF);
            sprintf(buf, "%6d", slot->money);
            DrawText(scale, pivot[0], 25.0f + labelY, buf, 0x7DFFFF);
        } else {
            DrawText(scale, pivot[0], 75.0f + frame->y0, g_saveSlotEmptyLabels[language], 0x7DFFFF);
        }
    }
}

/* Tiles the scrolling backdrop over the screen. */
static inline void DrawScrollingBackdrop(SaveSlotSelectState *state) {
    s32 x;
    s32 phase;
    TexturedRect tile;
    s32 y;
    s32 xScroll;

    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetPosS16TexVtxFormat();
    FlushChannelState();

    phase = state->bgScrollPhase;
    tile = kSaveSlotSelectBgTile;
    xScroll = phase % 128;
    for (y = -(phase % 64); y < 0x1E0; y += 0x40) {
        for (x = xScroll - 0x80; x < 0x280; x += 0x80) {
            tile.x0 = x;
            tile.y0 = y;
            tile.x1 = x + 0x80;
            tile.y1 = y + 0x40;
            DrawQuad(&tile, 0x7D0);
        }
    }
}

/**
 * @note Address: 0x8009AA44
 * @note Size: 0x5B8
 *
 * Draws the save slot select screen: a vertical gradient over the whole
 * screen, the scrolling tiled background, the four slots
 * (DrawSaveSlotBox, the cursor's slot highlighted), the fixed decorations
 * with either the play or the delete prompt set, and, when the cursor's
 * slot is in use, a badge for each rival it has beaten (nonzero rivalWins)
 * from the fourth on, eight to a row.
 */
void DrawSaveSlotSelectScreen(SaveSlotSelectState *state) {
    u32 gradTop;
    u32 gradBottom;
    GXColor *top = (GXColor *) &gradTop;
    GXColor *bottom = (GXColor *) &gradBottom;
    s32 i;

    SetFontAtlas(0);
    gradBottom = 0x33A5CBFF;
    gradTop = 0xA1D8E1FF;

    BindTexture(NO_TEXTURE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, FALSE);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetTexCoordGenCount(0);
    SetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 1);
    GXColor4u8(top->r, top->g, top->b, top->a);
    GXPosition3s16(0x280, 0, 1);
    GXColor4u8(top->r, top->g, top->b, top->a);
    GXPosition3s16(0x280, 0x1E0, 1);
    GXColor4u8(bottom->r, bottom->g, bottom->b, bottom->a);
    GXPosition3s16(0, 0x1E0, 1);
    GXColor4u8(bottom->r, bottom->g, bottom->b, bottom->a);
    GXEnd();

    BindTexture(state->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, TRUE);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);
    DrawScrollingBackdrop(state);

    DrawSaveSlotBox(&kSaveSlotRects.boxes[0][0], &kSaveSlotRects.boxes[0][1], 1.9e+03f, 0, state->cursor == 0,
                    &g_saveDataBuffer.slots[0]);
    DrawSaveSlotBox(&kSaveSlotRects.boxes[1][0], &kSaveSlotRects.boxes[1][1], 1.9e+03f, 0, state->cursor == 1,
                    &g_saveDataBuffer.slots[1]);
    DrawSaveSlotBox(&kSaveSlotRects.boxes[2][0], &kSaveSlotRects.boxes[2][1], 1.9e+03f, 0, state->cursor == 2,
                    &g_saveDataBuffer.slots[2]);
    DrawSaveSlotBox(&kSaveSlotRects.boxes[3][0], &kSaveSlotRects.boxes[3][1], 1.9e+03f, 0, state->cursor == 3,
                    &g_saveDataBuffer.slots[3]);

    BeginS16TexQuads(state->textures[0].boundIndex);

    DrawQuad(&kSaveSlotSelectDecor[11], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[10], 0x4B0);
    DrawQuad(&kSaveSlotSelectDecor[3], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[2], 0x4B0);
    DrawQuad(&kSaveSlotSelectDecor[7], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[6], 0x4B0);
    DrawQuad(&kSaveSlotSelectDecor[17], 0x708);
    DrawQuad(&kSaveSlotSelectDecor[16], 0x4B0);
    if (state->deleteMode == 0) {
        DrawQuad(&kSaveSlotSelectDecor[0], 0x4B0);
        DrawQuad(&kSaveSlotSelectDecor[5], 0x708);
        DrawQuad(&kSaveSlotSelectDecor[4], 0x4B0);
    } else {
        DrawQuad(&kSaveSlotSelectDecor[1], 0x44C);
        DrawQuad(&kSaveSlotSelectDecor[9], 0x708);
        DrawQuad(&kSaveSlotSelectDecor[8], 0x4B0);
    }
    FlushChannelState();

    if (g_saveDataBuffer.slots[state->cursor].kdMagic == SAVE_SLOT_MAGIC_KD) {
        SaveSlotData *slot = &g_saveDataBuffer.slots[state->cursor];
        s32 shown;

        for (i = shown = 0; i < 18; i++) {
            if (i > 2 && slot->rivalWins[i] != 0) {
                DrawQuadOffsetXY(&kRivalBadgeIcons[i], 0x3E8, ((shown & 7) << 5) + 0x3E,
                                 ((shown >> 3) << 5) + 0x173);
                shown++;
            }
        }
    }

    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, FALSE);
}

/**
 * @note Address: 0x8009AA3C
 * @note Size: 0x8
 *
 * SAVE_SLOT_SELECT_PHASE_HOLD_11: does nothing and stays.
 */
s32 SaveSlotPhaseHold11(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {

    return -1;

}

/**
 * @note Address: 0x8009A9A8
 * @note Size: 0x94
 *
 * Run by InitFrontEndState: clears g_saveDataBuffer, points
 * g_currentSaveSlot at the slot 0x18 bytes into it, and seeds its flags
 * from g_gameSettings.optionFlags (bit 0 set when OSGetSoundMode()
 * returns nonzero), then copies the BGM/SE volumes and controller layout
 * from g_gameSettings.
 */
void ResetSaveData(void) {
    memset(&g_saveDataBuffer, 0, sizeof(SaveDataBuffer));
    g_playTimeSaveSlot = 0;
    g_currentSaveSlot = &g_saveDataBuffer.slots[0];
    g_currentSaveSlot->flags = g_gameSettings.optionFlags;

    if (OSGetSoundMode() != 0) {
        g_currentSaveSlot->flags |= OPTION_FLAG_MONO;
    }

    g_currentSaveSlot->bgmVolume = g_gameSettings.bgmVolume;
    g_currentSaveSlot->seVolume = g_gameSettings.seVolume;
    g_currentSaveSlot->controllerLayout = g_gameSettings.controllerLayout;
}

/**
 * @note Address: 0x8009A8D8
 * @note Size: 0xD0
 *
 * The text-specific render-state prep called right before DrawText in
 * DrawLanguageSelectMenu: looks up a cache slot via
 * GetTextureCacheSlot (given the render-state's +0x1168 field and the
 * active text context's texture ID) and invalidates it (-1), then configures
 * 3 Tev stages and re-binds the active texture. The Tev values here
 * match game/Font.c's own text-setup block exactly -
 * DrawLanguageSelectMenu's own inline Tev setup (for its background
 * quads) legitimately differs, since it's a separate draw pass, not the same
 * setup with a bug (see that file's own comment on
 * DrawFullscreenGradientQuad/this function).
 */
void BindTextRenderState(void) {
    FontAtlasContext *ctx = g_activeFontAtlas;
    DrawItemList *slot = GetTextureCacheSlot(g_renderState.texBindingCache, ctx->textureId);

    slot->defaultChanColor.packed = -1;

    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGB, GX_RGB8, 0);

    BindTexture(ctx->textureId);

    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
}

/**
 * @note Address: 0x8009A59C
 * @note Size: 0x33C
 *
 * DrawText's sibling: draws `text` starting at (`x`, `y`) instead of
 * centred, laid out by LayoutText, and when `scale` isn't 1.0f scales each
 * glyph quad about `pivot` rather than the line's own centre (callers
 * pass the text's centre). `unused` is passed by every caller but never
 * read.
 */
void DrawTextScaledAbout(f32 scale, f32 x, f32 y, f32 unused, f32 *pivot, char *text, s32 colorArg) {
    PackedColor color;
    DrawGlyphParams params;
    FloatRect quad ATTRIBUTE_ALIGN(8);
    GlyphMetric glyphs[256];
    s32 count;
    s32 r, g, b;
    s32 i;

    color.packed = colorArg;

    count = LayoutText(text, glyphs, &params);
    if (count <= 0) {
        return;
    }

    r = KERO_COLOR_BYTES(color.packed)[0];
    g = KERO_COLOR_BYTES(color.packed)[1];
    b = KERO_COLOR_BYTES(color.packed)[2];

    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;

        quad.x0 = x;
        quad.y0 = y;
        quad.x1 = x + advance;
        quad.y1 = y + params.cellHeight;

        if (scale != 1.0f) {
            ScaleFloatRect(&quad, pivot, scale);
        }

        GXPosition3f32(quad.x0, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v);

        GXPosition3f32(quad.x1, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v);

        GXPosition3f32(quad.x1, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v + params.atlasRowHeight);

        GXPosition3f32(quad.x0, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v + params.atlasRowHeight);
        x += advance;
    }
    GXEnd();
}

/**
 * @note Address: 0x8009A1F4
 * @note Size: 0x3A8
 *
 * Draws one line of `text` centered horizontally on `centerX`, with its top
 * edge at `y`: lays it out with LayoutTextLine, then emits one textured,
 * colored GX_QUADS quad per glyph (only the top 3 bytes of `colorArg` are
 * used). When `scale` isn't 1.0f, each quad's corners are scaled about the
 * line's center point {centerX, y + measureCellHeight / 2}, so the whole
 * line grows or shrinks in place; the glyphs' UVs are unaffected.
 */
void DrawText(f32 scale, f32 centerX, f32 y, char *text, s32 colorArg) {
    s32 width;
    PackedColor color;
    f32 pivot[2];
    DrawGlyphParams params;
    FloatRect quad ATTRIBUTE_ALIGN(8);
    GlyphMetric glyphs[256];
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 count;
    s32 x;
    s32 r, g, b;
    s32 i;

    color.packed = colorArg;

    count = LayoutTextLine(text, glyphs, &params, &width);

    x = centerX - (width / 2);
    pivot[0] = centerX;
    pivot[1] = y + (atlas->measureCellHeight / 2);

    if (count <= 0) {
        return;
    }

    r = KERO_COLOR_BYTES(color.packed)[0];
    g = KERO_COLOR_BYTES(color.packed)[1];
    b = KERO_COLOR_BYTES(color.packed)[2];

    FlushChannelState();
    GXBegin(GX_QUADS, GX_VTXFMT0, count * 4);

    for (i = 0; i < count; i++) {
        s16 u = glyphs[i].u;
        s16 v = glyphs[i].v;
        s16 advance = glyphs[i].advance;

        quad.x0 = x;
        quad.y0 = y;
        quad.x1 = x + advance;
        quad.y1 = y + params.cellHeight;
        x += advance;

        if (scale != 1.0f) {
            ScaleFloatRect(&quad, pivot, scale);
        }

        GXPosition3f32(quad.x0, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v);

        GXPosition3f32(quad.x1, quad.y0, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v);

        GXPosition3f32(quad.x1, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u + advance * params.atlasCellWidth, v + params.atlasRowHeight);

        GXPosition3f32(quad.x0, quad.y1, 1.0f);
        GXColor3u8(r, g, b);
        GXTexCoord2s16(u, v + params.atlasRowHeight);
    }
    GXEnd();
}

/**
 * @note Address: 0x8009A02C
 * @note Size: 0x1C8
 *
 * The confirmation popup's owner hook (PadTriggerPopupCallback). It lets the
 * popup handle its input (op 2) and draws it in place of the kind's draw
 * function (op 3): each item is a framed row from resource slot 8's texture,
 * 0x28 pixels below the previous one, with the highlighted row's frame and
 * text colour.
 */
s32 MemoryCardConfirmPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    s32 i;
    s32 x;
    s32 y;
    s32 rowY;

    if (op == 2) {
        return 0;
    }
    if (op == 3) {
        x = record->pos.x;
        y = record->pos.y;
        if (IsResourceSlotLoaded(8) == 0) {
            LoadTextureCacheEntry(GetResourceSlot(8), 1, DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND);
        }
        SetFontAtlas(0);
        for (i = 0; i < record->itemCount; i++) {
            rowY = y + i * 0x28;
            BeginS16TexQuads(GetResourceSlotBinding(8));
            if (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetXY(&kConfirmPopupRowRects[0], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[1], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[2], 1, x, rowY);
            } else {
                DrawQuadOffsetXY(&kConfirmPopupRowRects[3], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[4], 1, x, rowY);
                DrawQuadOffsetXY(&kConfirmPopupRowRects[5], 1, x, rowY);
            }
            DrawTextLine(x + 0x14, y + 0xC + i * 0x28, 0x12, record->items[i].text,
                         (record->items[i].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        }
    }
    return 1;
}

/**
 * @note Address: 0x80099F2C
 * @note Size: 0x100
 *
 * Opens the Memory Card Manager's two-item confirmation popup (g_confirmPrompts's
 * line pair for the current language) at (`x`, `y`), with item `selected`
 * (0 or 1) highlighted. The popup is already fully open and stays open once
 * answered; MemoryCardConfirmPopupCallback draws it.
 */
PadTriggerPopupRecord *OpenMemoryCardConfirmPopupAt(s32 x, s32 y, s32 selected) {
    return OpenMemoryCardConfirmPopup(x, y, selected);
}

/**
 * @note Address: 0x80099D54
 * @note Size: 0x1D8
 *
 * A general render-state-reset-and-draw primitive, not language-select
 * specific: unbinds the current texture, resets a handful of render/
 * slot/channel/Tev options, then draws a full-screen (640x480) untextured
 * quad in immediate mode with a top-to-bottom color gradient - the top 2
 * vertices get `colorTop`, the bottom 2 get `colorBottom` (each a packed
 * 0xRRGGBBAA word, read back byte by byte from the stack). Called from
 * DrawLanguageSelectMenu as `(0xFF, 0xFF)`.
 */
void DrawFullscreenGradientQuad(s32 colorTop, s32 colorBottom) {
    u8 *top = KERO_COLOR_BYTES(colorTop);
    u8 *bottom = KERO_COLOR_BYTES(colorBottom);

    BindTexture(NO_TEXTURE);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, FALSE);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetTexCoordGenCount(0);
    SetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 1);
    GXColor4u8(top[0], top[1], top[2], top[3]);
    GXPosition3s16(0x280, 0, 1);
    GXColor4u8(top[0], top[1], top[2], top[3]);
    GXPosition3s16(0x280, 0x1E0, 1);
    GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
    GXPosition3s16(0, 0x1E0, 1);
    GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
    GXEnd();
}

/**
 * @note Address: 0x80099CA0
 * @note Size: 0xB4
 *
 * Draws a scrolling tiled grid of quads covering the full 640x480
 * screen: `uv`'s texture coords are shared by every tile (only
 * x0/y0/x1/y1 vary per tile), each tile is `tileW`x`tileH` screen
 * pixels, and `span` is a scroll-phase value - the grid's starting
 * X/Y are `span % tileW`/`-(span % tileH)`, so incrementing `span`
 * over time scrolls the whole pattern smoothly without repositioning
 * individual tiles. The inner loop starts an extra fixed 0x80 (128px)
 * further left than the phase alone requires, guaranteeing the
 * leftmost column starts off-screen so no gap shows at the left edge.
 */
void DrawTiledScrollBackground(TexturedRect *uv, s32 depth, s32 span, s32 tileW, s32 tileH) {
    TexturedRect rect = *uv;
    s32 y0 = -(span % tileH);
    s32 x;
    s32 y;
    s32 x0 = span % tileW;

    for (y = y0; y < 0x1E0; y += tileH) {
        for (x = x0 - 0x80; x < 0x280; x += tileW) {
            rect.x0 = x;
            rect.y0 = y;
            rect.x1 = x + tileW;
            rect.y1 = y + tileH;
            DrawQuad(&rect, depth);
        }
    }
}
