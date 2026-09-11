#include <dolphin/types.h>

/* Real backing storage for the unclaimed .sbss sub-range 0x8029C274-0x8029C288,
 * between dolphin/os/OSResetSW.c and dolphin/os/OSThread.c's own
 * RunQueueBits/RunQueueHint/Reschedule claim - see
 * game/OSInternalStateGap1a.c's own top comment for why this SDK-rich
 * region is split into one file per contiguous run of not-already-owned
 * bytes. */

u8 lbl_8029C274[0x4];
u8 HoldUp[0x8];  /* was lbl_8029C278/lbl_8029C27C; real name+type (OSTime) from
                  * dolphin/os/OSResetSW.c's OSGetResetButtonState, which is
                  * the only known reader/writer - see that file's own extern */
u8 HoldDown[0x8];  /* was lbl_8029C280 */
