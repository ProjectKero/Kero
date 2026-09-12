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
 *
 * First-time decompile of a previously fully-unclaimed gap. Real 2-arg
 * signature (filename pointer, flags) confirmed via m2c/ground-truth
 * disasm. Stores `filename` into the music-stream state's own +8
 * filename pointer, splits `flags`' own low 2 bits into +1 (bit 0) and
 * +2 (bit 1, left unshifted - the same +2 "rate-select flag"
 * game/MaybeUpdateMusicStreamState.c's own dispatcher already reads),
 * sets the +3 request flag, and initializes both the +0xe "current" and
 * +0x10 "target" ramp fields to the same starting value 0x7F00 (the max
 * of the same 0x7F-scale volume range game/MaybeUpdateMusicStreamState.c's
 * own volume computation uses) - i.e. requests a new stream starting at
 * full volume with no ramp-in. 3 real callers found in
 * game/sweep/sweep_800CC44C.c (still an m2c-raw file, not independently
 * landed), all passing a filename pointer and a small 0-3 flag value.
 * Real struct/field names beyond what's cited above unconfirmed.
 *
 * TRUE 100%.
 */
void MaybeRequestMusicStreamStart(void *filename, s32 flags) {
    *(void **) (g_musicStreamState + 8) = filename;
    g_musicStreamState[1] = (u8) (flags & 1);
    g_musicStreamState[2] = (u8) (flags & 2);
    g_musicStreamState[3] = 1;
    *(u16 *) (g_musicStreamState + 0x10) = 0x7F00;
    *(u16 *) (g_musicStreamState + 0xE) = 0x7F00;
}
