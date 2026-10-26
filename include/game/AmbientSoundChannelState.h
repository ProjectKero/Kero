#ifndef GAME_AMBIENTSOUNDCHANNELSTATE_H
#define GAME_AMBIENTSOUNDCHANNELSTATE_H

#include <dolphin/types.h>

/* An array of 8 per-hardware-sound-channel entries, 8 bytes each:
 *
 *   - PlayAmbientTrack and StopAmbientTrack index it by channel (0-7);
 *     LevelStateExit stops channels 7 down to 2, and GameBoot plays
 *     tracks on channels 0 and 1 right after the language-select confirm.
 *   - UpdateAmbientSoundChannel, SetAmbientSoundChannelVolume and
 *     SetAmbientSoundChannel only touch slot [0]'s `phase`/
 *     `activeChannelPlus1`/`requestedChannelPlus1` fields: the ambient
 *     bookkeeping state lives in slot 0's first 3 bytes, alongside slot
 *     0's `loadedTrackId`.
 *
 * Byte 3 of each slot is never read or written. */
typedef struct AmbientSoundChannelState {
    s8 phase;                 /* +0x0: 0=idle, 1=channel active, 2=fading out before release
                                * (only ever touched on slot [0], by game/AmbientSoundChannel.c) */
    s8 activeChannelPlus1;    /* +0x1: 0 = none (slot [0] only, see above) */
    s8 requestedChannelPlus1; /* +0x2: 0 = "stop", written by SetAmbientSoundChannel (slot [0] only) */
    s8 pad0x3;                /* +0x3: never accessed */
    s32 loadedTrackId;        /* +0x4: currently-loaded track ID on this hardware channel, or -1 if
                                * none - read/written by PlayAmbientTrack and StopAmbientTrack across
                                * ALL 8 slots (real hardware channel indices 0-7) */
} AmbientSoundChannelState;


#endif
