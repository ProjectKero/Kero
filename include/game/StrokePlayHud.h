#ifndef GAME_STROKEPLAYHUD_H
#define GAME_STROKEPLAYHUD_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/WidgetRecord.h"
#include "game/DrawWidgetGlyphQuad.h"
#include "game/PadTriggerPopupManager.h"

/* Stroke Play's HUD layout on the HUD texture: [0]-[3] the message panel
 * (portrait, left cap, right cap, and the middle strip stretched between
 * the caps), [4] the panel's "more text" marker, [5] the large overlay
 * panel, [6]-[11] the pieces the kind-0 popup draw function uses. */
extern TexturedRect g_strokePlayHudRects[12];

/* Stroke Play's popup draw functions, indexed by a record's `kind`. */
extern void (*g_strokePlayPopupDrawFns[2])(PadTriggerPopupRecord *record, s32 textureId, f32 openness,
                                           f32 viewportWidth, f32 viewportHeight);

void DrawStrokePlayWidgetRecords(void);
void DrawStrokePlayWidgetText(WidgetRecord *record, FontAtlasContext *atlas);
void DrawStrokePlayOverlayPanel(f32 alpha);
void DrawStrokePlayPopupRecords(void);

#endif
