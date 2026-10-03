#ifndef _GAME_FN_8006F550
#define _GAME_FN_8006F550

#include <dolphin/types.h>

void SetResultsWidgetText(s32 col, s32 row, char *text);

s32 TickResultsQuadWidget(void *self, s32 mode, u32 dtBits);

#endif
