#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C514-0x8029C558,
 * between Runtime.PPCEABI.H/global_destructor_chain.c and
 * dolphin/exi/EXIBios.c's own IDSerialPort1 claim - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. Rich in real MSL runtime / TRK EXI-comm globals (__aborting,
 * errno, MTRCallback etc.) that are only ever consumed by NonMatching
 * files linking from their own retail passthrough objects, so their
 * C-level extern names never need to resolve against a real symbol here
 * for the final linked main.dol to be correct - only the byte layout
 * matters. */

static u8 gap6_2_8029C555_bss[0x3];
u8 EXIInputFlag[0x1];  /* was lbl_8029C554 */
u8 pEXIInputFlag[0x4];  /* was lbl_8029C550 */
u8 RecvDataLeng[0x4];  /* was lbl_8029C54C */
u8 SendMailData[0x4];  /* was lbl_8029C548 */
u8 DBGCallback[0x4];  /* was lbl_8029C544 */
u8 MTRCallback[0x4];  /* was lbl_8029C540 */
u8 lbl_8029C538[0x8];
static u8 gap6_1_8029C534_bss[0x4];
u8 errno[0x4];  /* was lbl_8029C530 */
u8 lbl_8029C528[0x8];
u8 __console_exit[0x4];  /* was lbl_8029C524 */
u8 __stdio_exit[0x4];  /* was lbl_8029C520 */
u8 __atexit_curr_func[0x4];  /* was lbl_8029C51C */
u8 __aborting[0x4];  /* was lbl_8029C518 */
static u8 gap6_0_8029C514_bss[0x4];
