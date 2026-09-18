#ifndef _GAME_SETTEVPRESETA
#define _GAME_SETTEVPRESETA

#include <dolphin/types.h>

void MaybeSetTevPresetA(s32 flush);
void MaybeSetTevPresetB(s32 flush);
void MaybeSetTexturedBlendState(void);
void MaybeEnableBlendingA(void);
void MaybeEnableBlendingB(void);

#endif
