#ifndef _TRK_MINNOW_DOLPHIN_FILESUPPORTREQUESTS
#define _TRK_MINNOW_DOLPHIN_FILESUPPORTREQUESTS

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* Real names per src/TRK_MINNOW_DOLPHIN/Portable/targimpl_8.c's own
 * comment - none independently landed yet. */
DSError fn_800F495C(u32 fd, u8 mode, s32 arg2, u8 *ioResult);            /* HandleOpenFileSupportRequest */
DSError fn_800F483C(u32 fd, u8 *ioResult);                               /* HandleCloseFileSupportRequest */
DSError fn_800F46AC(u32 fd, u32 *offset, u8 whence, u8 *ioResult);       /* HandlePositionFileSupportRequest */
DSError fn_800F4CA8(u8 fd, u8 *buffer, u32 *length, u8 *ioResult, BOOL exists, BOOL isRead); /* TRKSuppAccessFile */

#endif
