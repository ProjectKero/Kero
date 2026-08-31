#ifndef _METROTRK_TRK_H
#define _METROTRK_TRK_H

#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trkenum.h>

void EnableEXI2Interrupts(void);
void TRKReleaseBuffer(int idx);
DSError TRKTerminateSerialHandler(void);
DSError TRKInitializeMutex(void *mutex);
DSError TRKAcquireMutex(void *mutex);
DSError TRKReleaseMutex(void *mutex);
void *TRK_memcpy(void *dst, const void *src, u32 n);

#endif
