#ifndef GAME_AMBIENTSOUNDCHANNELSTATE_H
#define GAME_AMBIENTSOUNDCHANNELSTATE_H

#include <dolphin/types.h>

/* RESOLVED 2026-09-04 (was previously flagged "not reconciled" in both
 * game/AmbientSoundChannel.c and game/AmbientSoundChannel_2.c): this is a
 * genuine array of 8 real per-hardware-sound-channel entries, stride 8
 * bytes (0x40 / 8 = 8, exact - no leftover bytes), NOT a single 3-flag-
 * byte struct. Confirmed via direct disasm of every landed function that
 * touches it:
 *
 *   - MaybePlayAmbientTrack (retail 0x800CC690): `slwi r7,channel,3;
 *     add r30/r31, base, r7` - real index math is channel*8, applied to
 *     the SAME base address as this global.
 *   - StopAmbientTrack (retail 0x800CC804, called as
 *     `for (j = 7; j >= 2; j--) StopAmbientTrack(j);` from
 *     game/LevelStateExit.c): identical `slwi r0,channelIndex,3` index
 *     math, confirming indices up to 7 are real (not just 0/1).
 *   - game/GameBoot.c calls `MaybePlayAmbientTrack(0, 0x14)` and
 *     `MaybePlayAmbientTrack(1, 0)` right after the language-select
 *     confirm - so indices 0 and 1 are exercised too. Combined with the
 *     0-7 sweep above, all 8 slots (0x40/8) are genuinely live.
 *   - MaybeUpdateAmbientSoundChannel/MaybeSetAmbientSoundChannelVolume/
 *     MaybeSetAmbientSoundChannel (retail 0x800CBA54/0x800CBB44/
 *     0x800CBB78, all TRUE 100% via `rawdiff obj vs src`) only ever touch
 *     FIXED offsets 0/1/2 from the global's base address - never indexed
 *     by a variable - which is exactly slot [0]'s own `phase`/
 *     `activeChannelPlus1`/`requestedChannelPlus1` fields below. This is
 *     NOT a separate/conflicting reading of the same memory: it's the
 *     dedicated "ambient" bookkeeping state living inside slot 0's own
 *     first 3 bytes, coexisting with slot 0's `loadedTrackId` (offset 4)
 *     the array-indexed functions above also use for that same slot.
 *
 * Byte 3 of each slot (the gap between the 3 flag bytes and the aligned
 * s32 track-id field) is never read or written by any landed code -
 * genuinely unconfirmed padding, not a real field. */
typedef struct AmbientSoundChannelState {
    s8 phase;                 /* +0x0: 0=idle, 1=channel active, 2=fading out before release
                                * (only ever touched on slot [0], by game/AmbientSoundChannel.c) */
    s8 activeChannelPlus1;    /* +0x1: 0 = none (slot [0] only, see above) */
    s8 requestedChannelPlus1; /* +0x2: 0 = "stop", written by MaybeSetAmbientSoundChannel (slot [0] only) */
    s8 pad0x3;                /* +0x3: unconfirmed, never accessed by any landed code */
    s32 loadedTrackId;        /* +0x4: currently-loaded track ID on this hardware channel, or -1 if
                                * none - read/written by MaybePlayAmbientTrack and StopAmbientTrack across
                                * ALL 8 slots (real hardware channel indices 0-7) */
} AmbientSoundChannelState;

/* Real global (.bss, 0x40 bytes = 8 slots * sizeof(AmbientSoundChannelState)).
 * Real storage/definition lives in game/DolphinRuntimeState.c. */
extern AmbientSoundChannelState g_ambientSoundChannelState[8];

#endif
