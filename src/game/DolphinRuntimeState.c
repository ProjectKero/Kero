#include <dolphin/types.h>
#include "game/GetTimingPressError.h"
#include "game/InitBubblePost.h"
#include "game/TargetExtraData.h"
#include "game/MountaintopExtraData.h"
#include "game/DolphinRuntimeState.h"
#include "game/SaveSlotState.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include <dolphin/dvd.h>
#include <dolphin/mtx.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/AmbientSoundChannelState.h"
#include "game/CardWorkerState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/ScreenFade.h"
#include "game/FadeState.h"
#include "game/MotionTrailBuffer.h"
#include "game/MusicStreamState.h"
#include "game/SoundBankState.h"
#include "game/ResolvedCourseHandle.h"
#include "game/TimedEventLog3C.h"
#include "game/ConfigState.h"
#include "game/SweepQuery.h"
#include "game/PickedActors.h"
#include "game/Actor.h"
#include "game/SwitchList.h"
#include "game/DrawItemList.h"
#include "game/DvdDriveStatusThread.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/TimedEventLogSet.h"
#include "game/TimedEventPhaseLogs.h"
#include "game/PairedTimedEventLogs.h"
#include "game/ActorCode11Config.h"
#include "game/ActorCode11.h"
#include "game/PlaneOutcode.h"
#include "game/SceneCamera.h"
#include "game/WeightedRollTable.h"
#include "game/GameSystem.h"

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
