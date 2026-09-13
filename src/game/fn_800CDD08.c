#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include "game/fn_800CDD08.h"

extern u8 g_musicStreamState[0x70]; /* real backing storage: game/DolphinRuntimeState.c - see game/MaybeUpdateMusicStreamState.c's own extern comment for the confirmed field map */

/**
 * @note Address: 0x800CDD08
 * @note Size: 0x28
 *
 * First-time decompile of a previously fully-unclaimed gap. Real
 * DVDCBCallback (matches its type exactly) - this project's sole real
 * caller (game/MaybeUpdateMusicStreamState.c) passes it directly to
 * DVDCancelStreamAsync. Sets g_musicStreamState's own +0 dispatch-case
 * field to 6 if the cancel succeeded (`result == 0`), or 5 otherwise -
 * transitioning the music-stream state machine once the cancel command
 * completes. `block` is unused.
 */
void fn_800CDD08(s32 result, struct DVDCommandBlock *block) {
    u8 *state = g_musicStreamState;

    if (result == 0) {
        *state = 6;
        return;
    }
    *state = 5;
}
