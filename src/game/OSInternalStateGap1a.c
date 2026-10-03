#include "game/ShopState.h"
#include "game/GashaponState.h"
#include "game/VsSetupWizardState.h"
#include "game/UvJitterScratch.h"
#include "game/ScorecardContext.h"
#include "game/ActorCode7ExtraData.h"
#include "game/CandidateActors.h"
#include "game/BottleCapGallery.h"
#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/GameSettings.h"
#include "game/SoundTestState.h"
#include "game/JpTitleState.h"
#include "game/MainLoop.h"
#include "game/PicwickState.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/AllocWidgetRecord.h"
#include "game/BottleCapState.h"
#include "game/ResultsScreenContext.h"
#include "game/GetEndingStateByte.h"
#include "game/FrontEndState.h"
#include "game/SaveSlotSelectState.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/SelectScreenState.h"
#include "game/Scene.h"
#include "game/Message.h"
#include "game/SongBank.h"
#include "game/HolePreviewState.h"
#include "game/PadTriggerPopup.h"
#include "game/InitGashaponState.h"
#include "game/SetCurrentActorContext.h"
#include "game/UpdateRotatingTexMatrix.h"
#include "game/InitVsSetupState.h"
#include "game/InitJpTitleState.h"
#include "game/FindGroundHeightWithOctree.h"
#include "game/InitPadRumbleChannelTable.h"
#include "thp/THPPlayer.h"
#include "game/ResourceSlotTable.h"

/* Retail .sbss storage. The sAlignPad arrays are the padding the linker put
 * between units to keep each unit's .sbss 8-byte aligned; nothing
 * references them. Definitions are in
 * reverse address order: MWCC emits unreferenced .bss/.sbss in reverse. */
#pragma force_active on

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C060-0x8029C200,
 * between main.c and dolphin/os/OSAlarm.c's own AlarmQueue claim. This was
 * originally part of a single "gap1" spanning 0x8029C060-0x8029C248, but 3
 * scope:local fields inside that span (AlarmQueue/__OSArenaHi/
 * InterruptHandlerTable) are each already real statics in their OWN owning
 * file (OSAlarm.c/OSArena.c/OSInterrupt.c respectively) - the retail
 * passthrough objects that reference them by name need the definition to
 * live in that same TU, not in an unrelated synthetic file (a `static`
 * declaration here isn't cross-object-visible, and even a matching
 * non-static name here still leaves the wrong TU as far as the original
 * link order's local-scope resolution is concerned). So this SDK-rich
 * region is split into one file per contiguous run of NOT-already-owned
 * bytes, with each already-owned field's storage claimed by its real file
 * instead (extending that file's own splits.txt range) - see
 * game/OSInternalStateGap4.c's own top comment for the sibling case of a
 * scope:local field (resetFuncRegistered$70) that can't be reproduced at
 * all and is deliberately left unclaimed instead. All zero-initialized -
 * only sizes need to be correct. Real names are preserved in each
 * declaration's own comment for future reference. */

RingBuffer *g_textStringData;
RingBuffer *g_fontAtlasData;
void *g_songBankBuffer;
u8 g_ambientSoundFadeTimer;  /* was lbl_8029C1B0 */
static u8 sAlignPad19[0x4];
SoundTestState *g_soundTestState;
static u8 sAlignPad18[0x4];
HolePreviewState *g_holePreviewState;
static u8 sAlignPad17[0x4];
VsArenaSetupState *g_vsArenaSetupState;
static u8 sAlignPad16[0x4];
PadTriggerPopupManager *g_padTriggerPopupManager;
static u8 sAlignPad15[0x4];
WidgetRecordManager *g_widgetRecordManager;
static u8 sAlignPad14[0x4];
s32 g_resourceSlotCount;
TextureCacheEntry *g_resourceSlotTable;
void *g_resourceSlotBlob;
u8 g_endingVariant;
void *g_endingState;
static u8 sAlignPad13[0x4];
SaveSlotSelectState *g_saveSlotSelectState;
u16 g_attractCourseOrder[6];
f32 g_attractModeTime;
u8 g_strokePlaySelected;
u8 g_strokePlayAngleVariant;
u8 g_strokePlayCameraStarted;
f32 g_strokePlayPhaseTime;
f32 g_strokePlayFrozenPower;
u8 g_strokePlayRampUp;
f32 g_strokePlayRamp;
u8 g_strokePlayThrowKind;
u8 g_scriptCounter;
u8 g_useEventTick;
static u8 sAlignPad12[0x4];
BottleCapGallery *g_bottleCapState;
s32 g_pickedLoadCount[2];
s32 g_pickedCount;
Actor *g_pickedActors[2];
s32 g_candidateCount;
s32 g_pickedIndex[2];
Actor *g_currentSpiderweb;
s32 g_pickedActorsSettled;
static u8 sAlignPad11[0x4];
JpTitleState *g_jpTitleState;
static u8 sAlignPad10[0x4];
VsSetupWizard *g_vsSetupState;
static u8 sAlignPad9[0x4];
THPPlayer *g_thpPlayer;
static u8 sAlignPad8[0x4];
ScorecardContext *g_scorecardContext;
Actor *g_currentActor;
void *g_currentActorExtra;
static u8 sAlignPad7[0x4];
GashaponState *g_gashaponState;
static u8 sAlignPad6[0x4];
ResultsScreenContext *g_resultsScreenContext;
static u8 sAlignPad5[0x4];
ShopState *g_shopState;
static u8 sAlignPad4[0x4];
f32 g_texMtxRotateTime;
u8 g_picwickFromShop;
PicwickScreen *g_picwickState;
f32 g_uvJitterScratch[2];
s32 g_actorCode03KindOneCount;
s32 g_actorCode03KindTwoCount;  /* size 0x4 */
static u8 sAlignPad3[0x4];
SelectScreenState g_selectScreenState;
Actor *g_actorCode07Sfx;
ActorCode7Body *g_actorCode07ActiveBody;
static u8 sAlignPad2[0x4];
FrontEndState *g_frontEndState;
static u8 sAlignPad1d[0x4];
static u8 sAlignPad1c;
static u8 sAlignPad1b;
static u8 sAlignPad1a;
u8 g_pendingPlayMode;
static u8 sAlignPad0[0x4];
Vec *g_groundHitPosition;
u32 g_frameStartRetraceCount;  /* was lbl_8029C084, size 0x4 */
u32 g_retraceCount;  /* was lbl_8029C080, size 0x4 */
s8 g_frameTimeNeedsReset;
u8 g_unusedBootFlag1;
u8 g_unusedBootFlag0;
u32 g_resetComboHoldCounter;  /* size 0x4 */
Scene *g_scene;
u16 g_pendingStageIndex;
BOOL g_use60HzUpdate;  /* size 0x4 */
PadRumbleTable *g_padRumbleChannels;
GameSettings g_gameSettings;  /* was lbl_8029C060, real: {soundModeOffset, soundConfigByte0/1/2, language, pad6[2]} - see include/game/GameSettings.h */
