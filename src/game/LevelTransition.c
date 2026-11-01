#include <stdlib.h>
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/SaveSlotState.h"
#include "game/SortLevelTransitionPlayers.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/WorldHubCourse.h"
#include <dolphin/types.h>

/**
 * @note Address: 0x800850E0
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * Sets up the level transition for hole `hole` of Champion mode course
 * `course`: Scooter as player 0 carrying `score`, and the course's rival
 * as player 1 with the hole's rules. The stage comes from g_activeCourse.
 * A course without a rival leaves exitReason 0.
 */
void SetupChampionCourseHole(WorldHubCourse *course, s32 hole, s32 score) {
    LevelTransitionParams *params = &g_levelTransitionParams;
    u8 variant;
    u8 rival;

    params->exitReason = LEVEL_MODE_CHAMPION;
    params->courseIndex = g_activeCourse->holes[hole].stage;
    params->playerCount = 1;
    params->players[0].id = 0;
    params->players[0].frogKind = 0;
    variant = g_currentSaveSlot->partyFrogs[0];
    if (variant != 0) {
        params->players[0].frogKind = variant - 1;
    }
    params->players[0].score = score;
    params->players[0].unused1 = 0;
    params->players[0].catapultKind = 0;
    params->players[0].padSlot = 0;
    params->players[0].controlScheme = g_currentSaveSlot->controllerLayout;
    rival = course->characterId;
    if (rival != 0) {
        params->playerCount = 2;
        params->players[1].id = course->characterId;
        params->players[1].frogKind = g_rivalPresetIds[course->characterId];
        params->players[1].unused1 = 0;
        params->players[1].catapultKind = 0;
        params->players[1].padSlot = -1;
        params->mode0 = g_holeModePairs[course->holes[hole].mode][0];
        params->mode1 = g_holeModePairs[course->holes[hole].mode][1];
        return;
    }
    params->exitReason = LEVEL_MODE_SOLO;
}

/**
 * @note Address: 0x800850D0
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Qsort comparator (see the sole real caller, game/SortLevelTransitionPlayers.c:
 * `qsort(g_levelTransitionParams + 4, g_levelTransitionParams[2], 0x24,
 * (_compare_function) CompareLevelTransitionParamRecords)`) - a plain
 * signed-32-bit subtraction of both records' `score`.
 */
int CompareLevelTransitionParamRecords(const void *elem1, const void *elem2) {
    return ((const LevelTransitionPlayerRecord *) elem1)->score - ((const LevelTransitionPlayerRecord *) elem2)->score;
}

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
