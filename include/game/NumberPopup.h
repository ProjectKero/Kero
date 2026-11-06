#ifndef GAME_NUMBERPOPUP_H
#define GAME_NUMBERPOPUP_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/FadeSequenceExtraData.h"
#include "game/Scene.h"

/* Glyph width and half height of a number popup's two sizes. */
extern f32 g_numberPopupGlyphWidth[2];
extern f32 g_numberPopupGlyphHalfHeight[2];

s32 TickNumberPopup(Scene *scene, Actor *actor);
void TickNumberPopupPulse(Scene *scene, Actor *actor, FadeSequenceExtraData *popup, f32 dt);
void SetNumberPopupMode(struct Actor *ctx, s32 kind, f32 timer, f32 unused);
Actor *SpawnNumberPopup(s32 mode, s32 signFlags, s32 sizeKind, s32 minDigits, s32 value, Actor *owner);
void DrawNumberPopup(SceneView *view, Actor *node);

void QueueCallbackNodeDraw(SceneView *view, Actor *node);

#endif
