#ifndef _GAME_SOUNDMODE
#define _GAME_SOUNDMODE

#include <dolphin/types.h>

void SetSoundMode(s32 mode);

s32 GetSfxEmitterExtraDataSize(void);

void SetBgmVolume(s32 level);

/* Master volume for each Options-menu volume setting. */
extern s8 g_volumeLevels[4];

void SetSeVolume(s32 level);

#endif
