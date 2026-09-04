#ifndef _TRK_MINNOW_DOLPHIN_FILESUPPORTREQUESTS
#define _TRK_MINNOW_DOLPHIN_FILESUPPORTREQUESTS

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* None independently decompiled yet - referenced by address only. */
DSError HandleOpenFileSupportRequest(u32 fd, u8 mode, s32 arg2, u8 *ioResult);
DSError HandleCloseFileSupportRequest(u32 fd, u8 *ioResult);
DSError HandlePositionFileSupportRequest(u32 fd, u32 *offset, u8 whence, u8 *ioResult);
DSError TRKSuppAccessFile(u8 fd, u8 *buffer, u32 *length, u8 *ioResult, BOOL exists, BOOL isRead);

#endif
