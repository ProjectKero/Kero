#ifndef GAME_MAINLOOP_H
#define GAME_MAINLOOP_H

#include <dolphin/types.h>

/* Frame pacing and reset state driven by MainLoop (game/MainLoop.c). */
extern u32 g_retraceCount;            /* VI retrace counter at the current frame */
extern u32 g_frameStartRetraceCount;  /* retrace count when the frame began */
extern BOOL g_use60HzUpdate;
extern u32 g_resetComboHoldCounter;   /* frames the reset button combo has been held */
extern s8 g_frameTimeNeedsReset;      /* set on state changes so the next frame's elapsed time is clamped */

#endif
