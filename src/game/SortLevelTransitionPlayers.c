#include <dolphin/types.h>
#include <stdlib.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/PlanetSelectState.h"
#include "game/PlanetSelect.h"
#include "game/SaveSlotState.h"
#include "game/SortLevelTransitionPlayers.h"


/**
 * @note Address: 0x80085054
 * @note Size: 0x7C
 * @note Match: 100.00% (fuzzy)
 *
 * Sorts the transition's players with CompareLevelTransitionParamRecords,
 * then sets mode0/mode1 from g_holeModePairs by the current hole's mode.
 */
void SortLevelTransitionPlayers(void) {
    qsort(g_levelTransitionParams.players, g_levelTransitionParams.playerCount, sizeof(LevelTransitionPlayerRecord), CompareLevelTransitionParamRecords);

    g_levelTransitionParams.mode0 = g_holeModePairs[g_activeCourse->holes[g_currentSaveSlot->courseHole].mode][0];
    g_levelTransitionParams.mode1 = g_holeModePairs[g_activeCourse->holes[g_currentSaveSlot->courseHole].mode][1];
}
