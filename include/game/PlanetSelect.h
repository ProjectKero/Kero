#ifndef GAME_PLANETSELECT_H
#define GAME_PLANETSELECT_H

#include <dolphin/types.h>
#include "game/PlanetSelectState.h"
#include "game/Scene.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/GameSystem.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"

void DrawPlanetSelectScene(PlanetSelectState *state, Scene *scene, f32 dt);
s32 PlanetSelectConfirmPhase(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

/* Entry 0 of g_planetSelectPhaseHandlers; PlanetSelectConfirmPhase above is
 * entry 1. Both have the PlanetSelectPhaseFn signature (state, trg-OR,
 * held-OR, dt) - see PlanetSelectState.h. */
s32 PlanetSelectPickPhase(PlanetSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

void UpdatePlanetSelectState(s32 elapsedFrames);
void ExitPlanetSelectState(void);

/* GAME_STATE_PLANET_SELECT (14)'s init (update and exit are above) - see
 * game/PlanetSelectState.h for the state struct. This is VS mode's planet
 * picker, the 3D carousel of the five planets; Champion mode's opponent
 * picker in the world hub (state 3) shows the same carousel through its own
 * code (RotateWorldCarousel is shared). */
void InitPlanetSelectState(void);

#endif
