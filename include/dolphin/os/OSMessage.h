#ifndef _DOLPHIN_OS_OSMESSAGE
#define _DOLPHIN_OS_OSMESSAGE

#include <dolphin/types.h>
#include <dolphin/os/OSThread.h>

typedef struct OSMessageQueue OSMessageQueue;
typedef void* OSMessage;

struct OSMessageQueue {
    /* 0x00 */ OSThreadQueue queueSend;
    /* 0x08 */ OSThreadQueue queueReceive;
    /* 0x10 */ OSMessage* msgArray;
    /* 0x14 */ s32 msgCount;
    /* 0x18 */ s32 firstIndex;
    /* 0x1C */ s32 usedCount;
};

#define OS_MESSAGE_NOBLOCK (0)
#define OS_MESSAGE_BLOCK (1)

typedef enum {
    OS_MSG_PERSISTENT = (1 << 0),
} OSMessageFlags;

void OSInitMessageQueue(OSMessageQueue* queue, OSMessage* msgArray, s32 msgCount);
BOOL OSSendMessage(OSMessageQueue* queue, OSMessage msg, s32 flags);
BOOL OSJamMessage(OSMessageQueue* queue, OSMessage msg, s32 flags);
BOOL OSReceiveMessage(OSMessageQueue* queue, OSMessage* msgPtr, s32 flags);

#endif
