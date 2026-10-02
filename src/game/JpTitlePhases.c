#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <string.h>
#include "game/AllocWidgetRecord.h"
#include "game/AmbientSoundChannel.h"
#include "game/Color4f.h"
#include "game/FadeColors.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/ForwardVoidCallToGetSoundModeByte.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/InitPadRumbleChannelTable.h"
#include "game/JpTitlePhases.h"
#include "game/JpTitleState.h"
#include "game/LevelTransitionParams.h"
#include "game/Movie.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/PlayUISound.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetIndirectWord.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SoundModeByte.h"
#include "game/StereoMonoModeThunk.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/sweep/fn_800BA768.h"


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
            SetIndirectWord(g_padRumbleChannels, (g_currentSaveSlot->flags >> 2) & 1);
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

        colorStart.c = kJpTitleVsFadeStart;
        colorEnd.c = kJpTitleVsFadeEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, lbl_8029E4E8, lbl_8029E4F8);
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
                ((u8 *) g_currentSaveSlot)[0x42] |= 0x40;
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

        colorStart.c = kJpTitleHubFadeStart;
        colorEnd.c = kJpTitleHubFadeEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, SCREEN_FADE_OVERLAY_KIND_TIMER, &colorStart.c, &colorEnd.c, lbl_8029E4E8, lbl_8029E4F8);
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
            fn_800BA768(ctx->widget);
            SetWidgetRecordText(ctx->widget, g_jpTitleMenuTexts[index]);
            sound = 0x177;
        }
    }

    next = -1;
    if (pad->trg & 0x100) {
        switch (ctx->menuIndex) {
        case 0: {
            u8 flags42 = ((u8 *) g_currentSaveSlot)[0x42];

            if (flags42 == 0) {
                next = 2;
            } else if (g_currentSaveSlot->progress == 0xF && !(flags42 & 0x40)) {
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
