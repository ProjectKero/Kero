#ifndef GAME_SETRESULTSWIDGETTEXT_H
#define GAME_SETRESULTSWIDGETTEXT_H

#include <dolphin/types.h>

void SetResultsWidgetText(s32 col, s32 row, char *text);

s32 TickResultsQuadWidget(void *self, s32 mode, u32 dtBits);

#endif
