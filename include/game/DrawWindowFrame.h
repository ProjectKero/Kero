#ifndef GAME_DRAWWINDOWFRAME_H
#define GAME_DRAWWINDOWFRAME_H

#include <dolphin/types.h>

/* Two identical copies of the window frame draw (retail has both, side by side). */
void DrawWindowFrame(void *window, f32 *pos);
void DrawWindowFrameCopy(void *window, f32 *pos);

#endif
