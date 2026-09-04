#ifndef _TRK_MINNOW_DOLPHIN_DISPATCHCOMMANDS
#define _TRK_MINNOW_DOLPHIN_DISPATCHCOMMANDS

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* MaybeDispatchTable's own command handlers (src/TRK_MINNOW_DOLPHIN/
 * Portable/dispatch.c, .data:0x8025A448) - none independently landed yet.
 * See that file's own per-function comments (left in place there, right
 * above each handler's real command-number analysis) for what's confirmed
 * about each one's real behavior/command mapping. */
DSError fn_800F4528(MessageBuffer *msg); /* command 0 / default */
DSError fn_800F446C(MessageBuffer *msg); /* command 1 */
DSError fn_800F4388(MessageBuffer *msg); /* command 2 */
DSError fn_800F42D0(MessageBuffer *msg); /* command 3 */
DSError fn_800F3FF8(MessageBuffer *msg); /* command 4 */
DSError fn_800F3DC8(MessageBuffer *msg); /* command 5 */
DSError fn_800F3A30(MessageBuffer *msg); /* command 6 */
DSError fn_800F3620(MessageBuffer *msg); /* command 16 (0x10) */
DSError fn_800F3200(MessageBuffer *msg); /* command 17 (0x11) */
DSError fn_800F2E34(MessageBuffer *msg); /* command 18 (0x12) */
DSError fn_800F2A6C(MessageBuffer *msg); /* command 19 (0x13) */
DSError fn_800F2774(MessageBuffer *msg); /* command 22 (0x16) */
DSError fn_800F1E4C(MessageBuffer *msg); /* command 23 (0x17) */
DSError fn_800F2620(MessageBuffer *msg); /* command 24 (0x18) */
DSError fn_800F20F0(MessageBuffer *msg); /* command 25 (0x19) */
DSError fn_800F1FF0(MessageBuffer *msg); /* command 26 (0x1A) */

#endif
