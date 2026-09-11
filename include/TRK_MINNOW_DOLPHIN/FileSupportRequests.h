#ifndef _TRK_MINNOW_DOLPHIN_FILESUPPORTREQUESTS
#define _TRK_MINNOW_DOLPHIN_FILESUPPORTREQUESTS

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/* Real signatures, landed against ac-decomp's real source
 * (TRK_MINNOW_DOLPHIN/support.c) - see src/TRK_MINNOW_DOLPHIN/Portable/
 * support.c for the bodies. TRKSuppAccessFile's file_handle is real u32
 * (its sole caller, TRKTargetSupportRequest, truncates its own argument
 * to (u8) before the call, but that doesn't change this function's own
 * confirmed parameter width - see support.c's own comment). */
DSError HandleOpenFileSupportRequest(const char *path, u8 replyError, u32 *param_3, u8 *ioResult);
DSError HandleCloseFileSupportRequest(int replyError, u8 *ioResult);
DSError HandlePositionFileSupportRequest(u32 replyErr, u32 *param_2, u8 param_3, u8 *ioResult);
DSError TRKSuppAccessFile(u32 file_handle, u8 *data, u32 *count, u8 *io_result, BOOL need_reply, BOOL read);

#endif
