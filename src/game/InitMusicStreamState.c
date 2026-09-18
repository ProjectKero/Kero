#include <dolphin/types.h>
#include <string.h>
#include "game/InitMusicStreamState.h"
#include "game/MusicStreamState.h"

/**
 * @note Address: 0x800CDE7C
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Zeroes `g_musicStreamState` then sets its own +0 dispatch-case byte
 * to 1 - kicks the music-stream state machine (game/
 * MaybeUpdateMusicStreamState.c) directly into case 1 ("open the
 * stream file"), skipping the idle case 0. Sole caller is game/
 * ForwardVoidCallToFn800CDE7C.c's Thunk_800CCF74, GameBoot.c's own
 * BOOT_STAGE_MUSIC_STREAM_INIT handler.
 */
void InitMusicStreamState(void) {
    memset(&g_musicStreamState, 0, sizeof(g_musicStreamState));
    g_musicStreamState.phase = 1;
}
