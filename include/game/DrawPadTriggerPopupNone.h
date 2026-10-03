#ifndef GAME_DRAWPADTRIGGERPOPUPNONE_H
#define GAME_DRAWPADTRIGGERPOPUPNONE_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"

/* Entry 1 of g_padTriggerPopupDrawFns: draws nothing. */
void DrawPadTriggerPopupNone(PadTriggerPopupRecord *record, s32 texture, f32 openness);

#endif
