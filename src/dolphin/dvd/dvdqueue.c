#include <dolphin/types.h>
#include <dolphin/os.h>

typedef struct DVDQueue DVDQueue;

struct DVDQueue {
    DVDQueue *mHead;
    DVDQueue *mTail;
};

DVDQueue WaitingQueue[4];

void __DVDClearWaitingQueue(void) {
    int i;

    for (i = 0; i < 4; i++) {
        DVDQueue *ptr = &WaitingQueue[i];

        ptr->mHead = ptr;
        ptr->mTail = ptr;
    }
}

BOOL __DVDPushWaitingQueue(int idx, DVDQueue *newTail) {
    BOOL intrEnabled = OSDisableInterrupts();

    DVDQueue *waitingQueue = &WaitingQueue[idx];

    waitingQueue->mTail->mHead = newTail;
    newTail->mTail = waitingQueue->mTail;
    newTail->mHead = waitingQueue;
    waitingQueue->mTail = newTail;

    OSRestoreInterrupts(intrEnabled);
    return TRUE;
}

DVDQueue *__DVDPopWaitingQueue(void) {
    BOOL intrEnabled = OSDisableInterrupts();
    int i;

    for (i = 0; i < 4; i++) {
        if (WaitingQueue[i].mHead != &WaitingQueue[i]) {
            DVDQueue *tempQueue;
            DVDQueue *outQueue;

            OSRestoreInterrupts(intrEnabled);

            intrEnabled = OSDisableInterrupts();
            tempQueue = &WaitingQueue[i];
            outQueue = tempQueue->mHead;
            tempQueue->mHead = outQueue->mHead;
            outQueue->mHead->mTail = tempQueue;
            OSRestoreInterrupts(intrEnabled);

            outQueue->mHead = NULL;
            outQueue->mTail = NULL;
            return outQueue;
        }
    }
    OSRestoreInterrupts(intrEnabled);
    return NULL;
}

BOOL __DVDCheckWaitingQueue(void) {
    BOOL intrEnabled = OSDisableInterrupts();
    int i;

    for (i = 0; i < 4; i++) {
        if (WaitingQueue[i].mHead != &WaitingQueue[i]) {
            OSRestoreInterrupts(intrEnabled);
            return TRUE;
        }
    }
    OSRestoreInterrupts(intrEnabled);
    return FALSE;
}
