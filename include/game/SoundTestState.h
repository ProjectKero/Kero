#ifndef GAME_SOUNDTESTSTATE
#define GAME_SOUNDTESTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h" /* PadSlot */

/* Sound-test debug menu (game state 6) context: allocated by
 * MaybeInitSoundTestState, freed by MaybeExitSoundTestState
 * (game/SoundTestStateCluster.c). */
typedef struct SoundTestState {
    PadSlot *pads[4];  /* 0x00: per-slot UpdatePadSystem cache; slot 0 re-read from g_padStatus on frame 0 only */
    s32 horizAccel;    /* 0x10: stick-X accelerating scroll counter (+-0x1F4 threshold) */
    s32 vertAccel;     /* 0x14: stick-Y accelerating scroll counter (+-0x1F4 threshold) */
    u8 tab;            /* 0x18: 0=SFX, 1=VOX, 0xFF=exit requested */
    u8 pad19;          /* 0x19 */
    u16 sfxIndex;      /* 0x1A: index into the 8-byte-stride SFX name table */
    u16 voxIndex;      /* 0x1C: index into the 77-entry VOX name table, wraps mod 77 */
    u8 pad1E[2];       /* 0x1E */
    u32 sfxHandle;     /* 0x20: PlaySfx return, closed via AlsoForwardToSndFXKeyOff */
} SoundTestState;      /* 0x24 */

/* g_soundTestState is an 8-byte .sbss object (symbols.txt size:0x8): a
 * SoundTestState* in the first 4 bytes + 4 reserved bytes. The sound-test
 * cluster reads/writes only the pointer (offset 0). It must stay 8 bytes -
 * shrinking to a bare 4-byte pointer shifts the adjacent .sbss symbols and
 * breaks the DOL checksum. */
typedef struct SoundTestStateRef {
    SoundTestState *ptr;  /* 0x00: the context while game state 6 is active; NULL otherwise */
    u8 pad[4];            /* 0x04: reserved (keeps the 8-byte .sbss slot) */
} SoundTestStateRef;      /* 0x08 */

extern SoundTestStateRef g_soundTestState;

#endif
