#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C2A0-0x8029C2B8,
 * right after dolphin/os/init/__start.c's own Debug_BBA claim - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. The 4 bytes at 0x8029C294-0x8029C298 (padding after
 * RunQueueBits/RunQueueHint/Reschedule) and the 7 bytes at
 * 0x8029C299-0x8029C2A0 (padding after Debug_BBA) are left unclaimed on
 * purpose, same as before any of this region was touched - dtk's own
 * auto-block passthrough already handles small unclaimed spans correctly. */

u8 __DBInterface[0x4];  /* was lbl_8029C2A0 */
u8 DBVerbose[0x4];  /* was lbl_8029C2A4 */
u8 StopAtNextInt[0x4];  /* was lbl_8029C2A8 */
u8 LastLength[0x4];  /* was lbl_8029C2AC */
u8 Callback[0x4];  /* was lbl_8029C2B0 */
u8 ResetCoverCallback[0x4];  /* was lbl_8029C2B4 */
