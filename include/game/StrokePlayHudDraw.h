#ifndef GAME_STROKEPLAYHUDDRAW_H
#define GAME_STROKEPLAYHUDDRAW_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/DrawWidgetGlyphQuad.h"
#include "game/StrokePlayHud.h"

void DrawStrokePlayWidgetRecords(void);
void DrawStrokePlayWidgetText(WidgetRecord *record, FontAtlasContext *atlas);
void DrawStrokePlayOverlayPanel(f32 alpha);
void DrawStrokePlayPopupRecords(void);

/* Entry 1 of g_strokePlayPopupDrawFns: draws nothing. */
void DrawStrokePlayPopupNone(PadTriggerPopupRecord *record, s32 textureId, f32 openness, f32 viewportWidth,
                             f32 viewportHeight);

void DrawStrokePlayPopup(PadTriggerPopupRecord *record, s32 textureId, f32 openness, f32 viewportWidth,
                         f32 viewportHeight);

#endif
