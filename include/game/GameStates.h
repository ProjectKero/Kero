#ifndef GAME_GAMESTATES_H
#define GAME_GAMESTATES_H

#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/FrontEnd.h"
#include "game/SetLanguageStringTables.h"
#include "game/CardFileRecordScan.h"
#include "game/GameBoot.h"
#include "game/RenderPipelineState.h"
#include "game/RenderPipeline.h"
#include "game/game.h"
#include "game/CharacterStats.h"
#include "game/LevelTransitionParams.h"
#include "game/LocalizedText.h"
#include "game/Actor.h"
#include "game/MotionSweep.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ThrowResultScreen.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/ActorSnapshot.h"
#include "game/ShotMeter.h"
#include "game/ChampionDraw.h"
#include "game/VibrationWaveformChannel.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>

void RunBootSequence(void);

void MainLoop(void);

/* g_useAsyncDvdRead (0x8029C054, was misnamed g_useSyncDvdRead) selects
 * between ServiceStreamBuffer's/ServiceLargeStreamBuffer's sync vs async DVD read path -
 * nonzero = async (DVDReadAsyncPrio + status-polling loop, which services
 * g_dvdStreamStatusCallback so a lengthy loading-screen read can detect a
 * disc error while it waits), zero = plain sync (DVDReadPrio, the default).
 * All 3 true 100% (game/StreamBuffer.c, game/ServiceLargeStreamBuffer.c x2), both
 * setters below true 100% too (game/DvdReadMode.c). SetSyncDvdRead (was
 * misnamed SetAsyncDvdRead) forces the plain-sync default; SetDvdReadMode's
 * `useAsync` is a raw passthrough store - every known real caller passes 1
 * (confirmed via direct DOL bytes) to switch to the async+polling path for
 * the duration of its own DVD asset-loading phase, then calls
 * SetSyncDvdRead() afterward to restore the default. See
 * game/DvdReadMode.c's own extern comment for the full resolved evidence. */
extern BOOL g_useAsyncDvdRead;

/* Two .sbss bytes beside g_frameTimeNeedsReset that boot zeroes; nothing else
 * is known to read or write them. */
extern u8 g_unusedBootFlag0;

extern u8 g_unusedBootFlag1;

/* The stage the next level/results state loads, a g_stateAssetTable index;
 * UpdateNowLoadingState routes on it (0 = the world hub, 7 = the save screen,
 * 0x20-0x24 = the award screens, 8 and up = a course). */
extern u16 g_pendingStageIndex;

/* The 4-channel pad rumble table (0x24 bytes per channel), allocated at boot
 * by InitPadRumbleChannelTable. */
extern PadRumbleTable *g_padRumbleChannels;

/* Frame pacing and reset state driven by MainLoop (game/MainLoop.c). */
extern u32 g_retraceCount;            /* VI retrace counter at the current frame */

extern u32 g_frameStartRetraceCount;  /* retrace count when the frame began */

extern BOOL g_use60HzUpdate;

extern u32 g_resetComboHoldCounter;   /* frames the reset button combo has been held */

extern s8 g_frameTimeNeedsReset;      /* set on state changes so the next frame's elapsed time is clamped */

/* SetCopyClearParams' color argument, stored into g_renderState.clearColor. 0 (black) everywhere except the stroke play and attract mode transition phases, which tint it per planet. */
extern s32 g_textClearColor;

#endif
