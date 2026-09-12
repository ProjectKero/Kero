#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C2C4-0x8029C3BC,
 * between dolphin/dvd/dvdlow.c and dolphin/vi/vi.c's own CurrTvMode claim -
 * see game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. */

u8 WaitingCoverClose[0x4];  /* was lbl_8029C2C4 */
u8 Breaking[0x4];  /* was lbl_8029C2C8 */
u8 WorkAroundType[0x4];  /* was lbl_8029C2CC */
u8 WorkAroundSeekLocation[0x4];  /* was lbl_8029C2D0 */
static u8 gap4_0_8029C2D4_bss[0x4];
u8 LastReadFinished[0x8];  /* was lbl_8029C2D8 */
u8 LastReadIssued[0x8];  /* was lbl_8029C2E0/lbl_8029C2E4 */
u8 LastCommandWasRead[0x4];  /* was lbl_8029C2E8 */
u8 NextCommandNumber[0x4];  /* was lbl_8029C2EC */
u8 BootInfo[0x4];  /* was lbl_8029C2F0 */
u8 FstStart[0x4];  /* was lbl_8029C2F4 */
u8 FstStringStart[0x4];  /* was lbl_8029C2F8 */
u8 MaxEntryNum[0x4];  /* was lbl_8029C2FC */
u8 currentDirectory[0x4];  /* was lbl_8029C300 */
u8 __DVDLongFileNameFlag[0x4];  /* was lbl_8029C304 */
u8 __DVDThreadQueue[0x8];  /* was lbl_8029C308 */
u8 executing[0x4];  /* was lbl_8029C310 */
u8 IDShouldBe[0x4];  /* was lbl_8029C314 */
u8 bootInfo[0x4];  /* was lbl_8029C318 */
u8 PauseFlag[0x4];  /* was lbl_8029C31C */
u8 PausingFlag[0x4];  /* was lbl_8029C320 */
u8 AutoFinishing[0x4];  /* was lbl_8029C324 */
u8 FatalErrorFlag[0x4];  /* was lbl_8029C328 */
u8 CurrCommand[0x4];  /* was lbl_8029C32C */
u8 Canceling[0x4];  /* was lbl_8029C330 */
u8 CancelCallback[0x4];  /* was lbl_8029C334 */
u8 ResumeFromHere[0x4];  /* was lbl_8029C338 */
u8 CancelLastError[0x4];  /* was lbl_8029C33C */
u8 LastError[0x4];  /* was lbl_8029C340 */
u8 NumInternalRetry[0x4];  /* was lbl_8029C344 */
u8 ResetRequired[0x4];  /* was lbl_8029C348 */
u8 FirstTimeInBootrom[0x4];  /* was lbl_8029C34C */
u8 DVDInitialized[0x4];  /* was lbl_8029C350 */
u8 DVDLastState[0x4];  /* was lbl_8029C354 */
u8 lbl_8029C358[0x8];
u8 status[0x4];  /* was lbl_8029C360 */
u8 bb2[0x4];  /* was lbl_8029C364 */
u8 idTmp[0x4];  /* was lbl_8029C368 */
static u8 gap4_1_8029C36C_bss[0x4];
u8 IsInitialized[0x4];  /* was lbl_8029C370 */
u8 retraceCount[0x4];  /* was lbl_8029C374 */
u8 flushFlag[0x4];  /* was lbl_8029C378 */
u8 retraceQueue[0x8];  /* was lbl_8029C37C */
u8 PreCB[0x4];  /* was lbl_8029C384 */
u8 PostCB[0x4];  /* was lbl_8029C388 */
u8 PositionCallback[0x4];  /* was lbl_8029C38C */
u8 encoderType[0x4];  /* was lbl_8029C390 */
u8 displayOffsetH[0x2];  /* was lbl_8029C394 */
u8 displayOffsetV[0x2];  /* was lbl_8029C396 */
u8 changeMode[0x4];  /* was lbl_8029C398 */
u8 lbl_8029C39C[0x4];
u8 changed[0x8];  /* was lbl_8029C3A0 */
u8 shdwChangeMode[0x8];  /* was lbl_8029C3A8 */
u8 shdwChanged[0x8];  /* was lbl_8029C3B0 */
u8 CurrTiming[0x4];  /* was lbl_8029C3B8 */
