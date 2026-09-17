#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include <dolphin/ai.h>
#include "game/fn_800CDD30.h"
#include "game/MusicStreamState.h"

/**
 * @note Address: 0x800CDD30
 * @note Size: 0x74
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * DVDCBCallback (matches its type exactly) - this project's sole real
 * caller (game/MaybeUpdateMusicStreamState.c) passes it directly to
 * DVDPrepareStreamAsync. On success (`result == 0`): starts playback
 * (AISetStreamPlayState(1)), and if g_musicStreamState's own +1
 * rate-select flag is CLEAR (0), immediately requests an end-of-stream
 * stop (DVDStopStreamAtEndAsync(&info->cBlock, NULL)) - then sets the
 * dispatch-case field to 3. On failure: sets it to 2 instead.
 */
void fn_800CDD30(s32 result, DVDFileInfo *info) {
    MusicStreamState *state = &g_musicStreamState;

    if (result == 0) {
        AISetStreamPlayState(1);
        if (state->rateFlagLow == 0) {
            DVDStopStreamAtEndAsync(&info->cBlock, NULL);
        }
        state->phase = 3;
        return;
    }
    state->phase = 2;
}
