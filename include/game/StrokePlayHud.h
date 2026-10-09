#ifndef GAME_STROKEPLAYHUD_H
#define GAME_STROKEPLAYHUD_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/DrawWidgetGlyphQuad.h"
#include "game/PadTriggerPopup.h"

/* Stroke Play's popup draw functions, indexed by a record's `kind`. */
extern void (*g_strokePlayPopupDrawFns[2])(PadTriggerPopupRecord *record, s32 textureId, f32 openness,
                                           f32 viewportWidth, f32 viewportHeight);

#endif
