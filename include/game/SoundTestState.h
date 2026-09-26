#ifndef GAME_SOUNDTESTSTATE
#define GAME_SOUNDTESTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h" /* PadSlot */

/* Sound-test debug menu (game state 6) context, 0x24 bytes:
 * GameHeapAlloc(0x24)+memset in MaybeInitSoundTestState (game/SoundTestStateCluster.c),
 * stored in lbl_8029C1A8, freed in MaybeExitSoundTestState.
 * Every width confirmed against MaybeUpdateSoundTestSelection's disasm
 * (0x800C69D4): pads lwz/stw, accel counters lwz/stw, tab lbz/stb,
 * indices lhz/sth (real unsigned, per that function's header note),
 * handle lwz/stw. */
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

#endif
