#include <stdlib.h>

#include "game/CompareLevelTransitionParamRecords.h"
#include "game/SaveSlotState.h"
#include "game/SortLevelTransitionPlayers.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/WorldHubCourse.h"


/**
 * @note Address: 0x80085054
 * @note Size: 0x7C
 * @note Match: 100%
 *
 * Sorts the transition's players with CompareLevelTransitionParamRecords,
 * then sets mode0/mode1 from g_holeModePairs by the current hole's mode.
 */
void SortLevelTransitionPlayers(void) {
    qsort(g_levelTransitionParams.players, g_levelTransitionParams.playerCount, sizeof(LevelTransitionPlayerRecord), CompareLevelTransitionParamRecords);

    g_levelTransitionParams.mode0 = g_holeModePairs[g_activeCourse->holes[g_currentSaveSlot->courseHole].mode][0];
    g_levelTransitionParams.mode1 = g_holeModePairs[g_activeCourse->holes[g_currentSaveSlot->courseHole].mode][1];
}
