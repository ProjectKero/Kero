#ifndef GAME_LEVELTRANSITION_H
#define GAME_LEVELTRANSITION_H

#include <dolphin/types.h>
#include "game/WorldHubCourse.h"

void SortLevelTransitionPlayers(void);

int CompareLevelTransitionParamRecords(const void *elem1, const void *elem2);
void SetupChampionCourseHole(WorldHubCourse *course, s32 hole, s32 score);

#endif
