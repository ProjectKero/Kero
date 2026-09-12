#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/dvd/dvdqueue.h>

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

/* Fused 2026-09-12 from dolphin/sweep/sweep_800DB274.c (address-contiguous
 * immediately after this file's own range, 0x800DB274-0x800DB2D4) - real
 * name/signature confirmed via pikmin2's own src/Dolphin/dvd/dvdqueue.c
 * (`BOOL __DVDDequeueWaitingQueue(struct DVDQueue* queue)`, exact-shape
 * match: was previously landed generically via tools/m2c_sweep.py with a
 * placeholder `s32 __DVDDequeueWaitingQueue(void *arg0)` signature and raw
 * M2C_FIELD offset casts, both now graduated to the real DVDQueue* type
 * and named mTail/mHead field access - callers (dolphin/dvd/dvd.c's
 * DVDCancelAsync) updated to pass `(DVDQueue *)block`, matching the same
 * cast convention __DVDPushWaitingQueue's own real callers already use. */
BOOL __DVDDequeueWaitingQueue(DVDQueue *queue) {
    BOOL intrEnabled = OSDisableInterrupts();
    DVDQueue *tail = queue->mTail;
    DVDQueue *head = queue->mHead;

    if (tail == NULL || head == NULL) {
        OSRestoreInterrupts(intrEnabled);
        return FALSE;
    }
    tail->mHead = head;
    head->mTail = tail;
    OSRestoreInterrupts(intrEnabled);
    return TRUE;
}
