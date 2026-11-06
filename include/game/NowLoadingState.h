#ifndef GAME_NOWLOADINGSTATE_H
#define GAME_NOWLOADINGSTATE_H

#include <dolphin/types.h>

/* The logo router only reads g_pendingStageIndex/g_pendingLevelKind. It
 * takes the `s32` elapsed-tick argument of g_gameStates' update slot
 * (GameStateUpdateFunc) without reading it, so the table can store it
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
