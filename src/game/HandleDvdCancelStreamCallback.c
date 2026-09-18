#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include "game/HandleDvdCancelStreamCallback.h"
#include "game/MusicStreamState.h"

/**
 * @note Address: 0x800CDD08
 * @note Size: 0x28
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * DVDCBCallback (matches its type exactly) - this project's sole real
 * caller (game/MaybeUpdateMusicStreamState.c) passes it directly to
 * DVDCancelStreamAsync. Sets g_musicStreamState's own +0 dispatch-case
 * field to 6 if the cancel succeeded (`result == 0`), or 5 otherwise -
 * transitioning the music-stream state machine once the cancel command
 * completes. `block` is unused.
 */
void HandleDvdCancelStreamCallback(s32 result, struct DVDCommandBlock *block) {
    MusicStreamState *state = &g_musicStreamState;

    if (result == 0) {
        state->phase = 6;
        return;
    }
    state->phase = 5;
}
