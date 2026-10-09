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

/* Real backing storage for a 0x7D20-byte .bss region (0x802624E0-
 * 0x8026A200), previously an unclaimed auto blob despite several of its
 * own objects already having real names/types confirmed by other files'
 * own extern declarations (g_levelTransitionParams game/GameState.h,
 * g_ambientSoundChannelState game/AmbientSoundChannel.c,
 * g_maybeDvdDriverState game/DiscErrorMessage.c/main.c, DriveInfo/
 * DriveBlock src/dolphin/os/OS.c, __OSErrorTable
 * include/dolphin/os/OSError.h, g_saveDataBuffer game/InitSoundEngineState.c,
 * g_fontAtlas0/g_fontAtlas1 game/Message.c, g_cardWorkerState/
 * g_cardWorkerThread game/CardWorkerState.h).
 * Claiming the range here (matching those existing declared types
 * exactly) doesn't change any behavior, just gives dtk a real owner for
 * the storage. Every byte here is zero-initialized (.bss has no
 * initializer content to get wrong), so only the SIZES need to be
 * correct, not any guessed field layout - most objects keep their raw
 * lbl_XXXXXXXX placeholder names and plain u8[] byte-array types since
 * their real structure isn't independently confirmed.
 * g_maybeDvdDriverState is declared here with a real bound (0x10CA
 * elements = 0x4328 bytes, the confirmed real size) even though its own
 * header declares it as an unbounded u32[] for consumers.
 * __OSErrorTable's real storage here is 0x44 bytes (17 elements), 4 bytes
 * larger than its header's declared OSErrorHandler[16] (0x40 bytes) -
 * kept as a plain byte array here rather than changing the public
 * 16-element type, since consumers only ever index 0-15.
 * g_ambientSoundChannelState is declared here with its real confirmed type
 * (AmbientSoundChannelState[8], see include/game/AmbientSoundChannelState.h
 * for the full derivation) rather than a raw u8[0x40] - this is a real
 * array of 8 per-hardware-channel entries, not a single struct.
 *
 * Definitions are listed in REVERSE address order: MWCC emits .bss in
 * reverse declaration order, so g_songBankState (declared first) lands
 * last and g_fadeState (declared last) lands at 0x802624E0. */

SoundBankState g_songBankState;
MusicStreamState g_musicStreamState; /* was u8 g_musicStreamState[0x70] - see include/game/MusicStreamState.h */
AmbientSoundChannelState g_ambientSoundChannelState[8];
Plane g_octreeHitPlane;
Vec g_skinnedVertices[0x100]; /* real type confirmed via game/BlendVertexSkinningWeights.c - a skinned-vertex scratch output buffer (256 * sizeof(Vec) == 0xC00), not an opaque byte blob or "lookup table" */
OSThread g_cardWorkerThread; /* real OSThread struct (sizeof matches exactly), the background card-job worker started by StartCardWorkerThread */
CardWorkerState g_cardWorkerState; /* real type include/game/CardWorkerState.h, see game/CardWorkerThread.c's own comment */
DvdDriveStatusThreadState g_dvdDriveStatusThreadState;
SaveDataBuffer g_saveDataBuffer;
SwitchList g_switchList;
BubblePostList g_bubblePosts;
Actor *g_candidateActors[30];
WeightedRollTables g_weightedRollTables;
Actor *g_gimmickModelActors[18];
ScratchDrawItemList g_scratchDrawItemList;
PairedTimedEventLogs g_pairedTimedEventLogs;
TargetRingSets g_targetRings;
TargetBoxes g_targetBoxes[1];
f32 g_mountaintopTierRadii[4];  /* real type per symbols.txt's own data:float detection - see game/SetMountaintopTier.c's own top comment */
TimingCountdown g_timingCountdown;
ConfigState g_configState; /* was u8 g_configState[0x18] - see include/game/ConfigState.h */
Mtx44 g_rotatingTexMtx;
TimedEventLogSet g_timedEventLogSet;
TimedEventLog3C g_timedEventLog; /* was u8 g_timedEventLog[0x3C] - see include/game/TimedEventLog3C.h */
TimedEventPhaseLogs g_timedEventPhaseLogs;
TimedEventLog3C g_timedEventPhaseLog; /* was u8 g_timedEventPhaseLog[0x3C] - see include/game/TimedEventLog3C.h. Real name/purpose unconfirmed; reset via game/ResetTimedEventPhaseLogs.c, appended to via game/AppendTimedEventPhaseLogEntry.c (the mirror of g_timedEventLog's own game/AppendTimedEventLogEntry.c forwarder). */
ActorCode11Config g_actorCode11Config;
MotionTrailBuffer g_motionTrailBuffer; /* was u8 g_motionTrailBuffer[0x130] - see include/game/MotionTrailBuffer.h */
SweepQuery g_sweepQuery;
Vec g_polygonScratch[64];
ScratchDrawItemList g_drawItemListCopy;
Actor *g_actorTable[640]; /* was u8 g_actorTable[0xA00] - real element type is s32 (a render-slot/actor handle), confirmed via every caller's own independently-declared `extern s32 g_actorTable[]`/`[640]` (15+ files, several with an explicit "640-entry render-slot-handle array" comment) and the real ×4-scaled indexing confirmed via disasm at game/KeroNatives_8002E934.c's own call sites (`slwi r0,r0,2` before the array access) - a u8 declaration here was never actually consistent with any real caller. Same total byte size (640*4 == 0xA00), zero layout change. */
ResolvedCourseHandle g_resolvedCourseHandle; /* was u8 g_resolvedCourseHandle[0x3C0] - see include/game/ResolvedCourseHandle.h */
FontAtlasContext g_fontAtlas0;
FontAtlasContext g_fontAtlas1; /* real type include/game/Message.h, see game/Message.c's own comment */
WidgetFormatArg g_eventMessageArgs[16];
LevelTransitionParams g_levelTransitionParams; /* was u8 g_levelTransitionParams[0xAC] - see include/game/LevelTransitionParams.h */
WorldHubCourse g_generatedCourse;
ScreenFadeOverlay g_screenFadeOverlay;
FadeState g_fadeState; /* was u8 g_fadeState[0x40] - see include/game/FadeState.h */
