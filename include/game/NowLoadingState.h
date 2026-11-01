#ifndef GAME_NOWLOADINGSTATE_H
#define GAME_NOWLOADINGSTATE_H

#include <dolphin/types.h>
#include "game/CharacterStats.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/Actor.h"
#include "game/MotionSweep.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LevelPicwickMenuState.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/ActorSnapshot.h"
#include "game/ShotMeter.h"
#include "game/ChampionDraw.h"

/* Real 0-arg body (the logo router only reads g_pendingStageIndex/g_pendingLevelKind) -
 * declared with the slot's own `s32` elapsed-tick argument, which this
 * function never reads, to match g_gameStates' own update slot's type
 * (game/GameState.h's GameStateUpdateFunc), so the table can store it
 * without a cast. */
void UpdateNowLoadingState(s32 elapsedFrames);

void ExitNowLoadingState(void);

void InitNowLoadingState(void);

/* How UpdateNowLoadingState starts a course: 1 = attract mode, 2 = Stroke Play,
 * anything else = Champion. */
/* g_pendingLevelKind: which level game state NowLoadingState enters for a course. */
typedef enum LevelKind {
    LEVEL_KIND_CHAMPION = 0,
    LEVEL_KIND_ATTRACT = 1,
    LEVEL_KIND_STROKE_PLAY = 2
} LevelKind;

extern u8 g_pendingLevelKind;

#endif
