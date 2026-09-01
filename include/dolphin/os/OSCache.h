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
void LCStoreBlocks(void* destAddr, void* srcTag, u32 numBlocks);
u32 LCStoreData(void* destAddr, void* srcAddr, u32 nBytes);
void LCQueueWait(u32 len);

void L2GlobalInvalidate(void);

void __OSCacheInit(void);

/* unused/inlined in P2 */
void DCTouchRange(void* addr, u32 numBytes);

void ICSync(void);
void ICDisable(void);
void ICFreeze(void);
void ICUnfreeze(void);
void ICBlockInvalidate(void* addr);

void LCLoadBlocks(void* destTag, void* srcAddr, u32 numBlocks);
u32 LCLoadData(void* destAddr, void* srcAddr, u32 numBytes);
u32 LCQueueLength(void);
void LCFlushQueue(void);

void L2Enable(void);
void L2Disable(void);
void L2SetDataOnly(BOOL doDataOnly);
void L2SetWriteThrough(BOOL doWriteThrough);

#endif
