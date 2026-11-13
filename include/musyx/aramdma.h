#ifndef _MUSYX_ARAMDMA
#define _MUSYX_ARAMDMA

#include "musyx/hardware.h"
#include "musyx/musyx.h"

#ifdef __cplusplus
extern "C" {
#endif

extern u32 aramSize;
extern u8* aramBase;
void aramInit(u32 length);
void aramExit();
size_t aramGetStreamBufferAddress(u8 id, size_t* len);
void aramUploadData(void* mram, u32 aram, u32 len, u32 highPrio, void (*callback)(size_t),
                    u32 user);
void aramFreeStreamBuffer(u8 id);
void* aramStoreData(void* src, u32 len
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    ,
                    ARAMInfo* ai
#endif
);
void aramRemoveData(void* aram, u32 len
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 1)
                    ,
                    ARAMInfo* ai
#endif
);
u8 aramAllocateStreamBuffer(u32 len);
u32 aramGetZeroBuffer();
#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
u32 aramGetAvailableBytes(ARAMInfo* ai);
#endif
void aramSetUploadCallback(ARAMUploadCallback callback, u32 chunckSize);
void aramSyncTransferQueue();

#ifdef __cplusplus
}
#endif

#endif // _MUSYX_ARAMDMA
