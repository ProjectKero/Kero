#include <dolphin/types.h>
#include "game/TextureCatalog.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/RenderPipeline.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawQuad.h"
#include "game/JpTitleState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include <string.h>
#include "game/WidgetRecords.h"
#include "game/WidgetRecord.h"
#include "game/AmbientSoundChannel.h"
#include "game/Color4f.h"
#include "game/FadeColors.h"
#include "game/ChampionLevel.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/ForwardToGetSoundModeByte.h"
#include "game/GameState.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/Movie.h"
#include "game/KeroNatives_8002A358.h"
#include "game/PlayUISound.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/SetIndirectWord.h"
#include "game/SoundSystem.h"
#include "game/StereoMonoModeThunk.h"
#include "game/main.h"
#include "game/FadeState.h"
#include "game/PadTriggerPopup.h"

#include "game/MathConstants.h"
#include "game/Scene.h"
#include "doom/z_zone.h"
#include "game/DvdAssetPaths.h"
#include "game/DvdReadMode.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/game.h"
#include "game/TextureCacheFade.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/LoadLevelThread.h"

JpTitleState *g_jpTitleState;


typedef s32 (*JpTitlePhaseFunc)(void *ctx, PadSlot *pad, f32 dt);

/* The title screen's phases, by its state byte. */
JpTitlePhaseFunc g_jpTitlePhaseHandlers[6] = {
    UpdateJpTitleMenuPhase,
    UpdateJpTitleFadeToHubPhase,
    UpdateJpTitleMoviePhase,
    UpdateJpTitleMoviePhase,
    UpdateJpTitleFadeToVsSetupPhase,
    UpdateJpTitleOptionsPhase,
};

static const Color4f kFadeInStart = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeInEnd = {0.0f, 0.0f, 0.0f, 0.0f};

/* The three menu lines' text. */
char *g_jpTitleMenuTexts[3] = {
    /* ケロフチャンピオンをめざすモードです。（ひとりよう） */
    "\x83\x50\x83\x8D\x83\x74\x83\x60\x83\x83\x83\x93\x83\x73"
    "\x83\x49\x83\x93\x82\xF0\x82\xDF\x82\xB4\x82\xB7\x83\x82"
    "\x81\x5B\x83\x68\x82\xC5\x82\xB7\x81\x42\x0D\x81\x69\x82\xD0"
    "\x82\xC6\x82\xE8\x82\xE6\x82\xA4\x81\x6A",
    /* キャラクターをえらんで対戦します。（ひとり～４にんよう） */
    "\x83\x4C\x83\x83\x83\x89\x83\x4E\x83\x5E\x81\x5B\x82\xF0"
    "\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE\x90\xED\x82\xB5"
    "\x82\xDC\x82\xB7\x81\x42\x0D\x81\x69\x82\xD0\x82\xC6\x82\xE8"
    "\x81\x60\x82\x53\x82\xC9\x82\xF1\x82\xE6\x82\xA4\x81\x6A",
    /* いろいろな設定をします。 */
    "\x82\xA2\x82\xEB\x82\xA2\x82\xEB\x82\xC8\x90\xDD\x92\xE8"
    "\x82\xF0\x82\xB5\x82\xDC\x82\xB7\x81\x42",
};

static const Color4f kFadeToHubStart = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeToHubEnd = {0.0f, 0.0f, 0.0f, 1.0f};
static const Color4f kFadeToVsSetupStart = {0.0f, 0.0f, 0.0f, 0.0f};
static const Color4f kFadeToVsSetupEnd = {0.0f, 0.0f, 0.0f, 1.0f};

/* The title menu's quads, and the options screen's. */
TexturedRect g_jpTitleMenuRects[0xb] = {
    { 0, 0, 128, 64, 11008, 512, 15104, 4608 },
    { 168, 73, 472, 129, 0, 0, 9728, 3584 },
    { 192, 161, 448, 209, 0, 3584, 8192, 6656 },
    { 240, 216, 400, 256, 0, 9728, 5120, 12288 },
    { 238, 265, 406, 313, 5120, 9728, 10496, 12800 },
    { 192, 161, 448, 209, 0, 6656, 8192, 9728 },
    { 240, 216, 400, 256, 0, 12288, 5120, 14848 },
    { 238, 265, 406, 313, 5120, 12800, 10496, 15872 },
    { 96, 336, 128, 416, 8192, 3584, 9216, 8704 },
    { 128, 336, 144, 416, 9216, 3584, 9728, 8704 },
    { 512, 336, 544, 416, 9728, 3584, 10752, 8704 },
};

TexturedRect g_jpTitleOptionsRects[0x17] = {
    { 0, 0, 112, 56, 8192, 9898, 15360, 12288 },
    { 208, 65, 432, 129, 0, 0, 14336, 2730 },
    { 84, 166, 204, 206, 0, 6144, 7680, 7850 },
    { 103, 208, 183, 248, 8192, 7850, 13312, 9557 },
    { 84, 250, 204, 290, 7680, 6144, 15360, 7850 },
    { 288, 166, 408, 206, 0, 2730, 7680, 4437 },
    { 288, 166, 408, 206, 7680, 2730, 15360, 4437 },
    { 438, 166, 558, 206, 0, 4437, 7680, 6144 },
    { 438, 166, 558, 206, 7680, 4437, 15360, 6144 },
    { 315, 208, 379, 248, 0, 9557, 4096, 11264 },
    { 315, 208, 379, 248, 0, 7850, 4096, 9557 },
    { 467, 208, 531, 248, 4096, 9557, 8192, 11264 },
    { 467, 208, 531, 248, 4096, 7850, 8192, 9557 },
    { 315, 250, 379, 290, 0, 9557, 4096, 11264 },
    { 315, 250, 379, 290, 0, 7850, 4096, 9557 },
    { 467, 250, 531, 290, 4096, 9557, 8192, 11264 },
    { 467, 250, 531, 290, 4096, 7850, 8192, 9557 },
    { 96, 313, 128, 393, 8192, 12629, 10240, 16042 },
    { 128, 313, 144, 393, 10240, 12629, 11264, 16042 },
    { 512, 313, 544, 393, 11264, 12629, 13312, 16042 },
    { 40, 160, 88, 216, 13312, 12629, 16384, 15018 },
    { 0, 0, 128, 40, 0, 12970, 8192, 14677 },
    { 255, 398, 383, 438, 0, 11264, 8192, 12970 },
};

/**
 * @note Address: 0x80081D94
 * @note Size: 0x41C
 * @note Match: 96.25% (fuzzy)
 *
 * Draws the JP title screen over the gradient backdrop with the scrolling
 * tiled background. Phases other than 5 show the main menu: the title banner
 * and three rows, the highlighted row drawn pulsed (its rectangle scaled about
 * its centre by 1.2f) instead of from the plain row rectangles, then
 * the footer strip. Phase 5 shows the options menu: for each of the three
 * options the label and the on/off pair (the lit one chosen by the toggle),
 * the cursor bar at the highlighted option, and the three toggle markers.
 */
void DrawJpTitleState(JpTitleState *ctx) {
    TexturedRect *row;
    s32 i;

    DrawFullscreenGradientQuad(0xA7D7FFFF, 0x12F2D2FF);
    BindTextTexture(ctx->tex[ctx->phase == 5].boundIndex);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();

    /* Retail compares the phase byte as a signed int here (cmpwi); the phase
     * handlers compare it unsigned (cmplwi). */
    if ((s32) ctx->phase != 5) {
        TexturedRect banner;

        DrawTiledScrollBackground(&g_jpTitleMenuRects[0], 1, ctx->wrapCounter, 0x80, 0x40);
        DrawQuad(&g_jpTitleMenuRects[1], 1);

        for (i = 0, row = &g_jpTitleMenuRects[0]; i < 3; i++, row++) {
            if (i == ctx->menuIndex) {
                TexturedRect *lit = &row[5];
                TexturedRect pulsed;
                f32 centerX = 0.5f * (f32) (lit->x1 + lit->x0);
                f32 centerY = 0.5f * (f32) (lit->y1 + lit->y0);

                pulsed.x0 = (s16) (1.2f * ((f32) lit->x0 - centerX) + centerX);
                pulsed.x1 = (s16) (1.2f * ((f32) lit->x1 - centerX) + centerX);
                pulsed.y0 = (s16) (1.2f * ((f32) lit->y0 - centerY) + centerY);
                pulsed.y1 = (s16) (1.2f * ((f32) lit->y1 - centerY) + centerY);
                pulsed.u0 = lit->u0;
                pulsed.v0 = lit->v0;
                pulsed.u1 = lit->u1;
                pulsed.v1 = lit->v1;
                DrawQuad(&pulsed, 1);
            } else {
                DrawQuad(&row[2], 1);
            }
        }

        DrawQuad(&g_jpTitleMenuRects[8], 1);
        banner = g_jpTitleMenuRects[9];
        banner.x1 = banner.x0 + 0x180;
        DrawQuad(&banner, 1);
        DrawQuad(&g_jpTitleMenuRects[10], 1);
        return;
    }

    DrawTiledScrollBackground(&g_jpTitleOptionsRects[0], 1, ctx->wrapCounter, 0x70, 0x38);
    DrawQuad(&g_jpTitleOptionsRects[1], 1);

    for (i = 0; i < 3; i++) {
        s32 lit = ctx->option[i] != 0;

        DrawQuad(&g_jpTitleOptionsRects[2 + i], 1);
        DrawQuad(&g_jpTitleOptionsRects[5 + i * 4 + lit], 1);
        DrawQuad(&g_jpTitleOptionsRects[7 + i * 4 + (lit == 0)], 1);
    }

    DrawQuadOffsetY(&g_jpTitleOptionsRects[20], 1, ctx->optionIndex * 0x28);
    DrawQuadOffsetXY(&g_jpTitleOptionsRects[21], 1, ctx->option[0] != 0 ? 0x11E : 0x1B2, 0xA8);
    DrawQuadOffsetXY(&g_jpTitleOptionsRects[21], 1, ctx->option[1] != 0 ? 0x11E : 0x1B2, 0xD0);
    DrawQuadOffsetXY(&g_jpTitleOptionsRects[21], 1, ctx->option[2] != 0 ? 0x11E : 0x1B2, 0xF8);
    DrawQuad(&g_jpTitleOptionsRects[22], 1);
}

/* The three options-menu toggles, as the save slot keeps them: the sound
 * mode byte (toggle 0 is set when it reads 0), and bits 1 and 2 of the
 * slot's flags (toggles 1 and 2). */
static inline void LoadJpTitleOptions(JpTitleState *ctx) {
    if (g_currentSaveSlot != NULL) {
        ctx->option[0] = ForwardToGetSoundModeByte() == 0;
        ctx->option[1] = (g_currentSaveSlot->flags >> 1) & 1;
        ctx->option[2] = (g_currentSaveSlot->flags >> 2) & 1;
    } else {
        ctx->option[2] = 1;
        ctx->option[1] = 1;
        ctx->option[0] = 1;
    }
}

/* Opens the menu's text panel: a 0x14-column, 2-row widget at (0x60, y)
 * with the framed look every title menu uses. */
static inline void OpenJpTitleMenuWidget(JpTitleState *ctx, s32 y) {
    ctx->widget = AllocWidgetRecord(0x60, y, 0x14, 2);
    if (ctx->widget != NULL) {
        ctx->widget->flags &= ~0x2000;
        ctx->widget->flags |= 0x8C20;
        ctx->widget->color = -1;
    }
}

/**
 * @note Address: 0x800821B0
 * @note Size: 0x2C4
 * @note Match: 100.00% (fuzzy)
 *
 * The title screen's options menu (phase 5): three on/off rows. On entry it
 * opens the text panel, seeds the three toggles from the save slot's sound
 * mode and flags, and starts on the first row. Up/down (pad bits 0x100008 /
 * 0x200004) move the highlight with wrap-around, the confirm/direction bits
 * 0xC00003 flip the highlighted toggle, and A or B (0x300) close the menu:
 * A (not B, 0x200) stores the toggles back into the save slot and applies
 * them (sound mode, ambient channel, rumble). Returns the phase to switch to
 * (0 on closing) or -1 to stay; plays the cursor, toggle or close sound.
 */
s32 UpdateJpTitleOptionsPhase(void *ctx_, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) ctx_;
    s32 sound = -1;
    s32 next;

    if (ctx->step == 0) {
        OpenJpTitleMenuWidget(ctx, 0x139);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);
        LoadJpTitleOptions(ctx);
        ctx->optionIndex = 0;
        ctx->step = 1;
    }

    {
        s32 old = ctx->optionIndex;
        s32 index = old;

        if (pad->trg & 0x100008) {
            index = old - 1;
            if (index < 0) {
                index = 2;
            }
        }
        if (pad->trg & 0x200004) {
            index += 1;
            if (index > 2) {
                index = 0;
            }
        }
        if (index != old) {
            ctx->optionIndex = index;
            sound = 0x177;
        }
    }

    if (pad->trg & 0xC00003) {
        sound = 0x178;
        ctx->option[ctx->optionIndex] = ctx->option[ctx->optionIndex] == 0;
    }

    next = -1;
    if (pad->trg & 0x300) {
        ToggleRecordFlagAndTeardown(ctx->widget);
        ctx->widget = NULL;
        ClearPadSlotFlags(1);
        if (g_currentSaveSlot != NULL && !(pad->trg & 0x200)) {
            if (ctx->option[0] != 0) {
                g_currentSaveSlot->flags |= 1;
                ForwardOneArgToSetSoundModeByte(0);
            } else {
                g_currentSaveSlot->flags &= ~1;
                ForwardOneArgToSetSoundModeByte(1);
            }
            if (ctx->option[1] != 0) {
                if (!(g_currentSaveSlot->flags & 2)) {
                    SetAmbientSoundChannel(0, 3);
                }
                g_currentSaveSlot->flags |= 2;
            } else {
                g_currentSaveSlot->flags &= ~2;
            }
            if (ctx->option[2] != 0) {
                g_currentSaveSlot->flags |= 4;
            } else {
                g_currentSaveSlot->flags &= ~4;
            }
            SetIndirectWord(&g_padRumbleChannels->enabled, (g_currentSaveSlot->flags >> 2) & 1);
        }
        sound = 0x179;
        next = 0;
    }

    if (sound >= 0) {
        PlayUISound(sound);
    }
    return next;
}

/**
 * @note Address: 0x80082474
 * @note Size: 0x110
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 4: fades the screen out (the shared overlay used as a timer from
 * clear to opaque black) and then switches to the VS setup state.
 */
s32 UpdateJpTitleFadeToVsSetupPhase(void *ctx_, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) ctx_;

    if (ctx->step == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeToVsSetupStart;
        colorEnd.c = kFadeToVsSetupEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        ctx->step = 1;
    }
    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_VS_SETUP;
    }
    return -1;
}

/**
 * @note Address: 0x80082584
 * @note Size: 0x1AC
 * @note Match: 100.00% (fuzzy)
 *
 * Phases 2 and 3: plays a full-screen movie. Step 0 only advances; step 1
 * creates the movie, silences the ambient channel, opens the movie for the
 * phase (phase 2 plays the first path, the other the one at index 0x12) and
 * starts it; step 2 waits for it to stop, then closes it and starts the
 * game: phase 2 begins a level through the Champion/Stroke Play preset
 * event, the other returns to the world hub with the saved hole cleared and
 * bit 0x40 of the slot's byte at +0x42 set. Never changes phase itself.
 */
s32 UpdateJpTitleMoviePhase(void *ctx_, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) ctx_;

    switch (ctx->step) {
    case 0:
        ctx->step = 1;
        break;
    case 1:
        ctx->movie = CreateMovie();
        if (ctx->movie != NULL) {
            SetAmbientSoundChannel(0, 0);
            SetMovieDrawRect(ctx->movie, 0, 0, 0x280, 0x1E0);
            if (OpenMovie(ctx->movie, &g_moviePaths[ctx->phase == 2 ? 0 : 0x12], 0, 0) != 0) {
                PlayMovie(ctx->movie);
            }
        }
        ctx->step = ctx->step + 1;
        break;
    case 2:
        UpdateMovieState(ctx->movie, dt);
        /* Retail compares the movie state as a signed int here (cmpwi), while Movie.c
         * itself compares it unsigned, so the cast is real, not a match trick. */
        if ((s32) ctx->movie->state != MOVIE_PLAYING) {
            CloseMovie(ctx->movie);
            DestroyMovie(ctx->movie);
            ctx->movie = NULL;
            if (ctx->phase == 2) {
                s32 argList[3];

                memset(&g_levelTransitionParams, 0, sizeof(LevelTransitionParams));
                g_currentSaveSlot->courseHole = 0;
                argList[1] = 1;
                argList[2] = 1;
                OpStartChampionOrStrokePlayPreset(NULL, &argList[2]);
            } else {
                memset(&g_levelTransitionParams, 0, sizeof(LevelTransitionParams));
                g_currentSaveSlot->courseHole = 0;
                g_currentSaveSlot->championFlags |= 0x40;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            }
        }
        break;
    }
    return -1;
}

/**
 * @note Address: 0x80082730
 * @note Size: 0x110
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 1: the same fade-out as phase 4 (UpdateJpTitleFadeToVsSetupPhase), ending in the world
 * hub.
 */
s32 UpdateJpTitleFadeToHubPhase(void *ctx_, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) ctx_;

    if (ctx->step == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeToHubStart;
        colorEnd.c = kFadeToHubEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, 0.5f, 0.1f);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        ctx->step = 1;
    }
    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
        g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
    }
    return -1;
}

/**
 * @note Address: 0x80082840
 * @note Size: 0x274
 * @note Match: 100.00% (fuzzy)
 *
 * Phase 0: the title screen's main menu, three rows (continue/new game,
 * the VS entry, options). Up/down move the highlight with wrap-around and
 * refresh the panel's text; A (0x100) picks: row 0 starts the game (phase 2
 * for a fresh slot, 3 once the final course is beaten and the slot's byte
 * at +0x42 lacks bit 0x40, otherwise phase 1), row 1 goes to phase 4, row 2
 * loads the options toggles and opens the options menu (phase 5). Phases
 * other than 1 and 4 close the panel first. Returns the chosen phase or -1.
 */
s32 UpdateJpTitleMenuPhase(void *ctx_, PadSlot *pad, f32 dt) {
    JpTitleState *ctx = (JpTitleState *) ctx_;
    s32 sound = -1;
    s32 next;

    if (ctx->step == 0) {
        OpenJpTitleMenuWidget(ctx, 0x150);
        ConfigurePadRepeatState(1, 0xF0000F, 0x14, 0xA);
        SetWidgetRecordText(ctx->widget, g_jpTitleMenuTexts[ctx->menuIndex]);
        ctx->step = 1;
    }

    {
        s32 old = ctx->menuIndex;
        s32 index = old;

        if (pad->trg & 0x100008) {
            index = old - 1;
            if (index < 0) {
                index = 2;
            }
        }
        if (pad->trg & 0x200004) {
            index += 1;
            if (index > 2) {
                index = 0;
            }
        }
        if (index != old) {
            ctx->menuIndex = index;
            ClearWidgetRecordText(ctx->widget);
            SetWidgetRecordText(ctx->widget, g_jpTitleMenuTexts[index]);
            sound = 0x177;
        }
    }

    next = -1;
    if (pad->trg & 0x100) {
        switch (ctx->menuIndex) {
        case 0: {
            u8 flags = g_currentSaveSlot->championFlags;

            if (flags == 0) {
                next = 2;
            } else if (g_currentSaveSlot->progress == 0xF && !(flags & 0x40)) {
                next = 3;
            } else {
                next = 1;
            }
            break;
        }
        case 1:
            next = 4;
            break;
        case 2:
            LoadJpTitleOptions(ctx);
            next = 5;
            ctx->optionIndex = 0;
            break;
        }
    }

    if (next != -1) {
        if (next != 1 && next != 4) {
            ToggleRecordFlagAndTeardown(ctx->widget);
            ctx->widget = NULL;
        }
        ClearPadSlotFlags(1);
        sound = 0x179;
    }

    if (sound >= 0) {
        PlayUISound(sound);
    }
    return next;
}

/**
 * @note Address: 0x80082AB4
 * @note Size: 0x1F8
 * @note Match: 97.33% (fuzzy)
 *
 * Update handler for game state 12 (the JP title screen) - real 1-arg signature
 * (s32 elapsedFrames), also used directly as this loop's own trip count
 * (once per elapsed frame): advances the state blob's own +0xc timer
 * by a fixed per-frame rate, wrapping it past a threshold; then, once per
 * loop iteration, advances a wraparound counter (+8, wraps at 0x780),
 * refreshes the pad status (UpdatePadSystem/g_padStatus) on the first
 * iteration only, and dispatches through a real 6-entry function-pointer
 * table (g_jpTitlePhaseHandlers, indexed by the blob's own +0 sub-state byte) -
 * on a real state change, updates +0/+1/+2 (new/old state + a reset
 * byte) and calls UpdateActiveWidgetRecords/UpdateActivePadTriggerPopupRecords with
 * `(g_padStatus->trg, 0.033333335f)` - the same real named 1/30 pooled
 * constant and fixed-dt convention every other real caller of these 2
 * functions uses (confirmed via ground-truth disasm; this call site
 * previously had a stale wrong 1-arg prototype passing
 * `&g_padStatus->trg` instead of its value and dropping `dt` entirely -
 * fixed now that UpdateActiveWidgetRecords's real 2-arg signature is confirmed).
 * Advances the shared g_screenFadeOverlay/g_fadeState fade timers
 * (AdvanceScreenFadeOverlay/UpdateFadeState, both already-landed)
 * once per iteration - same 0.033333335f constant.
 *
 * After the loop, unless frame updates are globally suspended
 * (g_frameUpdateSuspended): resets text windows/render state, dispatches
 * on the blob's own current state byte (2 or 3: draw the movie at +0x18,
 * if any, with DrawMovieFrame; default: DrawJpTitleState),
 * unconditionally calls DrawActiveWidgetRecords/DrawActivePadTriggerPopupRecords, draws the shared
 * g_screenFadeOverlay/g_fadeState overlays (same dirty-byte-gated
 * DrawScreenFadeOverlay pattern this project's own already-landed
 * functions establish), restores render state/finishes the frame copy,
 * and, gated by that same +0x18 field, calls the now-landed
 * MovieDrawDone passing that field's own pointer value as its real
 * arg0 (confirmed via ground-truth disasm - retail leaves r3 resident
 * from the preceding `lwz`/`cmplwi` gate rather than reloading it; a
 * previous pass here dropped this argument entirely, calling
 * MovieDrawDone() with zero args against a stale local extern -
 * fixed now that MovieDrawDone's real 1-arg signature is confirmed
 * via its own landed body, 83.73% -> 85.87%).
 *
 * NonMatching: every confirmed-named callee/global/branch matches disasm
 * exactly; DrawActiveWidgetRecords/DrawActivePadTriggerPopupRecords
 * and the sub-state table's own callee bodies are still opaque externs
 * (same class of gap this project already accepts for adjacent
 * state-machine clusters) - not chased further.
 */
void UpdateJpTitleState(s32 elapsedFrames) {
    s32 i;
    JpTitleState *blob = g_jpTitleState;

    blob->timer += (f32) elapsedFrames * 0.033333335f; /* real 1/30-per-frame rate, confirmed via direct DOL float read */
    if (blob->timer > (12.0f * PI_F)) { /* real ~12*pi wrap threshold, confirmed via direct DOL float read */
        blob->timer -= 37.699112f;
    }

    for (i = 0; i < elapsedFrames; i++) {
        s32 newState;

        blob->wrapCounter = blob->wrapCounter + 1;
        if (blob->wrapCounter >= 0x780) {
            blob->wrapCounter = 0;
        }

        if (i == 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        newState = g_jpTitlePhaseHandlers[blob->phase](blob, g_padStatus, 1.0f / 30.0f);
        if (newState >= 0 && newState != blob->phase) {
            blob->prevPhase = blob->phase;
            blob->step = 0;
            blob->phase = (u8) newState;
        }

        UpdateActiveWidgetRecords((s32) g_padStatus->trg, (1.0f / 30.0f));
        UpdateActivePadTriggerPopupRecords((s32) g_padStatus->trg, (1.0f / 30.0f));

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, (1.0f / 30.0f));
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, (1.0f / 30.0f));
        }
    }

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetTextRenderState();

        if (blob->phase == 2 || blob->phase == 3) {
            if (blob->movie != NULL) {
                DrawMovieFrame(blob->movie);
            }
        } else {
            DrawJpTitleState(blob);
        }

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

        {
            Movie *movie = blob->movie;
            if (movie != NULL) {
                MovieDrawDone(movie);
            }
        }
    }
}

/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x10 field); not yet independently landed. */
/* Real 0-arg signature CONFIRMED (2026-09-11 correction, superseding
 * this comment's own earlier "1-arg, r3=state" guess): ground-truth
 * disasm shows the branch target for the guarding `if` lands directly
 * on `bl FreeAllWidgetRecords` with no register load anywhere before either
 * this call or the following `bl ReleaseAllPadTriggerPopupRecords` - genuinely 0-arg, not a
 * coincidental r3=state carryover from the preceding `stw`. Matches
 * game/ExitSaveScreenState.c's own already-corrected declaration for
 * the same 2 functions. */

/**
 * @note Address: 0x80082CAC
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_JP_TITLE (12)'s real exit handler: if the state's own
 * +0x10 field is non-NULL, releases it via ToggleRecordFlagAndTeardown and clears it;
 * unconditionally calls FreeAllWidgetRecords()/ReleaseAllPadTriggerPopupRecords() (both 0-arg);
 * resets the scene; frees the state's own +0x34 field via
 * Z_Free if non-NULL (clearing it); frees the whole state blob
 * via Z_Free if non-NULL; clears the state pointer.
 */
void ExitJpTitleState(void) {
    if (g_jpTitleState->widget != NULL) {
        ToggleRecordFlagAndTeardown(g_jpTitleState->widget);
        g_jpTitleState->widget = NULL;
    }
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);
    if (g_jpTitleState->asset != NULL) {
        Z_Free(g_jpTitleState->asset);
        g_jpTitleState->asset = NULL;
    }
    if (g_jpTitleState != NULL) {
        Z_Free(g_jpTitleState);
    }
    g_jpTitleState = NULL;
}

/**
 * @note Address: 0x80082D30
 * @note Size: 0x19C
 * @note Match: 90.68% (fuzzy)
 *
 * Init handler for game state 12 (the JP title screen) - allocates+zeroes a
 * 0x38-byte context (Z_Malloc, stored to g_jpTitleState, freed by
 * game/ExitJpTitleState.c's own ExitJpTitleState above),
 * resets the scene/font atlases, unconditionally calls the same
 * 0-arg FreeAllWidgetRecords/ReleaseAllPadTriggerPopupRecords pair that function's own exit path also
 * calls, forces synchronous DVD reads while loading the state's own
 * asset via LoadDvdAssetEntry (registering up to 2 sub-images into the
 * message texture cache via FlushTextureCacheEntry if the
 * load succeeded), applies a sound-mode flag (from the current save
 * slot's own SaveSlotData.flags bit 1) via SetIndirectWord, sets up the
 * shared g_screenFadeOverlay fade-in (same SetScreenFadeOverlayThresholds
 * kind=1 {0,0,0,1}->{0,0,0,0} pattern as the newly-landed
 * InitSoundTestState/InitHolePreviewState, this time with
 * e=1.0/f=0.5), and resets the ambient sound channel; finally marks a
 * global "JP title active" byte.
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; the DVD-asset blob's own +4/+8/+0xc field layout forwarded to
 * FlushTextureCacheEntry isn't independently understood (same
 * class of opaque-cluster-internal gap this project already accepts
 * elsewhere) - not chased further.
 */
void InitJpTitleState(void) {
    JpTitleState *blob = Z_Malloc(sizeof(JpTitleState));
    s32 assetSize;
    u8 *asset;

    g_jpTitleState = blob;

    ResetScene(g_scene);
    ResetFontAtlases();

    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();

    memset(blob, 0, sizeof(JpTitleState));

    SetDvdReadMode(1);
    asset = (u8 *) LoadDvdAssetEntry(&g_modeSelCatPath, &assetSize);
    SetSyncDvdRead();

    if (asset != NULL) {
        TextureCatalog *catalog = (TextureCatalog *) asset;
        u32 off1 = catalog->offsets[0];
        u32 off2 = catalog->offsets[1];
        u32 off3 = catalog->offsets[2];

        FlushTextureCacheEntry(&blob->tex[0], asset + off1, off2 - off1, 0x430);
        FlushTextureCacheEntry(&blob->tex[1], asset + off2, off3 - off2, 0x430);
    }
    blob->asset = asset;

    SetIndirectWord(&g_padRumbleChannels->enabled, (g_currentSaveSlot->flags >> 2) & 1);

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kFadeInStart;
        colorEnd.c = kFadeInEnd;
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, 3);

    g_frameTimeNeedsReset = 1;
}
