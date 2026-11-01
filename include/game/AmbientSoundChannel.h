#ifndef GAME_AMBIENTSOUNDCHANNEL_H
#define GAME_AMBIENTSOUNDCHANNEL_H

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SongBank.h"
#include "game/AmbientSoundChannelState.h"

/* Frames left before the ambient channel may change again. */
extern u8 g_ambientSoundFadeTimer;

void UpdateAmbientSoundChannel(void);

void SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs);

void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne);

/* The real song-bank boot-time loader - see this header's own top
 * comment for the full writeup. Sole known caller: GameBoot's
 * boot-sequence switch, case 6.
 */
void LoadSongBank(void);

/* The decompressed songs.pack buffer, loaded by LoadSongBank and never freed. */
extern void *g_songBankBuffer;

/* Real global (.bss, 0x40 bytes = 8 slots * sizeof(AmbientSoundChannelState)).
 * Real storage/definition lives in game/DolphinRuntimeState.c. */
extern AmbientSoundChannelState g_ambientSoundChannelState[8];

void FadeMusicStreamVolume(s32 targetVolume, s32 durationMs);

void UpdateAmbientSoundChannelAndMusicStream(s32 elapsed);

#endif
