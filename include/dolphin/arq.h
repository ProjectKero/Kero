#ifndef _DOLPHIN_ARQ_H_
#define _DOLPHIN_ARQ_H_

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*ARQCallback)(u32 ptrToRequest);

typedef struct ARQRequest {
    struct ARQRequest* next; // _00
    u32 owner;               // _04
    u32 type;                // _08
    u32 priority;            // _0C
    u32 source;              // _10
    u32 dest;                // _14
    u32 length;              // _18
    ARQCallback callback;    // _1C
} ARQRequest;

#define ARQ_DMA_ALIGNMENT      32
#define ARQ_CHUNK_SIZE_DEFAULT 4096

#define ARQ_TYPE_MRAM_TO_ARAM 0x00
#define ARQ_TYPE_ARAM_TO_MRAM 0x01

#define ARQ_PRIORITY_LOW  0
#define ARQ_PRIORITY_HIGH 1

void ARQInit(void);
void ARQPostRequest(ARQRequest* task, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);

#ifdef __cplusplus
}
#endif

#endif
