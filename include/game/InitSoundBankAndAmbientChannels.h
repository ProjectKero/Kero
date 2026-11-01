#ifndef _GAME_INITSOUNDBANKANDAMBIENTCHANNELS
#define _GAME_INITSOUNDBANKANDAMBIENTCHANNELS

#include <dolphin/types.h>

/* GetAppliedSoundMode through a forwarder. */
s32 GetSoundMode(void);

/* A no-op hook LevelStateUpdate calls with 0 (see game/GetSoundMode.c's own
 * doc comment). */
void OnLevelMessageClosed(s32 message);

void InitSoundBankAndAmbientChannels(void);

#endif
