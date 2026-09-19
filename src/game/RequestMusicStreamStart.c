#include <dolphin/types.h>
#include "game/MusicStreamState.h"
#include "game/RequestMusicStreamStart.h"

/**
 * @note Address: 0x800CDA2C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Requests a new music stream: stores `filename` into the music-stream
 * state's own +8 filename pointer, splits `flags`' own low 2 bits
 * into +1 (bit 0) and +2 (bit 1, left unshifted), sets the +3 request
 * flag, and initializes both the +0xe "current" and +0x10 "target"
 * ramp fields to 0x7F00 (full volume, no ramp-in).
 */
void RequestMusicStreamStart(void *filename, s32 flags) {
    MusicStreamState *state = &g_musicStreamState;

    state->filename = filename;
    state->rateFlagLow = (u8) (flags & 1);
    state->rateSelect = (u8) (flags & 2);
    state->requestFlag = 1;
    state->target = 0x7F00;
    state->current = 0x7F00;
}
