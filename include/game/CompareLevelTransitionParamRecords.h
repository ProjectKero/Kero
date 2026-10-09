#ifndef GAME_COMPARELEVELTRANSITIONPARAMRECORDS_H
#define GAME_COMPARELEVELTRANSITIONPARAMRECORDS_H

#include <dolphin/types.h>
#include "game/WorldHubCourse.h"

int CompareLevelTransitionParamRecords(const void *elem1, const void *elem2);
void SetupChampionCourseHole(WorldHubCourse *course, s32 hole, s32 score);

#endif
