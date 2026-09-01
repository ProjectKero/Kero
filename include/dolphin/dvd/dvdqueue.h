#ifndef _DOLPHIN_DVDQUEUE_H
#define _DOLPHIN_DVDQUEUE_H

#include <dolphin/types.h>

typedef struct DVDQueue DVDQueue;

struct DVDQueue {
    DVDQueue *mHead;
    DVDQueue *mTail;
};

void __DVDClearWaitingQueue(void);
BOOL __DVDPushWaitingQueue(int idx, DVDQueue *newTail);
DVDQueue *__DVDPopWaitingQueue(void);
BOOL __DVDCheckWaitingQueue(void);

#endif
