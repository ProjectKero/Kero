#include <dolphin/types.h>
#include "game/thp/ThpPlayer.h"
#include "game/SelectScreenState.h"
#include "game/GetGlobalStateField.h"
#include "game/sweep_80043D68.h"
#include "game/CreateTextWindow.h"
#include "game/SetTextWindowBuffer.h"
#include "game/fn_800482D4.h"
#include "game/GetLanguage.h"
#include "game/Movie.h"
#include "game/AmbientSoundChannel.h"
#include "game/fn_800478EC.h"
#include "game/WorldHubState.h"


/* The movie file names, defined in game/sweep_data/sweep_data_80167448.c. */
extern void *lbl_80167B98[32];

/**
 * @note Address: 0x80043D4C
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns g_selectScreenState's own +0x1C field if g_selectScreenState is non-NULL, else
 * NULL. Sole caller is CheckObjectTrigger (game/ObjectTriggerCheck.c),
 * which uses the result as a target object pointer when g_gameStateIndex is
 * GAME_STATE_WORLD_HUB (3).
 */
void *GetGlobalStateField(void) {
    if (g_selectScreenState.courseSelect != NULL) {
        return g_selectScreenState.courseSelect->field0x1C;
    }
    return NULL;
}

/**
 * @note Address: 0x80043D68
 * @note Size: 0x14C
 * @note Match: 100% (fuzzy)
 *
 * Plays movie `movieIndex` (with its subtitles) on the world hub, which
 * enters phase 9 to show it; does nothing if that movie slot is empty or
 * the movie can't be opened. Reached from the actor-event opcode
 * OpForwardActorInitValue3.
 */
void PlayWorldHubMovie(s32 movieIndex) {
    WorldHubState *state = g_selectScreenState.courseSelect;
    void **desc;
    Movie *movie;
    TextWindowState *textWindow;

    state->movie = NULL;
    desc = &lbl_80167B98[movieIndex];
    state->textWindow = NULL;
    if (*desc != NULL && (movie = CreateMovie()) != NULL) {
        SetAmbientSoundChannel(0, 0);
        SetMovieDrawRect(movie, 0, 0, 640, 480);
        if (OpenMovie(movie, desc, FALSE, FALSE)) {
            ThpPlayerSetVolume(movie->player, 100, 0);
            PlayMovie(movie);
            textWindow = CreateTextWindow(movieIndex, GetLanguage(), 0x18B, 0x280, 0x1A4, 0x280);
            state->textWindow = textWindow;
            if (textWindow != NULL) {
                SetTextWindowBuffer(state->textWindow, 1);
            }
            state->movieIndex = movieIndex;
            state->movie = movie;
            state->prevPhase = state->phase;
            state->phase = 9;
            state->phaseEntered = 0;
            fn_800482D4(state->field0x1CC, 0);
            fn_800478EC(state->field0x1EC, 0);
            return;
        }
        DestroyMovie(movie);
    }
}
