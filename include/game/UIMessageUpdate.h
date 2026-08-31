#ifndef _GAME_UIMESSAGEUPDATE
#define _GAME_UIMESSAGEUPDATE

#include <dolphin/types.h>

void MaybeSetMessageBoxTarget(u32 a, f32 b, s32 c);
void MaybeResetMessageBoxWindows(void);
void MaybeDrawMessageBoxBackground(void);
void MaybeAdvanceMessageBoxFrame(void);
void MaybeRestoreMessageBoxRenderState(void);
void MaybeUpdateMessageBoxDisplay(void);

#endif
