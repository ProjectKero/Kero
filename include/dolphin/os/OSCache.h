#ifndef _DOLPHIN_OS_OSCACHE
#define _DOLPHIN_OS_OSCACHE

#include <dolphin/types.h>

void ICEnable(void);
void ICInvalidateRange(void* start, u32 nBytes);
void ICFlashInvalidate(void);
void DCEnable(void);
void DCInvalidateRange(void* start, u32 nBytes);
void DCFlushRange(void* start, u32 nBytes);
void DCStoreRange(void* start, u32 nBytes);
void DCFlushRangeNoSync(void* start, u32 nBytes);
void DCStoreRangeNoSync(void* start, u32 nBytes);
void DCZeroRange(void* start, u32 nBytes);
void __LCEnable(void);
void LCEnable(void);
void LCDisable(void);
u32 LCStoreData(void* destAddr, void* srcAddr, u32 nBytes);
void LCQueueWait(u32 len);
void __OSCacheInit(void);

#endif
