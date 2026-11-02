#ifndef _GAME_SOUNDGLUE
#define _GAME_SOUNDGLUE

#include <dolphin/types.h>

/* Boot stage 7: starts the music stream (InitMusicStreamState). */
void InitMusicStream(void);

/* GetAppliedSoundMode through a forwarder. */
s32 GetSoundMode(void);

/* A no-op hook LevelStateUpdate calls with 0. */
void OnLevelMessageClosed(s32 message);

void InitSoundBankAndAmbientChannels(void);

#endif
