#ifndef GAME_DRAWSTROKEPLAYPOPUPNONE_H
#define GAME_DRAWSTROKEPLAYPOPUPNONE_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"

/* Entry 1 of g_strokePlayPopupDrawFns: draws nothing. */
void DrawStrokePlayPopupNone(PadTriggerPopupRecord *record, s32 textureId, f32 openness, f32 viewportWidth,
                             f32 viewportHeight);

#endif
