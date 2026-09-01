#ifndef _GAME_UIMESSAGEUPDATE
#define _GAME_UIMESSAGEUPDATE

#include <dolphin/types.h>

void MaybeSetTextTarget(u32 a, f32 b, s32 c);
void MaybeResetTextWindows(void);
void MaybeSetTextRenderState(void);
void MaybeSwapFrameBuffer(void);
void MaybeRestoreRenderState(void);
void MaybeUpdateTextDisplay(void);

#endif
