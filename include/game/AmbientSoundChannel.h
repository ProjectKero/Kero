#ifndef GAME_AMBIENTSOUNDCHANNEL_H
#define GAME_AMBIENTSOUNDCHANNEL_H

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/SongBank.h"

/* Frames left before the ambient channel may change again. */
extern u8 g_ambientSoundFadeTimer;

void UpdateAmbientSoundChannel(void);

void SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs);

void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne);

/* The real song-bank boot-time loader - see this header's own top
 * comment for the full writeup. Sole known caller: game/GameBoot.c's
 * boot-sequence switch, case 6.
 */
void LoadSongBank(void);

/* The decompressed songs.pack buffer, loaded by LoadSongBank and never freed. */
extern void *g_songBankBuffer;

#endif
