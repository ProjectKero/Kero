#include <dolphin/types.h>
#include "game/GameSettings.h"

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

GameSettings g_gameSettings;  /* was lbl_8029C060, real: {soundModeOffset, soundConfigByte0/1/2, language, pad6[2]} - see include/game/GameSettings.h */
u8 lbl_8029C068[0x4];
u8 g_use60HzUpdate[0x4];
u8 lbl_8029C070[0x2];
static u8 gap1_0_8029C072_bss[0x2];
u8 g_actorManager[0x4];
u8 g_resetComboHoldCounter[0x4];
u8 lbl_8029C07C[0x1];
u8 lbl_8029C07D[0x1];
u8 g_frameTimeNeedsReset[0x1];
static u8 gap1_1_8029C07F_bss[0x1];
u8 g_retraceCount[0x4];  /* was lbl_8029C080 */
u8 g_frameStartRetraceCount[0x4];  /* was lbl_8029C084 */
u8 lbl_8029C088[0x8];
u8 lbl_8029C090[0x8];
u8 lbl_8029C098[0x8];
u8 lbl_8029C0A0[0x4];
u8 lbl_8029C0A4[0x4];
u8 lbl_8029C0A8[0x8];
u8 lbl_8029C0B0[0x4];
u8 lbl_8029C0B4[0x4];
u8 lbl_8029C0B8[0x8];
u8 lbl_8029C0C0[0x4];
u8 lbl_8029C0C4[0x1];
static u8 gap1_2_8029C0C5_bss[0x3];
u8 lbl_8029C0C8[0x8];
u8 lbl_8029C0D0[0x8];
u8 lbl_8029C0D8[0x8];
u8 lbl_8029C0E0[0x8];
u8 lbl_8029C0E8[0x4];
u8 lbl_8029C0EC[0x4];
u8 lbl_8029C0F0[0x8];
u8 lbl_8029C0F8[0x8];
u8 lbl_8029C100[0x8];
u8 lbl_8029C108[0x8];
u8 lbl_8029C110[0x4];
u8 lbl_8029C114[0x4];
u8 lbl_8029C118[0x8];
u8 lbl_8029C120[0x4];
u8 lbl_8029C124[0x8];
u8 lbl_8029C12C[0x4];
u8 lbl_8029C130[0x8];
u8 lbl_8029C138[0x8];
u8 lbl_8029C140[0x1];
u8 lbl_8029C141[0x1];
u8 lbl_8029C142[0x1];
static u8 gap1_3_8029C143_bss[0x1];
u8 lbl_8029C144[0x4];
u8 lbl_8029C148[0x1];
static u8 gap1_4_8029C149_bss[0x3];
u8 lbl_8029C14C[0x4];
u8 lbl_8029C150[0x4];
u8 lbl_8029C154[0x1];
u8 lbl_8029C155[0x1];
u8 lbl_8029C156[0x1];
static u8 gap1_5_8029C157_bss[0x1];
u8 lbl_8029C158[0x4];
u8 lbl_8029C15C[0xC];  /* real: 6-element s16 array, see game/NewGameSetup.c's own extern; needs -sdata/-sdata2 12 (see this Object's configure.py entry) to compile into .sbss like retail, since unclaimed passthrough code (MaybeInitLevelStateSuddenDeath etc.) references it via sda21 */
u8 lbl_8029C168[0x8];
u8 lbl_8029C170[0x4];
u8 lbl_8029C174[0x1];
static u8 gap1_6_8029C175_bss[0x3];
u8 lbl_8029C178[0x4];
u8 lbl_8029C17C[0x4];
u8 lbl_8029C180[0x8];
u8 lbl_8029C188[0x8];
u8 lbl_8029C190[0x8];
u8 lbl_8029C198[0x8];
u8 lbl_8029C1A0[0x8];
u8 lbl_8029C1A8[0x8];
u8 g_ambientSoundFadeTimer[0x1];  /* was lbl_8029C1B0 */
static u8 gap1_7_8029C1B1_bss[0x3];
u8 lbl_8029C1B4[0x4];
void* lbl_8029C1B8;  /* real type: cached RingBuffer* handle from fn_800A112C, decompressed g_fontAtlas0/g_fontAtlas1 glyph data - see game/MaybeInitTextStringData.c */
void* lbl_8029C1BC;  /* real type: cached RingBuffer* handle from fn_800A112C - see game/Message.c's own FlushTextRingSegment1/2 (RingBuffer*) and game/MaybeInitTextStringData.c (the real initializer that fills it in) */
u8 BootInfo_OS[0x4];  /* was lbl_8029C1C0 */
u8 BI2DebugFlag[0x4];  /* was lbl_8029C1C4 */
u8 BI2DebugFlagHolder[0x4];  /* was lbl_8029C1C8 */
u8 __OSIsGcam[0x4];  /* was lbl_8029C1CC */
u8 ZeroF[0x8];  /* was lbl_8029C1D0 */
u8 ZeroPS[0x8];  /* was lbl_8029C1D8 */
u8 AreWeInitialized[0x4];  /* was lbl_8029C1E0 */
u8 OSExceptionTable[0x4];  /* was lbl_8029C1E4 */
u8 __OSSavedRegionEnd[0x4];  /* was lbl_8029C1E8 */
u8 __OSSavedRegionStart[0x4];  /* was lbl_8029C1EC */
u8 __OSInIPL[0x4];  /* was lbl_8029C1F0 */
static u8 gap1_8_8029C1F4_bss[0x4];
u8 __OSStartTime[0x8];  /* was lbl_8029C1F8 */
