#include <dolphin/types.h>

extern u8 g_musicStreamState[0x70]; /* real backing storage: game/DolphinRuntimeState.c's own
                                      * `u8 g_musicStreamState[0x70]` - this music-stream state
                                      * machine's own persistent state blob (see
                                      * game/MaybeUpdateMusicStreamState.c's own extern comment
                                      * for the fullest field-layout writeup: +2 rate-select
                                      * flag, +3/+4 request/cancel flags, +8 filename pointer,
                                      * +0xe/+0x10/+0x12 a ramped current/target/step triplet). */

/**
 * @note Address: 0x800CDA2C
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Requests a new music stream: stores `filename` into the music-stream
 * state's own +8 filename pointer, splits `flags`' own low 2 bits
 * into +1 (bit 0) and +2 (bit 1, left unshifted), sets the +3 request
 * flag, and initializes both the +0xe "current" and +0x10 "target"
 * ramp fields to 0x7F00 (full volume, no ramp-in).
 */
void MaybeRequestMusicStreamStart(void *filename, s32 flags) {
    *(void **) (g_musicStreamState + 8) = filename;
    g_musicStreamState[1] = (u8) (flags & 1);
    g_musicStreamState[2] = (u8) (flags & 2);
    g_musicStreamState[3] = 1;
    *(u16 *) (g_musicStreamState + 0x10) = 0x7F00;
    *(u16 *) (g_musicStreamState + 0xE) = 0x7F00;
}
