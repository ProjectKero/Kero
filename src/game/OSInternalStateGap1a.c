#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/GameSettings.h"
#include "game/SoundTestState.h"
#include "game/MainLoop.h"
#include "game/PicwickState.h"
#include "game/ResetLevelExitGlobalsGroupB.h"
#include "game/HubItem.h"
#include "game/SaveSlotSelectState.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/SelectScreenState.h"
#include "game/ActorManager.h"

/* Retail .sbss storage, including real unreferenced gaps. Definitions are in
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

OSTime __OSStartTime;  /* was lbl_8029C1F8 */
int __OSInIPL;  /* was lbl_8029C1F0 */
void *__OSSavedRegionStart;  /* size 0x4 */
void *__OSSavedRegionEnd;  /* was lbl_8029C1E8, size 0x4 */
u8 OSExceptionTable[0x4];  /* was lbl_8029C1E4 */
u8 AreWeInitialized[0x4];  /* was lbl_8029C1E0 */
u8 ZeroPS[0x8];  /* was lbl_8029C1D8 */
u8 ZeroF[0x8];  /* was lbl_8029C1D0 */
int __OSIsGcam;  /* was lbl_8029C1CC */
u8 BI2DebugFlagHolder[0x4];  /* was lbl_8029C1C8 */
u8 BI2DebugFlag[0x4];  /* was lbl_8029C1C4 */
u8 BootInfo_OS[0x4];  /* was lbl_8029C1C0 */
void* lbl_8029C1BC;  /* real type: cached RingBuffer* handle from fn_800A112C - see game/Message.c's own FlushTextRingSegment1/2 (RingBuffer*) and game/InitTextStringData.c (the real initializer that fills it in) */
void* lbl_8029C1B8;  /* real type: cached RingBuffer* handle from fn_800A112C, decompressed g_fontAtlas0/g_fontAtlas1 glyph data - see game/InitTextStringData.c */
u8 lbl_8029C1B4[0x4];
u8 g_ambientSoundFadeTimer;  /* was lbl_8029C1B0 */
u8 lbl_8029C1AC[0x4];
SoundTestState *g_soundTestState;
u8 lbl_8029C1A0[0x8];
u8 lbl_8029C19C[0x4];
VsArenaSetupState *g_vsArenaSetupState;
/* Real type of this 8-byte reservation: a pointer to a small pad-trigger/
 * popup-handle manager blob (a 4-byte header - active-slot bitmask byte at
 * +1 - followed by up to 8 fixed-stride 0x104-byte records) in its first
 * 4 bytes, plus 4 confirmed-untouched trailing bytes - see
 * game/fn_800BC168.c, game/ReleasePadTriggerPopupRecord.c and game/UpdateActivePadTriggerPopupRecords.c (all 3
 * dereference the first 4 bytes as a single pointer via
 * `lwz rX, -0x7ab0(r13)`). Sole writer is game/
 * ResetPadTriggerRecordManager.c (allocates/frees it) - MaybeInitActorVec6AndAngleFields
 * (still unclaimed, address-contiguous right after) was an earlier,
 * incorrect guess at this role. The trailing 4 bytes are confirmed
 * genuinely untouched by ANY code project-wide (elfutil.find_sda_refs
 * over the whole .text section returns zero hits for 0x8029C194).
 *
 * Deliberately kept as ONE struct rather than 2 separate `void*`/`u8[4]`
 * globals: with 2 separate tentative definitions, MWCC's default
 * `-common on` bss-merging reordered them (confirmed via objdump on the
 * compiled .o: the pointer landed AFTER the padding within this file's own
 * .sbss layout, dropping this unit's own report.json data-match score from
 * 100% to ~99% even though the underlying bytes are all-zero either way).
 * A single struct's members can never be reordered by any
 * standard-conforming compiler, so this is immune to that class of bug. */
struct {
    void *ptr;
    u8 unused[0x4];
} lbl_8029C190;
u8 lbl_8029C188[0x8];
u8 lbl_8029C180[0x8];
u8 lbl_8029C17C[0x4];
u8 lbl_8029C178[0x4];
u8 lbl_8029C174;
u8 lbl_8029C170[0x4];
u8 lbl_8029C16C[0x4];
SaveSlotSelectState *g_saveSlotSelectState;
u8 lbl_8029C15C[0xC];  /* real: 6-element s16 array, see game/NewGameSetup.c's own extern; needs -sdata/-sdata2 12 (see this Object's configure.py entry) to compile into .sbss like retail, since unclaimed passthrough code (MaybeInitLevelStateAttractMode etc.) references it via sda21 */
u8 lbl_8029C158[0x4];
u8 lbl_8029C156;
u8 lbl_8029C155;
u8 lbl_8029C154;
u8 lbl_8029C150[0x4];
u8 lbl_8029C14C[0x4];
u8 lbl_8029C148;
u8 lbl_8029C144[0x4];
u8 lbl_8029C142;
u8 lbl_8029C141;
u8 lbl_8029C140;
u8 lbl_8029C138[0x8];
u8 lbl_8029C130[0x8];
u8 lbl_8029C12C[0x4];
u8 lbl_8029C124[0x8];
u8 lbl_8029C120[0x4];
u8 lbl_8029C118[0x8];
u8 lbl_8029C114[0x4];
u8 lbl_8029C110[0x4];
u8 lbl_8029C108[0x8];
u8 lbl_8029C100[0x8];
u8 lbl_8029C0F8[0x8];
u8 lbl_8029C0F0[0x8];
u8 lbl_8029C0EC[0x4];
u8 lbl_8029C0E8[0x4];
u8 lbl_8029C0E0[0x8];
u8 lbl_8029C0D8[0x8];
u8 lbl_8029C0D0[0x8];
u8 lbl_8029C0C8[0x8];
u8 lbl_8029C0C4;
void *g_picwickState;
u8 lbl_8029C0B8[0x8];
s32 lbl_8029C0B4;
s32 lbl_8029C0B0;  /* size 0x4 */
u8 lbl_8029C0AC[0x4];
SelectScreenState g_selectScreenState;
u8 lbl_8029C0A4[0x4];
u8 lbl_8029C0A0[0x4];
u8 lbl_8029C09C[0x4];
HubItem *g_hubState;
u8 lbl_8029C090[0x8];
u8 lbl_8029C088[0x8];
u32 g_frameStartRetraceCount;  /* was lbl_8029C084, size 0x4 */
u32 g_retraceCount;  /* was lbl_8029C080, size 0x4 */
s8 g_frameTimeNeedsReset;
u8 lbl_8029C07D;
u8 lbl_8029C07C;
u32 g_resetComboHoldCounter;  /* size 0x4 */
ActorManager *g_actorManager;
u8 lbl_8029C070[0x2];
BOOL g_use60HzUpdate;  /* size 0x4 */
u8 lbl_8029C068[0x4];
GameSettings g_gameSettings;  /* was lbl_8029C060, real: {soundModeOffset, soundConfigByte0/1/2, language, pad6[2]} - see include/game/GameSettings.h */
