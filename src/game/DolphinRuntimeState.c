#include "game/WorldHubCourse.h"
#include "game/GameState.h"
#include "game/Font.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/ResolvedCourseHandle.h"
#include "game/Actor.h"
#include "game/GameSystem.h"
#include "game/LevelTransitionParams.h"
#include "game/WidgetRecord.h"
#include "musyx/musyx.h"

/* The game's first block of uninitialized globals. Each later file's
 * globals are defined in that file. MWCC emits .bss in reverse declaration
 * order, so g_fadeState (declared last) comes first. */

/* The actor of each render slot, indexed by slot - 1. */
Actor *g_actorTable[640];
ResolvedCourseHandle g_resolvedCourseHandle;
FontAtlasContext g_fontAtlas0;
FontAtlasContext g_fontAtlas1;
WidgetFormatArg g_eventMessageArgs[16];
LevelTransitionParams g_levelTransitionParams;
WorldHubCourse g_generatedCourse;
ScreenFadeOverlay g_screenFadeOverlay;
FadeState g_fadeState;

/* The first small uninitialized globals, also in reverse order: the current
 * level, the main loop's pad, and the game-state machine's indices and flags. */
LevelData *g_levelData;
PadSlot *g_padStatus;
s16 g_prevGameStateIndex;
s16 g_nextGameStateIndex;
s32 g_gameStateFlags;
s16 g_gameStateIndex;
