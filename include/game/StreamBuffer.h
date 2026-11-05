#ifndef _GAME_STREAMBUFFER
#define _GAME_STREAMBUFFER

#include <dolphin/types.h>
#include <dolphin/dvd.h>
#include "game/GameSystem.h"

/* Wraps a DVDCommandBlock with ring-buffer bookkeeping: limit/writePos gate
 * how much of the buffer has been read in from the DVD, and
 * cachedReadPtr/cachedAvail serve already-fetched bytes out to callers. */
typedef struct StreamBuffer {
    DVDCommandBlock block; /* 0x00 */
    u8 pad30[4];
    u32 limit;         /* 0x34 */
    u8 pad38[8];
    u32 writePos;       /* 0x40 */
    u8 *cachedReadPtr;   /* 0x44 */
    u16 cachedAvail;      /* 0x48 */
    u16 flag;              /* 0x4A */
    u8 pad4C[0x14];
    u8 data[0x800];         /* 0x60 */
} StreamBuffer; /* size 0x860 */

/* The four DVD stream slots, and the mask of the ones in use. */
extern StreamBuffer g_streamBuffers[4];

extern u8 g_streamBufferMask;

/* Told of the DVD drive's state while a stream read waits on it
 * (SetDvdStreamStatusCallback). */
extern DvdStreamStatusCallback g_dvdStreamStatusCallback;

s32 CancelStreamBufferRead(DVDCommandBlock *block);

void ResetStreamBufferCache(StreamBuffer *stream);

int ServiceStreamBuffer(StreamBuffer *stream, void *dst, u32 size);

void CloseStreamBufferSlot(StreamBuffer *slot);

u32 GetStreamBufferLimit(StreamBuffer *slot);

u8 *LoadStreamFile(char **path, s32 *out);

StreamBuffer *OpenStreamFile(char **path, char *mode);

s32 SeekStreamBufferSlot(StreamBuffer *slot, s32 offset, s32 whence);

s32 ServiceLargeStreamBuffer(void *dst, u32 elemSize, u32 count, StreamBuffer *stream);

void SetSyncDvdRead(void);

void SetDvdReadMode(s32 useAsync);

#endif
