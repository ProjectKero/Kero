#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/ai.h>
#include "game/UpdateMusicStreamState.h"
#include "game/MusicStreamState.h"
#include "game/HandleDvdCancelStreamCallback.h"
#include "game/fn_800CDD30.h"
#include "game/SoundBankState.h"

/* The music volume, from whichever of the BGM and SE levels the stream
 * uses. */
static inline u8 GetMusicStreamVolume(void) {
    SoundBankState *bank = &g_songBankState;

    return (g_musicStreamState.rateSelect != 0) ? bank->bgmVolume : bank->seVolume;
}

/**
 * @note Address: 0x800CDA74
 * @note Size: 0x294
 * @note Match: 100% (fuzzy)
 *
 * One frame of the DVD music stream: ramps `current` toward `target` by
 * `step`, then runs the stream's phase: 1 opens the requested file, 2
 * prepares the stream (or aborts on a cancel or new request), 3 plays,
 * setting the AI stream volume from `current` and the music volume each
 * frame, 4 fades out over `pendingRetry` frames, 5 cancels the stream and
 * 6 closes the file and returns to phase 1.
 *
 * NonMatching only as a unit: the switch's jump table (jumptable_80251110)
 * is still inside sweep_data_8024B138_2.c's .data range.
 */
void UpdateMusicStreamState(void) {
    MusicStreamState *state = &g_musicStreamState;
    s32 target;
    s32 current;

    current = state->current;
    target = state->target;

    if (current < target) {
        s32 step = state->step;
        current += step;
        if (current > target) {
            current = target;
        }
        state->current = current;
    } else if (current > target) {
        s32 step = state->step;
        current -= step;
        if (current < target) {
            current = target;
        }
        state->current = current;
    }

    switch (state->phase) {
    case 0:
        break;

    case 1:
        if (state->requestFlag == 0) {
            break;
        }
        if (!DVDOpen((char *) state->filename, &state->fileInfo)) {
            break;
        }
        state->requestFlag = 0;
        state->pendingRetry = 0x20;
        state->phase = 2;
        break;

    case 2:
        if (state->cancelFlag != 0 || state->requestFlag != 0) {
            state->cancelFlag = 0;
            state->phase = 6;
        } else {
            state->phase = 0;
            if (!DVDPrepareStreamAsync(&state->fileInfo, 0, 0, fn_800CDD30)) {
                state->phase = 2;
            }
        }
        break;

    case 3:
        if (state->cancelFlag != 0 || state->requestFlag != 0) {
            state->cancelFlag = 0;
            state->phase = 4;
        } else {
            s32 vol = (state->current * GetMusicStreamVolume()) / 32512;
            AISetStreamVolLeft(vol);
            AISetStreamVolRight(vol);
        }
        break;

    case 4:
        if (state->pendingRetry == 0) {
            state->phase = 5;
        } else {
            s32 vol = (state->pendingRetry * (state->current * GetMusicStreamVolume())) / 0xFE000;

            state->pendingRetry--;
            AISetStreamVolLeft(vol);
            AISetStreamVolRight(vol);
        }
        break;

    case 5:
        state->phase = 0;
        if (!DVDCancelStreamAsync(&state->fileInfo.cb, HandleDvdCancelStreamCallback)) {
            state->phase = 5;
        }
        break;

    case 6:
        AISetStreamPlayState(0);
        DVDClose(&state->fileInfo);
        state->phase = 1;
        break;
    }
}
