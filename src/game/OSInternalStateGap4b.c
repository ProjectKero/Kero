#include <dolphin/types.h>

/* Keep the real unreferenced 4-byte gap at 0x8029C3FC. */
#pragma force_active on

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C3C0-0x8029C4B0,
 * right after dolphin/vi/vi.c's own CurrTvMode claim, ending well before
 * dolphin/gx/GXFifo.c's start (0x8029C4D8) - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. The trailing 0x8029C4B0-0x8029C4D8 span (__piReg/__cpReg/__peReg/
 * __memReg plus a few still-unconfirmed fields) is deliberately left
 * unclaimed as a buffer around GXInit.c's own function-local
 * "resetFuncRegistered$70" at 0x8029C4D4 - claiming right up to it (even
 * excluding just its own 4 bytes) broke dtk's ability to treat that
 * address as GXInit.c's own auto-block passthrough local, since '$' isn't
 * a legal C identifier and the exact MWCC-mangled name can't be
 * reproduced (same already-accepted gap documented in GXInit.c's own
 * configure.py Object() comment). */

u16 __CARDEncode;  /* was lbl_8029C4A8 */
u8 __DSP_curr_task[0x4];  /* was lbl_8029C4A4 - real type DSPTaskInfo* (dolphin/dsp.h) */
u8 __DSP_first_task[0x4];  /* was lbl_8029C4A0 - real type DSPTaskInfo* (dolphin/dsp.h) */
u8 __DSP_last_task[0x4];  /* was lbl_8029C49C - real type DSPTaskInfo* (dolphin/dsp.h) */
u8 __DSP_tmp_task[0x4];  /* was lbl_8029C498 - real type DSPTaskInfo* (dolphin/dsp.h) */
u8 lbl_8029C494[0x4];
u8 lbl_8029C490[0x4];
u8 lbl_8029C488[0x8];
u8 lbl_8029C484[0x4];
u8 lbl_8029C480[0x4];
u8 lbl_8029C47C[0x4];
u8 lbl_8029C478[0x4];
u8 lbl_8029C474[0x4];
u8 lbl_8029C470[0x4];
u8 lbl_8029C46C[0x4];
u8 lbl_8029C468[0x4];
u8 lbl_8029C464[0x4];
u8 lbl_8029C460[0x4];
u8 __AR_init_flag[0x4];  /* was lbl_8029C45C */
u8 __AR_BlockLength[0x4];  /* was lbl_8029C458 */
u8 __AR_FreeBlocks[0x4];  /* was lbl_8029C454 */
u8 __AR_StackPointer[0x4];  /* was lbl_8029C450 */
u8 __AR_ExpansionSize[0x4];  /* was lbl_8029C44C - confirmed via dolphin/ar/ar.c's landed __ARChecksize */
u8 __AR_InternalSize[0x4];  /* was lbl_8029C448 - confirmed via dolphin/ar/ar.c's landed __ARChecksize */
u8 __AR_Size[0x4];  /* was lbl_8029C444 - confirmed via dolphin/ar/ar.c's landed __ARChecksize */
u8 __AR_Callback[0x4];  /* was lbl_8029C440 */
u8 buffer[0x8];  /* was lbl_8029C438/lbl_8029C43C */
u8 max_wait[0x8];  /* was lbl_8029C430/lbl_8029C434 */
u8 min_wait[0x8];  /* was lbl_8029C428/lbl_8029C42C */
u8 bound_48KHz[0x8];  /* was lbl_8029C420/lbl_8029C424 */
u8 bound_32KHz[0x8];  /* was lbl_8029C418/lbl_8029C41C */
u8 __AID_Active[0x4];  /* was lbl_8029C414 */
u8 __AI_init_flag[0x4];  /* was lbl_8029C410 */
u8 __OldStack[0x4];  /* was lbl_8029C40C */
u8 __CallbackStack[0x4];  /* was lbl_8029C408 */
u8 __AID_Callback[0x4];  /* was lbl_8029C404 */
u8 __AIS_Callback[0x4];  /* was lbl_8029C400 */
static u8 gap4_2_8029C3FC_bss[0x4];
u8 __PADSpec[0x4];  /* was lbl_8029C3F8 */
u8 lbl_8029C3F4[0x4];
u8 lbl_8029C3F0[0x4];
u8 BarrelBits[0x4];  /* was lbl_8029C3EC */
u8 PendingBits[0x4];  /* was lbl_8029C3E8 */
u8 CheckingBits[0x4];  /* was lbl_8029C3E4 */
u8 WaitingBits[0x4];  /* was lbl_8029C3E0 */
u8 RecalibrateBits[0x4];  /* was lbl_8029C3DC */
u8 ResettingBits[0x4];  /* was lbl_8029C3D8 */
u8 EnabledBits[0x4];  /* was lbl_8029C3D4 */
u8 Initialized[0x4];  /* was lbl_8029C3D0 */
u8 g_printedDebugPalCaution[0x4];  /* was lbl_8029C3CC */
u8 FBSet[0x4];  /* was lbl_8029C3C8 */
u8 CurrBufAddr[0x4];  /* was lbl_8029C3C4 */
u8 NextBufAddr[0x4];  /* was lbl_8029C3C0 */
