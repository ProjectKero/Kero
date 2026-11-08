#include <dolphin/types.h>
#include <string.h>
#include <dolphin/pad.h>

#include "game/ByteSwap.h"
#include "game/main.h"
#include "game/TextureCatalog.h"
#include "game/GameSettings.h"
#include "game/GameSystem.h"
#include "game/FrontEnd.h"
#include "game/Font.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/SaveSlotSelect.h"
#include "game/Quads.h"
#include "game/PadTriggerPopup.h"
#include "game/LocalizedText.h"
#include "game/LanguageMenu.h"
#include "game/SetLanguageStringTables.h"
#include "game/TextureCacheEntry.h"
#include "game/GameState.h"
#include "game/ScreenFade.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SoundPlayback.h"
#include "game/FrontEndState.h"
#include "game/ResourceSlotTable.h"
#include "game/WidgetRecords.h"
#include "game/AttractMode.h"
#include "game/FadeState.h"
#include "game/Color4f.h"
#include "game/TextWindow.h"
#include "game/TrigPoly.h"
#include "game/Movie.h"
#include "game/HelpPopup.h"
#include "game/AssetTables.h"
#include "game/StreamBuffer.h"
#include "game/LoadLevelThread.h"
#include "doom/z_zone.h"
#include "game/GameHeap.h"
#include "game/Scene.h"
#include "game/LevelTransitionParams.h"
#include "game/MathConstants.h"
#include <dolphin/gx/GXEnum.h>
#include "game/DrawItemList.h"
#include "musyx/musyx.h"
#include "game/ScaleFloatUvRect.h"
#include "game/VertexFormats.h"
#include "game/AlphaBlend.h"
#include "game/SfxIds.h"

/* A front-end phase, called each frame with the front-end state, the pad
 * and the frame time; returns the phase to switch to, or -1 to stay. */
typedef s32 (*FrontEndPhaseHandler)(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

/* The front end's (GAME_STATE_FRONT_END's) phase: an index into
 * g_frontEndPhaseHandlers. Each tick UpdateFrontEndState calls the
 * current phase's handler and moves to the phase it returns (-1 stays).
 * Stored as a u8 (FrontEndState.phase/.prevPhase). */
typedef enum FrontEndPhase {
    FRONT_END_PHASE_LOAD_SEQUENCE = 0,           /* RunFrontEndLoadSequence: the asset-streaming load into the title screen */
    FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN = 1, /* FrontEndForwardToTitleScreen; no handler returns 1 */
    FRONT_END_PHASE_TITLE_SCREEN = 2,            /* UpdateTitleScreenState: "press START", with the attract-mode timeout */
    FRONT_END_PHASE_MAIN_MENU = 3,               /* UpdateMainMenuState: Start a game / Delete a saved game / Options */
    FRONT_END_PHASE_OPTIONS_MENU = 4,            /* UpdateSoundOptionsMenu */
    FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD = 5, /* FrontEndAwaitSaveSlotSelectLoad: waits out the load into save-slot select/delete */
    FRONT_END_PHASE_FIRST_BOOT = 6,              /* FrontEndFirstBoot: sets the default language on a genuine first boot */
    FRONT_END_PHASE_ENTRY = 7,                   /* FrontEndEntry: the first phase; loads title%s.cat and picks the next phase */
    FRONT_END_PHASE_LANGUAGE_SETTING = 8,        /* UpdateLanguageSettingScreen: the Options menu's language screen */
    FRONT_END_PHASE_IDLE = 9                     /* FrontEndIdle: always stays */
} FrontEndPhase;

FrontEndState *g_frontEndState;

/* The front end's phases, in FrontEndPhase order. UpdateFrontEndState runs
 * g_frontEndPhaseHandlers[item->phase] each tick and moves to whatever phase
 * the handler returns (-1 = stay). InitFrontEndState starts at FRONT_END_PHASE_ENTRY
 * (FrontEndEntry), which picks the next phase from g_prevGameStateIndex.
 * The main menu (FRONT_END_PHASE_MAIN_MENU) has three items: "Start a game" (cursor 0),
 * "Delete a saved game" (cursor 1) and "Options" (cursor 2). */
FrontEndPhaseHandler g_frontEndPhaseHandlers[10] = {
    RunFrontEndLoadSequence, /* FRONT_END_PHASE_LOAD_SEQUENCE */
    FrontEndForwardToTitleScreen, /* FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN */
    UpdateTitleScreenState, /* FRONT_END_PHASE_TITLE_SCREEN */
    UpdateMainMenuState, /* FRONT_END_PHASE_MAIN_MENU */
    UpdateSoundOptionsMenu, /* FRONT_END_PHASE_OPTIONS_MENU */
    FrontEndAwaitSaveSlotSelectLoad, /* FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD */
    FrontEndFirstBoot, /* FRONT_END_PHASE_FIRST_BOOT */
    FrontEndEntry, /* FRONT_END_PHASE_ENTRY */
    UpdateLanguageSettingScreen, /* FRONT_END_PHASE_LANGUAGE_SETTING */
    FrontEndIdle, /* FRONT_END_PHASE_IDLE */
};

TexturedRect g_frontEndBackgroundRect = {0, 0, 512, 480, 0, 0, 16384, 15360};

TexturedRect g_frontEndMenuRects[10] = {
    {512, 0, 640, 480, 0, 0, 4096, 15360},
    {515, 420, 611, 452, 13312, 0, 16384, 1024},
    {22, 351, 310, 391, 4096, 0, 13312, 1280},
    {22, 351, 310, 391, 4096, 1280, 13312, 2560},
    {35, 355, 299, 387, 4096, 2560, 12544, 3584},
    {35, 355, 299, 387, 4096, 3584, 12544, 4608},
    {35, 387, 299, 419, 4096, 4608, 12544, 5632},
    {35, 387, 299, 419, 4096, 5632, 12544, 6656},
    {35, 419, 299, 451, 4096, 6656, 12544, 7680},
    {35, 419, 299, 451, 4096, 7680, 12544, 8704},
};

FloatUvRect g_frontEndTitleBox = {27.0f, 378.0f, 307.0f, 418.0f, {0x1000, 0x2200, 0x3300, 0x2700}};

TexturedRect g_frontEndLoadingRectEarly = {192, 144, 448, 336, 0, 0, 16384, 16384};

TexturedRect g_frontEndLoadingRectLate = {192, 112, 448, 368, 0, 0, 16384, 16384};

TexturedRect g_languageSelectBgRects[2] = {
    {202, 46, 442, 94, 0, 0, 7680, 3072},
    {202, 46, 442, 94, 7680, 3072, 15360, 6144},
};

TexturedRect g_languageSelectCursorRects[4] = {
    {250, 180, 410, 220, 0, 6144, 5120, 8704},
    {250, 180, 410, 220, 0, 8704, 5120, 11264},
    {244, 258, 404, 298, 5120, 11264, 10240, 13824},
    {244, 258, 404, 298, 5120, 13824, 10240, 16384},
};

TexturedRect g_languageSelectChoiceRects[2] = {
    {-203, -176, -139, -136, 14336, 13824, 16384, 16384},
    {-203, -266, -139, -226, 12288, 13824, 14336, 16384},
};

TexturedRect g_languageSelectDecorRects[4] = {
    {64, 385, 88, 449, 15360, 0, 16128, 4096},
    {552, 385, 576, 449, 15360, 4096, 16128, 8192},
    {88, 385, 553, 449, 16128, 0, 16384, 4096},
    {10, 10, 74, 50, 16128, 0, 16384, 4096},
};

TexturedRect g_bootSplashRect = {192, 208, 448, 272, 0, 0, 16384, 16384};

TexturedRect g_soundOptionsRects[49] = {
    {0, 0, 128, 64, 12288, 11520, 16384, 13568},
    {180, 28, 460, 76, 768, 11264, 9728, 12800},
    {27, 346, 91, 482, 14336, 2816, 16384, 7168},
    {91, 346, 603, 434, 0, 0, 16384, 2816},
    {78, 99, 262, 139, 0, 4608, 5888, 5888},
    {78, 147, 262, 187, 5888, 4608, 11776, 5888},
    {78, 195, 262, 235, 0, 5888, 5888, 7168},
    {78, 243, 262, 283, 5888, 5888, 11776, 7168},
    {78, 291, 262, 331, 7168, 8448, 13056, 9728},
    {317, 142, 573, 190, 8192, 0, 16384, 1536},
    {317, 142, 573, 190, 0, 0, 8192, 1536},
    {317, 190, 573, 238, 8192, 0, 16384, 1536},
    {317, 190, 573, 238, 0, 0, 8192, 1536},
    {325, 99, 437, 139, 11776, 4608, 15360, 5888},
    {325, 99, 437, 139, 11776, 5888, 15360, 7168},
    {453, 99, 565, 139, 0, 7168, 3584, 8448},
    {453, 99, 565, 139, 3584, 7168, 7168, 8448},
    {330, 148, 362, 180, 15360, 4608, 16384, 5632},
    {330, 148, 362, 180, 15360, 5632, 16384, 6656},
    {330, 196, 362, 228, 15360, 4608, 16384, 5632},
    {330, 196, 362, 228, 15360, 5632, 16384, 6656},
    {325, 243, 437, 283, 7168, 7168, 10752, 8448},
    {325, 243, 437, 283, 10752, 7168, 14336, 8448},
    {453, 243, 565, 283, 0, 8448, 3584, 9728},
    {453, 243, 565, 283, 3584, 8448, 7168, 9728},
    {340, 289, 380, 329, 14336, 7168, 15616, 8448},
    {340, 289, 380, 329, 12544, 9728, 13824, 11008},
    {426, 289, 466, 329, 13056, 8448, 14336, 9728},
    {426, 289, 466, 329, 13824, 9728, 15104, 11008},
    {512, 289, 552, 329, 14336, 8448, 15616, 9728},
    {512, 289, 552, 329, 15104, 9728, 16384, 11008},
    {108, 363, 244, 411, 4608, 13312, 8960, 14848},
    {288, 363, 436, 411, 0, 14848, 4736, 16384},
    {467, 362, 571, 410, 8960, 12288, 12288, 13824},
    {166, 422, 326, 454, 6912, 12800, 12032, 13824},
    {381, 422, 477, 454, 3840, 12800, 6912, 13824},
    {62, 94, 278, 142, 0, 1536, 6912, 3072},
    {62, 94, 278, 142, 6912, 1536, 13824, 3072},
    {317, 94, 445, 142, 0, 3072, 4096, 4608},
    {317, 94, 445, 142, 4096, 3072, 8192, 4608},
    {317, 238, 445, 286, 0, 3072, 4096, 4608},
    {317, 238, 445, 286, 4096, 3072, 8192, 4608},
    {317, 286, 405, 334, 8192, 3072, 11008, 4608},
    {317, 286, 405, 334, 11008, 3072, 13824, 4608},
    {52, 341, 564, 421, 0, 13824, 16384, 16384},
    {564, 341, 588, 421, 0, 11264, 768, 13824},
    {102, 358, 238, 406, 0, 9728, 4352, 11264},
    {282, 358, 426, 406, 4352, 9728, 8960, 11264},
    {462, 358, 574, 406, 8960, 9728, 12544, 11264},
};

TexturedRect g_controllerIconRects[8] = {
    {0, 0, 32, 24, 13824, 1536, 14848, 2304},
    {0, 0, 32, 24, 13824, 2304, 14848, 3072},
    {0, 0, 32, 24, 13824, 3072, 14848, 3840},
    {0, 0, 32, 24, 13824, 3840, 14848, 4608},
    {0, 0, 32, 24, 14848, 1536, 15872, 2304},
    {0, 0, 32, 24, 14848, 2304, 15872, 3072},
    {0, 0, 32, 24, 14848, 3072, 15872, 3840},
    {0, 0, 32, 24, 14848, 3840, 15872, 4608},
};

u8 g_controllerIconIndices[3][6] = {
    {3, 0, 5, 2, 1, 4},
    {2, 0, 5, 3, 1, 4},
    {3, 6, 5, 2, 7, 4},
};

s16 g_controllerIconPositions[6][2] = {
    {70, 358}, {250, 358}, {430, 358}, {70, 380}, {250, 380}, {430, 380},
};

/* Moves an options row's highlight `*scale` up toward 1 by `step`. */
static inline void GrowHighlight(f32 *scale, f32 step) {
    f32 v = *scale;

    if (v < 1.0f) {
        v += step;
        if (v > 1.0f) {
            v = 1.0f;
        }
        *scale = v;
    }
}

/* Moves an options row's highlight `*scale` down toward 0 by `step`. */
static inline void ShrinkHighlight(f32 *scale, f32 step) {
    f32 v = *scale;

    if (v > 0.0f) {
        v -= step;
        if (v < 0.0f) {
            v = 0.0f;
        }
        *scale = v;
    }
}

static void StepHighlight(f32 *scale, BOOL on, f32 step);

static void ScaleBoxAboutCenterAndDraw(FloatUvRect *box, f32 scale);

static void DrawPulsingTitleBox(FrontEndState *item, FloatUvRect *boxSrc);

/* The opaque background-quad pair every FRONT_END_PHASE_TITLE_SCREEN/FRONT_END_PHASE_MAIN_MENU/FRONT_END_PHASE_OPTIONS_MENU/FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD draw case below
 * starts with - title%s.cat sub-images entries[2] and entries[3], loaded by
 * FrontEndEntry. This is the title-screen background, shared by every
 * front-end screen that shows it (title prompt, main menu, options,
 * save-slot-select-await). */
static inline void DrawFrontEndBackground(FrontEndState *item) {
    BeginS16TexQuads(item->entries[2].boundIndex);
    DrawQuad(&g_frontEndBackgroundRect, 0x64);

    BindTexture(item->entries[3].boundIndex);
    FlushChannelState();
    DrawQuad(&g_frontEndMenuRects[0], 0x64);
}

/* One of the interactive main menu's 3 items (0/1/2) - the icon graphic
 * itself (DrawQuadOffsetY) picked from a
 * dim/highlighted row pair (g_frontEndMenuRects[2]/[3]) based on whether
 * `item->cursor==index`,
 * then shifted down by `index*0x20` to reach that item's own row. */
static inline void DrawMenuItemIcon(FrontEndState *item, s32 index) {
    DrawQuadOffsetY(&g_frontEndMenuRects[2 + (item->cursor == index)], 0x64, index * 0x20);
}

/* The same item's own highlight/selection box, a separate decorative quad
 * (a different row pair per item, `4+2*index` vs `+1` when selected). */
static inline void DrawMenuItemBox(FrontEndState *item, s32 index) {
    DrawQuad(&g_frontEndMenuRects[4 + 2 * index + (item->cursor == index)], 0x32);
}

/* The interactive 3-item cursor list itself - shared verbatim by FRONT_END_PHASE_MAIN_MENU
 * (the main menu) and FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD (the save-slot-select-await gate, when it was
 * entered from the main menu rather than the title screen - see
 * DrawAwaitSaveSlotSelectLoadBackground). */
static inline void DrawMenuItemList(FrontEndState *item) {
    DrawQuad(&g_frontEndMenuRects[1], 0x64);
    DrawMenuItemIcon(item, 0);
    DrawMenuItemIcon(item, 1);
    DrawMenuItemIcon(item, 2);
    DrawMenuItemBox(item, 0);
    DrawMenuItemBox(item, 1);
    DrawMenuItemBox(item, 2);
}

/* FRONT_END_PHASE_LOAD_SEQUENCE (RunFrontEndLoadSequence) draw case - the loading screen,
 * crossfading between title%s.cat sub-images entries[0] and entries[1]
 * (not the pair every later phase's background uses), keyed by the 0-14
 * step counter FRONT_END_PHASE_LOAD_SEQUENCE's update handler advances (FrontEndState.initialized,
 * used here as the loading sequence's step, not an "initialized" flag). */
static inline void DrawLoadingScreenBackground(FrontEndState *item) {
    /* The fullscreen gradient quad draws during the later half of the
     * loading sequence (step >= 5, while entries[1] is bound). */
    if (item->initialized >= 5) {
        DrawFullscreenGradientQuad(-1, -1);
    }

    if (item->initialized < 5) {
        BindTexture(item->entries[0].boundIndex);
    } else if (item->initialized < 10) {
        BindTexture(item->entries[1].boundIndex);
    }

    SetPosS16TexVtxFormat();
    FlushChannelState();

    if (item->initialized < 5) {
        DrawQuad(&g_frontEndLoadingRectEarly, 1);
    } else {
        DrawQuad(&g_frontEndLoadingRectLate, 1);
    }
}

/* FRONT_END_PHASE_TITLE_SCREEN (UpdateTitleScreenState) draw case - the
 * "PRESS START" title screen: the shared background pair plus the
 * sinusoidally pulsing box, every frame (unlike FRONT_END_PHASE_MAIN_MENU's one-frame copy
 * of the same box below). */
static inline void DrawTitleScreenBackground(FrontEndState *item) {
    DrawFrontEndBackground(item);
    DrawPulsingTitleBox(item, &g_frontEndTitleBox);
}

/* FRONT_END_PHASE_MAIN_MENU (UpdateMainMenuState) draw case - the
 * interactive 3-item cursor menu. On the very first frame after entering
 * (`initialized==0`, reset by the outer dispatcher on every phase change),
 * draws ONE final pose of the SAME pulsing box using whatever `promptScale`
 * was left over from FRONT_END_PHASE_TITLE_SCREEN (frozen, not reset across the transition -
 * see UpdateTitleScreenState's comment) instead of the cursor list;
 * every frame after that draws the interactive list. So the title screen
 * and main menu look the same on that first frame: the same background and
 * the same mid-pulse box, frozen. */
static inline void DrawMainMenuBackground(FrontEndState *item) {
    s32 initializedFlag = (item->initialized != 0);

    DrawFrontEndBackground(item);

    if (!initializedFlag) {
        DrawPulsingTitleBox(item, &g_frontEndTitleBox);
    } else {
        DrawMenuItemList(item);
    }
}

/* FRONT_END_PHASE_OPTIONS_MENU (UpdateSoundOptionsMenu, OptionsMenu) draw case - on
 * entry only, draws the shared background + the interactive 3-item menu
 * list (not the pulsing title box, unlike FRONT_END_PHASE_MAIN_MENU's entry frame); every
 * frame after that defers to the Options menu's own draw routine
 * (DrawSoundOptionsMenu, game/FrontEnd.c), which draws its own
 * background from entries[4]. */
static inline void DrawOptionsBackground(FrontEndState *item) {
    if (item->initialized == 0) {
        DrawFrontEndBackground(item);
        DrawMenuItemList(item);
    } else {
        DrawSoundOptionsMenu(item);
    }
}

/* FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD (FrontEndAwaitSaveSlotSelectLoad) draw case: the background shown
 * while waiting for the ScreenFadeOverlay timer that gates entry into
 * GAME_STATE_SAVE_SLOT_SELECT/GAME_STATE_SAVE_SLOT_DELETE (see
 * FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD and DrawSaveSlotSelectScreen for the save-slot-select
 * screen's own draw routines, which run once the timer completes).
 *
 * The `prevPhase == 0xa` (10) early-out never fires: `prevPhase` is only
 * ever a copy of an earlier `phase` (UpdateFrontEndState sets it before
 * every phase change), and there is no FrontEndPhase 10.
 *
 * The title-box branch never draws either: the only way into
 * FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD is the main menu
 * (UpdateMainMenuState), so `prevPhase` is always FRONT_END_PHASE_MAIN_MENU
 * here and only DrawMenuItemList draws. */
static inline void DrawAwaitSaveSlotSelectLoadBackground(FrontEndState *item, u8 prevPhase) {
    if (prevPhase == 0xa) {
        return;
    }

    DrawFrontEndBackground(item);

    if (prevPhase != FRONT_END_PHASE_MAIN_MENU) {
        DrawPulsingTitleBox(item, &g_frontEndTitleBox);
    } else {
        DrawMenuItemList(item);
    }
}

/* FRONT_END_PHASE_LANGUAGE_SETTING (UpdateLanguageSettingScreen)
 * draw case - defers entirely to the real language-select
 * widget draw routine. */
static inline void DrawLanguageSelectBackground(FrontEndState *item) {
    DrawLanguageSelectMenu(&item->languageBgEntry, &item->languageMenu);
}

/**
 * @note Address: 0x80025A30
 * @note Size: 0x130
 *
 * GAME_STATE_FRONT_END (0)'s init handler - see game/GameStates.c's
 * dispatch table. Clears g_levelTransitionParams entirely (the
 * results-screen input data written by several other states'
 * exit handlers - see ExitVsArenaState/ExitVsSetupState), resets the scene,
 * calls FreeAllWidgetRecords/ReleaseAllPadTriggerPopupRecords
 * (the same pair ExitSaveScreenState and ExitJpTitleState call), then
 * ResetSaveData/ResetFontAtlases - the same per-level-entry cleanup
 * sequence as InitGashaponState/InitVsArenaState.
 *
 * Allocates the 0x500-byte FrontEndState (Z_Malloc, zeroed), sets its
 * `phase` to FRONT_END_PHASE_ENTRY, the dispatcher's first phase (see
 * FrontEndPhase), and stores it into g_frontEndState.
 *
 * Finishes by starting a full-screen fade from opaque to transparent black
 * on g_screenFadeOverlay (there is no loading progress bar), configuring
 * pad repeat, and setting g_frameTimeNeedsReset.
 */
void InitFrontEndState(void) {
    void *state;

    memset(&g_levelTransitionParams, 0, sizeof(g_levelTransitionParams));
    ResetScene(g_scene);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetSaveData();
    ResetFontAtlases();

    state = Z_Malloc(0x500);
    memset(state, 0, 0x500);

    StartBootSplashExitFade();

    *(u8 *) state = FRONT_END_PHASE_ENTRY;
    g_frontEndState = state;
    ConfigurePadRepeatState(1, 0xF, 0xA, 5);
    g_frameTimeNeedsReset = 1;
}

/**
 * @note Address: 0x8002599C
 * @note Size: 0x94
 *
 * GAME_STATE_FRONT_END (0)'s exit handler: clears pad slot 1's
 * flags, mutes the ambient sound channel, releases helpOverlayHandle via
 * ReleasePadTriggerPopupRecord if set, frees titleCatBuffer and
 * auxBuffer if set (clearing each), then frees the whole state via
 * Z_Free (no null check on the state itself, unlike sibling exit
 * handlers) and clears the state pointer.
 */
void ExitFrontEndState(void) {
    ClearPadSlotFlags(1);
    SetAmbientSoundChannel(0, 0);
    if (g_frontEndState->helpOverlayHandle != NULL) {
        ReleasePadTriggerPopupRecord(g_frontEndState->helpOverlayHandle);
    }
    FREE_IF_USED(g_frontEndState->titleCatBuffer);
    FREE_IF_USED(g_frontEndState->auxBuffer);
    FREE(g_frontEndState);
}

/**
 * @note Address: 0x80025874
 * @note Size: 0x128
 *
 * FRONT_END_PHASE_ENTRY of g_frontEndPhaseHandlers - the front end's
 * "entry" phase, the first phase InitFrontEndState sets.
 *
 * It loads `title%s.cat` (via the usual
 * SetDvdReadMode/LoadDvdAssetEntry/SetSyncDvdRead LZ-asset-load sequence)
 * and, if the load succeeds, splits the decompressed archive into 5
 * sub-images by reading 6 consecutive u32 offsets packed at the start of
 * the buffer (buf[1..6], a small embedded directory - each image is
 * `buf + offset[i]`..`buf + offset[i+1]`) and registers each one into the
 * texture cache via LoadTextureCacheImage, into `item->entries[0..4]`:
 * entries[0]/[1] feed the loading-screen crossfade, entries[2]/[3] the
 * shared title/menu/options background pair, and entries[4] the Options
 * menu's background (DrawSoundOptionsMenu). The buffer pointer is stored in
 * `item->titleCatBuffer` either way (NULL on a failed load) and freed by
 * ExitFrontEndState.
 *
 * There is no separate g_gameStates entry or front-end phase that is itself a
 * "title screen": this one-time entry phase preloads a shared
 * decoration/background texture set from title%s.cat (the disc ships
 * title_en.cat/title_sp.cat, 362KB/368KB) into the same front-end `item` every
 * later phase reuses.
 *
 * After the load, picks the next phase by `g_prevGameStateIndex`: -1 (first
 * boot) -> FRONT_END_PHASE_LOAD_SEQUENCE (the loading sequence), 0x10 (Attract Mode) -> FRONT_END_PHASE_TITLE_SCREEN
 * (skip straight to the post-confirm delay, i.e. resume in progress), 0x13
 * (Hole Preview) -> FRONT_END_PHASE_OPTIONS_MENU (Options), anything else -> starts ambient
 * channel 0 and enters FRONT_END_PHASE_MAIN_MENU (the main menu).
 */
s32 FrontEndEntry(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    s32 size;
    void *buf;

    SetDvdReadMode(1);
    buf = LoadDvdAssetEntry(&g_titleCatPath, &size);
    KERO_BYTESWAP(TextureCatalog, buf);
    SetSyncDvdRead();

    if (buf != NULL) {
        TextureCatalog *catalog = buf;

        LoadTextureCacheImage(&item->entries[0],
            TextureCatalogImage(catalog, 0), TextureCatalogImageSize(catalog, 0), 0);
        LoadTextureCacheImage(&item->entries[2],
            TextureCatalogImage(catalog, 1), TextureCatalogImageSize(catalog, 1), 0x430);
        LoadTextureCacheImage(&item->entries[3],
            TextureCatalogImage(catalog, 2), TextureCatalogImageSize(catalog, 2), 0x430);
        LoadTextureCacheImage(&item->entries[1],
            TextureCatalogImage(catalog, 3), TextureCatalogImageSize(catalog, 3), 0);
        LoadTextureCacheImage(&item->entries[4],
            TextureCatalogImage(catalog, 4), TextureCatalogImageSize(catalog, 4), 0x430);
    }

    item->titleCatBuffer = buf;

    if (g_prevGameStateIndex == -1) {
        return FRONT_END_PHASE_LOAD_SEQUENCE;
    } else if (g_prevGameStateIndex == GAME_STATE_ATTRACT_MODE) {
        return FRONT_END_PHASE_TITLE_SCREEN;
    } else if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
        return FRONT_END_PHASE_OPTIONS_MENU;
    } else {
        SetAmbientSoundChannel(0, 1);
        return FRONT_END_PHASE_MAIN_MENU;
    }
}

/**
 * @note Address: 0x80024D28
 * @note Size: 0xB4C
 *
 * GAME_STATE_FRONT_END's update. Runs the current phase's
 * handler from g_frontEndPhaseHandlers `tickCount`
 * times, then draws the current phase once.
 *
 * When a handler returns a phase other than the current one, the old phase
 * goes to `prevPhase` and `initialized` and `xHeld` are cleared; each
 * handler reuses `initialized` for its own purpose (a first-frame flag for
 * UpdateMainMenuState, a 0-14 step counter for RunFrontEndLoadSequence).
 *
 * `promptScale` wraps at 24*pi, 24 whole periods of the title pulse's
 * `sin(2x)`, so the pulse's sine argument stays bounded without a visible
 * jump.
 *
 * Holding X (outside FRONT_END_PHASE_FIRST_BOOT) shows the Help overlay: SetupHelpPopupWidget
 * creates it into `helpOverlayHandle` and ReleasePadTriggerPopupRecord frees
 * it on release (ExitFrontEndState frees it the same way).
 *
 * FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN, FRONT_END_PHASE_FIRST_BOOT, FRONT_END_PHASE_ENTRY and FRONT_END_PHASE_IDLE draw nothing.
 */
void UpdateFrontEndState(s32 tickCount) {
    s32 i;
    f32 delta = (g_use60HzUpdate == 0) ? (1.0f / 30.0f) : (1.0f / 60.0f);
    FrontEndState *item = g_frontEndState;
    u8 phase;
    u8 prevPhase;

    {
        f32 promptScale = item->promptScale;
        if (promptScale > (24.0f * PI_F)) {
            item->promptScale = promptScale - (24.0f * PI_F);
        }
    }

    for (i = 0; i < tickCount; i++) {
        u16 angle = item->scrollPhase;
        s32 result;

        angle += 1;
        item->scrollPhase = angle;
        if (angle >= 0x780) {
            item->scrollPhase = 0;
        }

        if (i > 0) {
            g_padStatus = GetPadState(0);
        }

        phase = item->phase;
        result = g_frontEndPhaseHandlers[phase](item, g_padStatus, delta);

        if (result >= 0 && result != item->phase) {
            item->prevPhase = item->phase;
            item->phase = result;
            item->initialized = 0;
            item->xHeld = 0;
        }

        phase = item->phase;
        if (phase != FRONT_END_PHASE_FIRST_BOOT) {
            if (item->xHeld != 0) {
                if (item->helpOverlayHandle == NULL) {
                    s32 mask = (phase == FRONT_END_PHASE_OPTIONS_MENU) ? 6 : 0;
                    item->helpOverlayHandle = SetupHelpPopupWidget(mask, -1, GetResourceSlot(9));
                }
            } else if (item->helpOverlayHandle != NULL) {
                ReleasePadTriggerPopupRecord(item->helpOverlayHandle);
                item->helpOverlayHandle = NULL;
            }
        }

        UpdateActiveWidgetRecords(g_padStatus->trg, delta);
        UpdateActivePadTriggerPopupRecords(delta, g_padStatus->trg);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, delta);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, delta);
        }
    }

    ResetRenderState();
    SetScreenRenderState();

    phase = item->phase;
    switch (phase) {
    case FRONT_END_PHASE_LOAD_SEQUENCE:
        DrawLoadingScreenBackground(item);
        break;
    case FRONT_END_PHASE_TITLE_SCREEN:
        DrawTitleScreenBackground(item);
        break;
    case FRONT_END_PHASE_MAIN_MENU:
        DrawMainMenuBackground(item);
        break;
    case FRONT_END_PHASE_OPTIONS_MENU:
        DrawOptionsBackground(item);
        break;
    case FRONT_END_PHASE_LANGUAGE_SETTING:
        DrawLanguageSelectBackground(item);
        break;
    case FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD:
        prevPhase = item->prevPhase;
        DrawAwaitSaveSlotSelectLoadBackground(item, prevPhase);
        break;
    default:
        break;
    }

    DrawActiveWidgetRecords();
    DrawActivePadTriggerPopupRecords();

    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, FALSE);
    if (item->movie != NULL) {
        DrawMovieFrame(item->movie);
        if (item->textWindow != NULL) {
            DrawTextWindow(item->textWindow);
        }
    }
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, TRUE);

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
 * @note Address: 0x80024C5C
 * @note Size: 0xCC
 *
 * GameBoot's BOOT_STAGE_SPLASH_EXIT handler: starts the
 * full-screen fade from opaque to transparent black on g_screenFadeOverlay
 * once RunBootSequence advances past the boot splash.
 */
void StartBootSplashExitFade(void) {
    AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
    AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_VISUAL, &colorStart.c, &colorEnd.c, 0.5f, 0.5f);
    g_screenFadeOverlay.flags |= SCREEN_FADE_FLAG_STARTED;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
}

/**
 * @note Address: 0x80024BA0
 * @note Size: 0xBC
 *
 * GameBoot's BOOT_STAGE_FINAL_LOAD_FADE handler: arms g_screenFadeOverlay
 * as a fade from transparent to opaque black, the same kind-2 setup as
 * FrontEndAwaitSaveSlotSelectLoad. BOOT_STAGE_FINAL_LOAD then
 * polls its elapsed/duration timer to end the boot sequence. The fade
 * covers the idle language-select menu, which GameBoot draws every
 * frame in every stage but BOOT_STAGE_SPLASH.
 */
void StartBootFinalLoadFade(void) {
    AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 0.0f}};
    AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 1.0f}};

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
}

/**
 * @note Address: 0x80024858
 * @note Size: 0x348
 *
 * FRONT_END_PHASE_LOAD_SEQUENCE: the boot loading screens. Three rounds of: fade in,
 * hold for waits[cursor] seconds (Start skips once a save is loaded),
 * fade out, then fade back in for the next round; after the ninth step it
 * hands over to the title screen.
 */
s32 RunFrontEndLoadSequence(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    f32 waits[3] = {5.0f, 5.0f, 5.0f};

    switch (item->initialized) {
    case 0:
        StartBootSplashExitFade();
        item->cursor = 0;
    case 5:
    case 10:
        item->promptScale = 0.0f;
        item->initialized++;
        break;

    case 1:
        item->promptScale += elapsedSeconds;
        if (item->promptScale > waits[item->cursor]
            || (g_bootSaveLoaded && (pad->held & PAD_BUTTON_START))) {
            item->initialized++;
        }
        break;

    case 6:
    case 11:
        item->promptScale += elapsedSeconds;
        if (item->promptScale > waits[item->cursor]
            || (g_bootSaveLoaded && (pad->held & PAD_BUTTON_START))) {
            item->initialized++;
        }
        break;

    case 2:
    case 7:
    case 12:
        StartBootFinalLoadFade();
        item->initialized++;
    case 3:
    case 8:
    case 13:
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            item->initialized++;
            item->promptScale = 0.0f;
        }
        break;

    case 4:
    case 9:
    case 14:
        item->promptScale += elapsedSeconds;
        if (item->promptScale >= 1.0f) {
            StartBootSplashExitFade();
            if (item->initialized >= 9) {
                return FRONT_END_PHASE_TITLE_SCREEN;
            }
            item->cursor++;
            item->initialized++;
        }
        break;
    }
    return -1;
}

/**
 * @note Address: 0x80024850
 * @note Size: 0x8
 *
 * FRONT_END_PHASE_FORWARD_TO_TITLE_SCREEN of g_frontEndPhaseHandlers:
 * always forwards straight to FRONT_END_PHASE_TITLE_SCREEN
 * (UpdateTitleScreenState's post-confirm delay). No phase is known to
 * enter it.
 */
s32 FrontEndForwardToTitleScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    return FRONT_END_PHASE_TITLE_SCREEN;
}

/* How long the title screen waits for START before attract mode. The port
 * can shorten it for testing. */
#ifdef KERO_PORT
extern f32 g_portTitleIdleSeconds;
#define TITLE_IDLE_SECONDS g_portTitleIdleSeconds
#else
#define TITLE_IDLE_SECONDS 30.0f
#endif

/**
 * @note Address: 0x8002478C
 * @note Size: 0xC4
 *
 * FRONT_END_PHASE_TITLE_SCREEN of g_frontEndPhaseHandlers : the "press START"
 * title screen, shown after the boot loading sequence (RunFrontEndLoadSequence
 * moves here once its step counter reaches 9) and when B backs out of the
 * main menu.
 *
 * `initialized` is cleared by UpdateFrontEndState on every phase change, so
 * it means "just entered this phase". On entry, starts ambient sound
 * channel 0 and resets `promptScale` to 0.
 *
 * Every frame after that, `promptScale` grows by `elapsedSeconds`. The
 * title screen's draw case scales a decorative quad about its centre by
 * `0.05f * sin(2.0f * promptScale) + 1.0f` every frame - the pulsing
 * "Press Start" box. UpdateFrontEndState wraps `promptScale` by 24*pi,
 * keeping the sine's argument bounded on a long idle title screen without
 * a visible jump (24*pi is 24 whole periods of `sin(2x)`).
 *
 * START (pressed this frame) plays SFX_MENU_DECIDE, clears
 * `initialized` (so the pulse restarts from its dimmest point the next time
 * this phase is entered) and returns FRONT_END_PHASE_MAIN_MENU (UpdateMainMenuState).
 * `promptScale` is left as it is, so the main menu's first frame freezes
 * the same box mid-pulse rather than snapping it.
 *
 * If START is not pressed for 30 seconds, this starts a new game itself
 * (ShuffleAttractModeCourses + AdvanceAttractModeCourse) and resets `promptScale`.
 * AdvanceAttractModeCourse is the only function that sets `g_pendingLevelKind = 1`,
 * which game/NowLoadingState.c's router switches on to reach
 * GAME_STATE_ATTRACT_MODE, the single-player, random-shots
 * "DEMO"-watermarked attract loop (see include/game/GameState.h). A on the
 * main menu never comes here, so this 30-second idle timeout (directly,
 * or after the main menu's B) is the only way into attract mode.
 */
s32 UpdateTitleScreenState(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    if (item->initialized == 0) {
        SetAmbientSoundChannel(0, 1);
        item->promptScale = 0.0f;
        item->initialized = 1;
    }

    if (pad->trg & PAD_BUTTON_START) {
        PlayUISound(SFX_MENU_DECIDE);
        item->initialized = 0;
        return FRONT_END_PHASE_MAIN_MENU;
    }

    item->promptScale += elapsedSeconds;
    if (item->promptScale > TITLE_IDLE_SECONDS) {
        ShuffleAttractModeCourses();
        AdvanceAttractModeCourse();
        item->promptScale = 0.0f;
    }

    return -1;
}

/* Grows the highlight of the cursor row in `scales[0..count)` and shrinks
 * the others. */
static inline void StepRowHighlights(FrontEndState *menuState, s32 count, f32 step) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (menuState->cursor == i) {
            GrowHighlight(&menuState->itemScale[i], step);
        }
        if (menuState->cursor != i) {
            ShrinkHighlight(&menuState->itemScale[i], step);
        }
    }
}

/**
 * @note Address: 0x800245C4
 * @note Size: 0x1C4
 *
 * The main menu: B jumps straight to the title screen, A picks the
 * highlighted item (the first two load a save slot, the third opens the
 * options), up and down move the cursor, and each item's highlight eases
 * toward the cursor.
 */
s32 UpdateMainMenuState(FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds) {

    s32 cursorDelta;
    f32 step;

    cursorDelta = 0;

    if (menuState->initialized == 0) {
        menuState->promptScale = 0.0f;
        menuState->xHeld = 0;
        menuState->itemScale[0] = 1.0f;
        menuState->itemScale[1] = menuState->itemScale[2] = 0.0f;
        menuState->cursor = 0;
        menuState->initialized = 1;
    }

    if (pad->held != 0) {
        menuState->promptScale = 0.0f;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* back to the title screen, whatever the cursor (see
         * UpdateTitleScreenState). */
        PlayUISound(SFX_MENU_CANCEL);
        return FRONT_END_PHASE_TITLE_SCREEN;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm the highlighted item. */
        PlayUISound(SFX_MENU_DECIDE);
        return (menuState->cursor < 2) ? FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD : (s32) FRONT_END_PHASE_OPTIONS_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        cursorDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        cursorDelta += 1;
    }

    if (cursorDelta != 0) {
        cursorDelta += menuState->cursor;
        if (cursorDelta >= 0 && cursorDelta < 3) {
            menuState->cursor = cursorDelta;
            PlayUISound(SFX_MENU_CURSOR);
        }
    }

    step = elapsedSeconds * 2.0f;

    StepRowHighlights(menuState, 3, step);

    return -1;
}

/**
 * @note Address: 0x800243EC
 * @note Size: 0x1D8
 *
 * The interactive language-select menu shown right after the boot splash:
 * a 2-way toggle seeded from the current language through the code table
 * {0xFF, 0, 1}, with wraparound, a confirm button and a highlight-scale
 * animation per choice. See LanguageMenuState (game/LanguageMenu.h).
 * Returns 0 while still running, 1 once confirmed.
 *
 * The toggle really is 2-way: the wraparound uses immediate 2s, not a
 * loaded language count, although the asset data carries a full EFIGS
 * preview-sentence table (g_languagePreviewStrings) indexed by `cursor`.
 */
s32 UpdateLanguageSelectMenu(PadSlot *pad, LanguageMenuState *menuState, f32 elapsedSeconds) {
    u8 codes[3] = {0xFF, 0x00, 0x01};
    s32 cursor = menuState->cursor;

    if (menuState->state == LANGUAGE_MENU_NOT_STARTED) {
        cursor = menuState->cursor = codes[g_gameSettings.language];
        menuState->highlightScale = 1.0f;
        menuState->resetValue = 0;
        menuState->choiceScales[0] = 0.0f;
        menuState->choiceScales[1] = 0.0f;
        menuState->state += 1;
    }

    if (menuState->state == LANGUAGE_MENU_CHOOSING) {
        f32 step = 5.0f * elapsedSeconds;
        u32 trg;
        s32 i;

        for (i = 0; i < 2; i++) {
            if (menuState->cursor == i) {
                menuState->choiceScales[i] += step;
            } else {
                menuState->choiceScales[i] -= step;
            }
            if (menuState->choiceScales[i] > 1.0f) {
                menuState->choiceScales[i] = 1.0f;
            }
            if (menuState->choiceScales[i] < 0.0f) {
                menuState->choiceScales[i] = 0.0f;
            }
        }

        trg = pad->trg;
        if (trg & PAD_BUTTON_A) {
            menuState->cursor = cursor;
            menuState->state += 1;
        } else {
            /* Either the D-pad or the stick moves the cursor - see
             * PadSynthDirBits (game/GameSystem.h). */
            if (trg & (PAD_BUTTON_UP | PAD_SYNTH_STICK_UP)) {
                cursor--;
            }
            if (trg & (PAD_BUTTON_DOWN | PAD_SYNTH_STICK_DOWN)) {
                cursor++;
            }
            if (cursor != menuState->cursor) {
                while (cursor < 0) {
                    cursor += 2;
                }
                while (cursor >= 2) {
                    cursor -= 2;
                }
                menuState->cursor = cursor;
            }
        }
    } else if (menuState->state == LANGUAGE_MENU_CONFIRMED) {
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8002420C
 * @note Size: 0x1E0
 *
 * FRONT_END_PHASE_LANGUAGE_SETTING: the Options-menu-reachable "change language" screen, another
 * instance of the UpdateLanguageSelectMenu widget the one-time boot prompt
 * uses (see UpdateLanguageSelectMenu). On confirm, maps the widget's 0/1 cursor
 * through the local {1, 2} codes array into `g_gameSettings.language` -
 * falling back to 1 if the mapped value isn't 1 or 2 - applies it via
 * SetLanguageStringTables, starts a brief "applying" screen-fade overlay,
 * then waits for it to finish before returning to FRONT_END_PHASE_ENTRY
 * (the entry phase). `initialized` is the phase's step (0 = first entry,
 * 1 = selecting, 2 = applying).
 */
s32 UpdateLanguageSettingScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    u8 codes[2] = {1, 2};

    if (item->initialized == 0) {
        item->promptScale = 0.0f;
        item->xHeld = 0;
        item->initialized = 1;
        ConfigurePadRepeatState(1, 0xF, 0x14, 0xF);
    }

    if (item->initialized == 1) {
        if (UpdateLanguageSelectMenu(pad, &item->languageMenu, elapsedSeconds) != 0) {
            s32 mapped = codes[item->languageMenu.cursor];
            if (mapped == GAME_LANGUAGE_ENGLISH || mapped == GAME_LANGUAGE_SPANISH) {
                g_gameSettings.language = mapped;
            } else {
                g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
            }
            SetLanguageStringTables(g_gameSettings.language);
            InitResourceSlotTable();
            ResetWidgetRecordManager(4);
            ResetPadTriggerRecordManager(8);
            StartBootFinalLoadFade();
            item->initialized += 1;
        }
    } else if (item->initialized == 2) {
        ConfigurePadRepeatState(1, 0xF, 0xA, 5);
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            return FRONT_END_PHASE_ENTRY;
        }
    }
    return -1;
}

/**
 * @note Address: 0x80023A8C
 * @note Size: 0x780
 *
 * The sound options menu: B restores the saved settings and leaves (back
 * to Hole Preview when it came from there), A saves the edited ones, up
 * and down move the row cursor, left and right edit the cursor's row
 * (stereo/mono, BGM and SE volume, vibration, controller layout) with
 * live previews. Every frame the rows' and choices' highlights ease
 * toward their targets and the cursor blink advances.
 */
s32 UpdateSoundOptionsMenu(FrontEndState *menuState, PadSlot *pad, f32 elapsedSeconds) {

    s32 rowDelta;
    s32 playSound;

    rowDelta = 0;

    if (menuState->initialized == 0) {
        menuState->xHeld = 0;
        menuState->itemScale[0] = 1.0f;
        menuState->itemScale[1] = menuState->itemScale[2] = menuState->itemScale[3] = menuState->itemScale[4] = 0.0f;
        menuState->stereoMono = (g_gameSettings.optionFlags & OPTION_FLAG_MONO);
        menuState->rumble = ((g_gameSettings.optionFlags >> 2) & 1);
        menuState->bgmVolume = g_gameSettings.bgmVolume;
        menuState->seVolume = g_gameSettings.seVolume;
        menuState->controllerLayout = g_gameSettings.controllerLayout;

        memset(&menuState->stereoMonoScale, 0, 0x24);
        menuState->stereoMonoScale[!menuState->stereoMono] = 1.0f;
        menuState->rumbleScale[!menuState->rumble] = 1.0f;
        menuState->controllerLayoutScale[menuState->controllerLayout] = 1.0f;

        menuState->cursor = 0;
        menuState->blinkPhase = 0;
        menuState->blinkTimer = 0;
        menuState->initialized = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        menuState->xHeld = 1;
        return -1;
    }
    menuState->xHeld = 0;

    if (pad->trg & PAD_BUTTON_B) {
        /* back: re-sync the live audio engine to the still-saved settings
         * (discarding any in-progress row edits, which only ever touched
         * menuState's own copy), then leave - resuming Hole Preview
         * directly if that's genuinely where we came from. */
        SetSoundMode((g_gameSettings.optionFlags & OPTION_FLAG_MONO) ^ 1);
        SetBgmVolume(g_gameSettings.bgmVolume);
        SetSeVolume(g_gameSettings.seVolume);
        PlayUISound(SFX_MENU_CANCEL);
        if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_HOLE_PREVIEW;
            return -1;
        }
        return FRONT_END_PHASE_MAIN_MENU;
    }

    if (pad->trg & PAD_BUTTON_A) {
        /* confirm: commit every edited row into the real settings blob. */
        if (menuState->stereoMono != 0) {
            g_gameSettings.optionFlags |= OPTION_FLAG_MONO;
        } else {
            g_gameSettings.optionFlags &= ~OPTION_FLAG_MONO;
        }
        if (menuState->rumble != 0) {
            g_gameSettings.optionFlags |= OPTION_FLAG_RUMBLE;
        } else {
            g_gameSettings.optionFlags &= ~OPTION_FLAG_RUMBLE;
        }
        g_gameSettings.bgmVolume = menuState->bgmVolume;
        g_gameSettings.seVolume = menuState->seVolume;
        g_gameSettings.controllerLayout = menuState->controllerLayout;
        PlayUISound(SFX_MENU_DECIDE);
        return FRONT_END_PHASE_MAIN_MENU;
    }

    if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
        rowDelta = -1;
    }
    if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
        rowDelta += 1;
    }

    if (rowDelta != 0) {
        rowDelta += menuState->cursor;
        if (rowDelta >= 0 && rowDelta < 5) {
            menuState->blinkPhase = 1;
            menuState->blinkTimer = 0x14;
            menuState->cursor = rowDelta;
            PlayUISound(SFX_MENU_CURSOR);
        }
    } else {
        if (pad->trg & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            rowDelta -= 1;
        }
        if (pad->trg & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            rowDelta += 1;
        }

        if (rowDelta != 0) {
            playSound = -1;
            switch (menuState->cursor) {
            case 0:
                if (rowDelta < 0) {
                    if (menuState->stereoMono == 0) {
                        menuState->stereoMono = 1;
                        SetSoundMode(0);
                        playSound = SFX_MENU_CHANGE;
                    }
                } else if (menuState->stereoMono == 1) {
                    menuState->stereoMono = 0;
                    SetSoundMode(1);
                    playSound = SFX_MENU_CHANGE;
                }
                break;
            case 1:
                if (rowDelta < 0) {
                    if (menuState->bgmVolume != 0) {
                        menuState->bgmVolume -= 1;
                        SetBgmVolume(menuState->bgmVolume);
                        playSound = SFX_MENU_CHANGE;
                    }
                } else if (menuState->bgmVolume < 3) {
                    menuState->bgmVolume += 1;
                    SetBgmVolume(menuState->bgmVolume);
                    playSound = SFX_MENU_CHANGE;
                }
                break;
            case 2:
                if (rowDelta < 0) {
                    if (menuState->seVolume != 0) {
                        menuState->seVolume -= 1;
                        SetSeVolume(menuState->seVolume);
                        playSound = SFX_MENU_CHANGE;
                    }
                } else if (menuState->seVolume < 3) {
                    menuState->seVolume += 1;
                    SetSeVolume(menuState->seVolume);
                    playSound = SFX_MENU_CHANGE;
                }
                break;
            case 3:
                if (rowDelta < 0) {
                    if (menuState->rumble != 1) {
                        playSound = SFX_MENU_CHANGE;
                        menuState->rumble = 1;
                    }
                } else if (menuState->rumble == 1) {
                    playSound = SFX_MENU_CHANGE;
                    menuState->rumble = 0;
                }
                break;
            case 4:
                if (rowDelta < 0) {
                    if (menuState->controllerLayout != CONTROLLER_LAYOUT_A) {
                        playSound = SFX_MENU_CHANGE;
                        menuState->controllerLayout -= 1;
                    }
                } else if (menuState->controllerLayout < 2) {
                    playSound = SFX_MENU_CHANGE;
                    menuState->controllerLayout += 1;
                }
                break;
            }
            if (playSound >= 0) {
                PlayUISound(playSound);
            }
        }
    }

    elapsedSeconds *= 2.0f;

    StepRowHighlights(menuState, 5, elapsedSeconds);

    StepHighlight(&menuState->stereoMonoScale[0], menuState->stereoMono == 1, elapsedSeconds);
    StepHighlight(&menuState->stereoMonoScale[1], menuState->stereoMono == 0, elapsedSeconds);
    StepHighlight(&menuState->rumbleScale[0], menuState->rumble == 1, elapsedSeconds);
    StepHighlight(&menuState->rumbleScale[1], menuState->rumble == 0, elapsedSeconds);
    StepHighlight(&menuState->controllerLayoutScale[0], menuState->controllerLayout == CONTROLLER_LAYOUT_A, elapsedSeconds);
    StepHighlight(&menuState->controllerLayoutScale[1], menuState->controllerLayout == CONTROLLER_LAYOUT_B, elapsedSeconds);
    StepHighlight(&menuState->controllerLayoutScale[2], menuState->controllerLayout == CONTROLLER_LAYOUT_C, elapsedSeconds);

    if (menuState->blinkTimer != 0) {
        if (--menuState->blinkTimer == 0) {
            if (++menuState->blinkPhase > 2) {
                menuState->blinkPhase = 0;
            } else {
                menuState->blinkTimer = 0xF;
            }
        }
    }

    return -1;
}

/**
 * @note Address: 0x80023958
 * @note Size: 0x134
 *
 * FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD of g_frontEndPhaseHandlers
 * (see g_frontEndPhaseHandlers), entered only from UpdateMainMenuState when "Start a
 * game" or "Delete a saved game" is picked. Arms g_screenFadeOverlay as a non-visual timer
 * (SCREEN_FADE_OVERLAY_KIND_TIMER), the same setup as
 * UpdateLanguageSettingScreen's FRONT_END_PHASE_LANGUAGE_SETTING, then waits for that timer to complete
 * before queuing a transition to g_gameStates index 11 or 21 by `cursor` -
 * both indices hold the same init/update/exit handlers
 * (InitSaveSlotSelectState/UpdateSaveSlotSelectState/ExitSaveSlotSelectState).
 * Keeps returning -1 (stay) throughout, including after queuing the
 * transition - the state change happens via MainLoop's pending-transition
 * flag, not this phase's return value.
 */
s32 FrontEndAwaitSaveSlotSelectLoad(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    if (item->initialized == 0) {
        StartBootFinalLoadFade();
        item->initialized = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        switch (item->cursor) {
        case 0:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
            break;
        case 1:
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_DELETE;
            break;
        }
    }

    return -1;
}

/**
 * @note Address: 0x80023928
 * @note Size: 0x30
 *
 * Resets the active language to 1 and refreshes the language string
 * tables to match.
 */
void ResetLanguageToDefault(void) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    SetLanguageStringTables(GAME_LANGUAGE_ENGLISH);
}

/**
 * @note Address: 0x8002391C
 * @note Size: 0xC
 *
 * Returns the selected text language (`g_gameSettings.language`).
 */
s32 GetLanguage(void) {
    return g_gameSettings.language;
}

/**
 * @note Address: 0x800238CC
 * @note Size: 0x50
 *
 * Sets `g_gameSettings.language` to `language` if it's 1 or 2 (English/
 * Spanish), else defaults to 1, then applies it via
 * SetLanguageStringTables.
 */
void SetGameLanguage(s32 language) {
    if (language == GAME_LANGUAGE_ENGLISH || language == GAME_LANGUAGE_SPANISH) {
        g_gameSettings.language = language;
    } else {
        g_gameSettings.language = GAME_LANGUAGE_ENGLISH;
    }
    SetLanguageStringTables(g_gameSettings.language);
}

/**
 * @note Address: 0x800237E8
 * @note Size: 0xE4
 *
 * Boot-splash-screen counterpart of DrawLanguageSelectMenu
 * (DrawLanguageSelectMenu) - called from GameBoot's own stage-0
 * draw branch with the same renderCtx-shaped scratch buffer (texture ID at
 * +8). Same render-state reset sequence
 * (gradient quad, texture bind, render options, channel params, Tev setup,
 * flush) but draws exactly one quad (g_bootSplashRect) instead of the
 * language-menu's animated set - the static boot-splash background image.
 */
void DrawBootSplashBackground(TextureCacheEntry *cache) {
    DrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTexture(cache->boundIndex);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, FALSE);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, GX_BL_SRCALPHA);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, GX_BL_INVSRCALPHA);
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetPosS16TexVtxFormat();
    FlushChannelState();
    DrawQuad(&g_bootSplashRect, 0x64);
}

/**
 * The "Press Start" pulse: `promptScale` (grown every frame by
 * UpdateTitleScreenState while FRONT_END_PHASE_TITLE_SCREEN is showing) drives a
 * `0.05*sin(2*promptScale)+1.0f` scale, applied to `box` about its own
 * center. Drawn every frame by FRONT_END_PHASE_TITLE_SCREEN's title-prompt background (and
 * FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD's "came from the title screen" case), and only on the first
 * frame of FRONT_END_PHASE_MAIN_MENU, which freezes whatever pulse was left over - see
 * DrawMainMenuBackground above.
 */
static void DrawPulsingTitleBox(FrontEndState *item, FloatUvRect *boxSrc) {
    FloatUvRect box = *boxSrc;
    f32 angle = 2.0f * item->promptScale;
    f32 scale = 0.05f * SinPoly(angle) + 1.0f;

    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0); /* blend mode 4 - alpha-blended, unlike the opaque backgrounds below (always mode 3) */
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    ScaleBoxAboutCenterAndDraw(&box, scale);
}

/**
 * @note Address: 0x80023504
 * @note Size: 0x2E4
 *
 * Draws the language-select menu (see UpdateLanguageSelectMenu): each
 * choice's panel and label faded in by its highlight scale, each choice's
 * label graphic (the highlighted one pulsing with highlightScale, both
 * plain while `cursor` is the -1 "not yet set" sentinel), three decoration
 * quads and, once a choice is highlighted, that language's preview
 * sentence from g_languagePreviewStrings.
 */
void DrawLanguageSelectMenu(TextureCacheEntry *cache, LanguageMenuState *menuState) {
    s32 i;
    s32 cursor = menuState->cursor;
    u8 *blobPtr;
    u8 *sub;
    TexturedRect *bgRects;
    TexturedRect *choiceRects;

    DrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTexture(cache->boundIndex);

    blobPtr = (u8 *) g_renderState.drawItemList;
    sub = (u8 *) ((DrawItemList *) blobPtr)->items;
    ((DrawItemRecord *) sub)->alphaRemapTex = 0;
    SetDrawItemList(NULL);
    SetDrawItemList(blobPtr);

    EnableAlphaBlend();
    SetChannelParams(0, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetChannelParams(2, CHANNEL_FIELD_ENABLE | CHANNEL_FIELD_MAT_SRC, 0, GX_SRC_VTX);
    SetPosS16TexVtxFormat();
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    bgRects = g_languageSelectBgRects;
    choiceRects = g_languageSelectChoiceRects;

    {
        for (i = 0; i < 2; i++) {
            u32 highlight;

            DrawColoredQuad(&bgRects[i], 0x64, (u8) (s32) (255.0f * menuState->choiceScales[i]) | 0xFFFFFF00u);
            DrawColoredQuad(&choiceRects[i], 0x64, (u8) (s32) (127.0f * menuState->choiceScales[i] + 128.0f) | 0xFFFFFF00u);

            highlight = (u8) (s32) (255.0f * menuState->highlightScale) | 0xFFFFFF00u;
            if (cursor == -1) {
                DrawColoredQuad(&g_languageSelectCursorRects[i * 2 + 1], 1, 0xFFFFFFFFu);
            } else {
                DrawColoredQuad(&g_languageSelectCursorRects[i * 2 + (i != cursor)], 1, i == cursor ? highlight : 0xFFFFFFFFu);
            }
        }
    }

    DrawColoredQuad(&g_languageSelectDecorRects[0], 0x64, 0xFFFFFFFFu);
    DrawColoredQuad(&g_languageSelectDecorRects[1], 0x64, 0xFFFFFFFFu);
    DrawColoredQuad(&g_languageSelectDecorRects[2], 0x64, 0xFFFFFFFFu);

    if (cursor != -1) {
        SetFontAtlas(0);
        BindTextRenderState();
        DrawText(1.0f, 320.0f, 400.0f, g_languagePreviewStrings[cursor], 0xFFFF);
    }
}

/**
 * Scales `box` about its own center by `scale` and submits it as a single
 * quad via DrawFloatUvRectQuad. Used through DrawPulsingTitleBox by
 * FRONT_END_PHASE_TITLE_SCREEN (title prompt), FRONT_END_PHASE_MAIN_MENU (the
 * main menu's entry frame) and FRONT_END_PHASE_AWAIT_SAVE_SLOT_SELECT_LOAD
 * (save-slot-select-await's "came from the title screen" case).
 *
 * Both corners are scaled about the center with include/game/PsVec.h's
 * ScalePointAboutPivot, the same helper DrawText uses to scale its
 * glyph quads.
 */
static void ScaleBoxAboutCenterAndDraw(FloatUvRect *box, f32 scale) {
    f32 centerX = 0.5f * (box->x0 + box->x1);
    f32 centerY = 0.5f * (box->y0 + box->y1);
    f32 center[2];

    center[0] = centerX;
    center[1] = centerY;

    ScaleFloatUvRect(box, center, scale);

    DrawFloatUvRectQuad(box, 1.0f);
}

/* Moves an options row's highlight `*scale` toward 1 if `on`, else toward 0. */
static void StepHighlight(f32 *scale, BOOL on, f32 step) {
    f32 v = *scale;

    if (on) {
        if (v < 1.0f) {
            v += step;
            if (v > 1.0f) {
                v = 1.0f;
            }
            *scale = v;
        }
    } else if (v > 0.0f) {
        v -= step;
        if (v < 0.0f) {
            v = 0.0f;
        }
        *scale = v;
    }
}

/**
 * @note Address: 0x80022DEC
 * @note Size: 0x718
 *
 * Draws the sound options menu (input: UpdateSoundOptionsMenu): the
 * gradient and scrolling tiled background, the five row boxes with the
 * cursor's highlighted, the stereo/mono, BGM and SE volume, rumble and
 * controller-type choices (each drawn from g_soundOptionsRects as a
 * selected/unselected pair), and then either the chosen controller
 * type's six button icons (cursor on row 4) or the row's help text in
 * the current language.
 */
void DrawSoundOptionsMenu(FrontEndState *menuState) {
    s32 i;
    s32 offset;
    char *helpLine0;
    char *helpLine1;

    DrawFullscreenGradientQuad(0xA1D8E1FF, 0x33A5CBFF);
    BindTexture(menuState->entries[4].boundIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    SetPosS16TexVtxFormat();
    FlushChannelState();

    DrawTiledScrollBackground(&g_soundOptionsRects[0], 1, menuState->scrollPhase, 0x80, 0x40);
    DrawQuad(&g_soundOptionsRects[1], 1);

    for (i = 0, offset = 0; i < 5; i++) {
        DrawQuadOffsetY(&g_soundOptionsRects[menuState->cursor == i ? 0x24 : 0x25], 0x708, offset);
        offset += 0x30;
    }

    DrawQuad(&g_soundOptionsRects[4], 0x640);
    DrawQuad(&g_soundOptionsRects[5], 0x640);
    DrawQuad(&g_soundOptionsRects[6], 0x640);
    DrawQuad(&g_soundOptionsRects[7], 0x640);
    DrawQuad(&g_soundOptionsRects[8], 0x640);

    DrawQuadOffsetX(&g_soundOptionsRects[menuState->stereoMono != 0 ? 0x26 : 0x27], 0x708, 0);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->stereoMono == 0 ? 0x26 : 0x27], 0x708, 0x80);
    DrawQuad(&g_soundOptionsRects[menuState->stereoMono != 0 ? 0xD : 0xE], 0x640);
    DrawQuad(&g_soundOptionsRects[menuState->stereoMono == 0 ? 0xF : 0x10], 0x640);

    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    FlushChannelState();

    DrawQuad(&g_soundOptionsRects[menuState->cursor == 1 ? 0x9 : 0xA], 0x708);
    DrawQuad(&g_soundOptionsRects[menuState->cursor == 2 ? 0xB : 0xC], 0x708);

    for (i = 0, offset = 0; i < 4; i++) {
        DrawQuadOffsetX(&g_soundOptionsRects[i == menuState->bgmVolume ? 0x11 : 0x12], 0x640, offset);
        DrawQuadOffsetX(&g_soundOptionsRects[i == menuState->seVolume ? 0x13 : 0x14], 0x640, offset);
        offset += 0x43;
    }

    DrawQuadOffsetX(&g_soundOptionsRects[menuState->rumble != 0 ? 0x28 : 0x29], 0x708, 0);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->rumble == 0 ? 0x28 : 0x29], 0x708, 0x80);
    DrawQuad(&g_soundOptionsRects[menuState->rumble != 0 ? 0x15 : 0x16], 0x640);
    DrawQuad(&g_soundOptionsRects[menuState->rumble == 0 ? 0x17 : 0x18], 0x640);

    DrawQuadOffsetX(&g_soundOptionsRects[menuState->controllerLayout == CONTROLLER_LAYOUT_A ? 0x2A : 0x2B], 0x708, 0);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->controllerLayout == CONTROLLER_LAYOUT_B ? 0x2A : 0x2B], 0x708, 0x56);
    DrawQuadOffsetX(&g_soundOptionsRects[menuState->controllerLayout == CONTROLLER_LAYOUT_C ? 0x2A : 0x2B], 0x708, 0xAC);
    DrawQuad(&g_soundOptionsRects[menuState->controllerLayout == CONTROLLER_LAYOUT_A ? 0x19 : 0x1A], 0x708);
    DrawQuad(&g_soundOptionsRects[menuState->controllerLayout == CONTROLLER_LAYOUT_B ? 0x1B : 0x1C], 0x708);
    DrawQuad(&g_soundOptionsRects[menuState->controllerLayout == CONTROLLER_LAYOUT_C ? 0x1D : 0x1E], 0x708);

    DrawQuad(&g_soundOptionsRects[0x2C], 0x708);
    DrawQuad(&g_soundOptionsRects[0x2D], 0x708);
    DrawQuad(&g_soundOptionsRects[0x22], 0x708);
    DrawQuad(&g_soundOptionsRects[0x23], 0x708);

    if (menuState->cursor == 4) {
        u8 *iconIndices = g_controllerIconIndices[menuState->controllerLayout];

        DrawQuad(&g_soundOptionsRects[0x2E], 0x640);
        DrawQuad(&g_soundOptionsRects[0x2F], 0x640);
        DrawQuad(&g_soundOptionsRects[0x30], 0x640);

        for (i = 0; i < 6; i++) {
            DrawQuadOffsetXY(&g_controllerIconRects[iconIndices[i]], 0x640, g_controllerIconPositions[i][0],
                             g_controllerIconPositions[i][1]);
        }
        return;
    }

    helpLine0 = NULL;
    helpLine1 = NULL;
    SetFontAtlas(0);

    switch (g_gameSettings.language) {
    case 1:
        helpLine0 = g_optionsHelpTextEn[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextEn[menuState->cursor][1];
        break;
    case 2:
        helpLine0 = g_optionsHelpTextEs[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextEs[menuState->cursor][1];
        break;
    case 3:
        helpLine0 = g_optionsHelpTextFr[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextFr[menuState->cursor][1];
        break;
    case 4:
        helpLine0 = g_optionsHelpTextDe[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextDe[menuState->cursor][1];
        break;
    case 5:
        helpLine0 = g_optionsHelpTextIt[menuState->cursor][0];
        helpLine1 = g_optionsHelpTextIt[menuState->cursor][1];
        break;
    }

    SetPosTexVtxFormat();
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);

    if (helpLine0 != NULL) {
        DrawTextGlyphs(90.0f, 358.0f, 1.0f, 0x1E6173FF, helpLine0, 0x12);
    }
    if (helpLine1 != NULL) {
        DrawTextGlyphs(90.0f, 382.0f, 1.0f, 0x1E6173FF, helpLine1, 0x12);
    }
}

/**
 * @note Address: 0x80022DB8
 * @note Size: 0x34
 *
 * FRONT_END_PHASE_FIRST_BOOT of g_frontEndPhaseHandlers: a one-time default-language
 * bootstrap. Sets the default language (1) and returns to FRONT_END_PHASE_ENTRY (the
 * entry phase).
 */
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    g_gameSettings.language = GAME_LANGUAGE_ENGLISH;

    SetLanguageStringTables(GAME_LANGUAGE_ENGLISH);

    return FRONT_END_PHASE_ENTRY;
}

/**
 * @note Address: 0x80022DB0
 * @note Size: 0x8
 *
 * FRONT_END_PHASE_IDLE of g_frontEndPhaseHandlers: an always-idle placeholder ("stay in
 * place"); no phase is known to enter it.
 */
s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds) {
    return -1;
}
