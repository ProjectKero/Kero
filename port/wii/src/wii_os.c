/* The SDK's OS library for the Wii build: threads, messages, mutexes,
 * interrupts, time and memory, on libogc's threads (wii_sys.c).
 *
 * Each OSThread is a libogc thread. Both schedulers are preemptive by
 * priority, so the game's threads behave as they do on the GameCube. Thread
 * queues are libogc thread queues, and message queues, mutexes and
 * conditions are built on them as the SDK builds them on its own. */
#include <dolphin/os.h>
#include <dolphin/os/OSMessage.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/os/OSThread.h>
#include <string.h>

#include "port.h"
#include "wii_sys.h"

/* --- Interrupts ------------------------------------------------------------ */

#define MSR_EE 0x8000u

static inline u32 ReadMsr(void) {
    u32 msr;

    asm volatile("mfmsr %0" : "=r"(msr));
    return msr;
}

static inline void WriteMsr(u32 msr) { asm volatile("mtmsr %0" : : "r"(msr) : "memory"); }

BOOL OSDisableInterrupts(void) {
    u32 msr = ReadMsr();

    WriteMsr(msr & ~MSR_EE);
    return (msr & MSR_EE) != 0;
}

BOOL OSEnableInterrupts(void) {
    u32 msr = ReadMsr();

    WriteMsr(msr | MSR_EE);
    return (msr & MSR_EE) != 0;
}

BOOL OSRestoreInterrupts(BOOL level) {
    u32 msr = ReadMsr();

    WriteMsr(level ? (msr | MSR_EE) : (msr & ~MSR_EE));
    return (msr & MSR_EE) != 0;
}

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler) {
    return (__OSInterruptHandler) WiiSetIrqHandler(interrupt, (WiiIrqHandler) handler);
}

OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask mask) {
    WiiUnmaskIrqs(mask);
    return 0;
}

OSInterruptMask __OSMaskInterrupts(OSInterruptMask mask) {
    WiiMaskIrqs(mask);
    return 0;
}

/* The SDK's interrupt handlers give their callbacks a context of their own
 * to use the FPU in. The callbacks the Wii build runs in an interrupt
 * (GX's) use none. */
void OSClearContext(OSContext *context) { (void) context; }
void OSSetCurrentContext(OSContext *context) { (void) context; }

/* --- Thread queues ---------------------------------------------------------- */

/* The libogc queue standing for each OSThreadQueue, made the first time the
 * queue is used. */
#define MAX_QUEUES 256

typedef struct QueueLink {
    const OSThreadQueue *os;
    WiiQueue queue;
} QueueLink;

static QueueLink sQueues[MAX_QUEUES];
static s32 sQueueCount;

static WiiQueue QueueFor(const OSThreadQueue *os) {
    BOOL enabled = OSDisableInterrupts();
    WiiQueue queue;
    s32 i;

    for (i = 0; i < sQueueCount; i++) {
        if (sQueues[i].os == os) {
            OSRestoreInterrupts(enabled);
            return sQueues[i].queue;
        }
    }
    if (sQueueCount == MAX_QUEUES) {
        OSPanic(__FILE__, __LINE__, "Too many thread queues");
    }
    queue = WiiQueueCreate();
    sQueues[sQueueCount].os = os;
    sQueues[sQueueCount].queue = queue;
    sQueueCount++;
    OSRestoreInterrupts(enabled);
    return queue;
}

void OSInitThreadQueue(OSThreadQueue *queue) {
    queue->head = NULL;
    queue->tail = NULL;
    QueueFor(queue);
}

void OSSleepThread(OSThreadQueue *queue) {
    BOOL enabled = OSDisableInterrupts();

    WiiQueueSleep(QueueFor(queue));
    OSRestoreInterrupts(enabled);
}

void OSWakeupThread(OSThreadQueue *queue) { WiiQueueWakeAll(QueueFor(queue)); }

/* --- Threads ---------------------------------------------------------------- */

#define MAX_THREADS 32

typedef struct ThreadLink {
    OSThread *os;
    WiiThread thread;
    void *(*func)(void *);
    void *param;
    void *stackBase;
    u32 stackSize;
    OSPriority priority;
    /* The SDK's suspend count: a new thread starts suspended, once. */
    s32 suspend;
    BOOL started;
    BOOL terminated;
    void *result;
} ThreadLink;

static ThreadLink sThreads[MAX_THREADS];
static OSThread sMainThread;

/* libogc's priority for an SDK priority: the SDK's run from 0 (highest) to
 * 31, libogc's from 127 (highest) down. The main thread, at the SDK's 16,
 * keeps libogc's default of 64. */
static int WiiPriority(OSPriority priority) { return 80 - priority; }

static ThreadLink *LinkFor(const OSThread *os) {
    s32 i;

    for (i = 0; i < MAX_THREADS; i++) {
        if (sThreads[i].os == os) {
            return &sThreads[i];
        }
    }
    return NULL;
}

OSThread *OSGetCurrentThread(void) {
    WiiThread self = WiiThreadSelf();
    s32 i;

    for (i = 0; i < MAX_THREADS; i++) {
        if (sThreads[i].os != NULL && sThreads[i].started && sThreads[i].thread == self) {
            return sThreads[i].os;
        }
    }
    return &sMainThread;
}

static void *ThreadEntry(void *arg) {
    ThreadLink *link = arg;

    /* A thread of higher priority starts running inside WiiThreadCreate,
     * before that has stored its handle: store it here first, so that
     * OSGetCurrentThread knows it from its first line on. */
    link->thread = WiiThreadSelf();
    link->result = link->func(link->param);
    link->terminated = TRUE;
    link->os->state = OS_THREAD_STATE_MORIBUND;
    return link->result;
}

int OSCreateThread(OSThread *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize,
                   OSPriority priority, u16 attr) {
    BOOL enabled = OSDisableInterrupts();
    ThreadLink *link = LinkFor(thread);
    s32 i;

    (void) attr;
    if (link == NULL) {
        for (i = 0; i < MAX_THREADS; i++) {
            if (sThreads[i].os == NULL || sThreads[i].terminated) {
                link = &sThreads[i];
                break;
            }
        }
    }
    if (link == NULL) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    memset(link, 0, sizeof(*link));
    link->os = thread;
    link->func = func;
    link->param = param;
    /* The SDK takes the top of the stack, which grows down. */
    link->stackBase = (u8 *) stack - stackSize;
    link->stackSize = stackSize;
    link->priority = priority;
    link->suspend = 1;
    thread->state = OS_THREAD_STATE_READY;
    thread->priority = priority;
    thread->base = priority;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

s32 OSResumeThread(OSThread *thread) {
    BOOL enabled = OSDisableInterrupts();
    ThreadLink *link = LinkFor(thread);
    s32 previous;

    if (link == NULL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    previous = link->suspend;
    if (link->suspend > 0 && --link->suspend == 0) {
        if (!link->started) {
            link->started = TRUE;
            WiiThreadCreate(&link->thread, ThreadEntry, link, link->stackBase, link->stackSize,
                            WiiPriority(link->priority));
        } else if (!link->terminated) {
            WiiThreadResume(link->thread);
        }
    }
    OSRestoreInterrupts(enabled);
    return previous;
}

s32 OSSuspendThread(OSThread *thread) {
    BOOL enabled = OSDisableInterrupts();
    ThreadLink *link = LinkFor(thread);
    s32 previous;

    if (link == NULL) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    previous = link->suspend++;
    if (previous == 0 && link->started && !link->terminated) {
        WiiThreadSuspend(link->thread);
    }
    OSRestoreInterrupts(enabled);
    return previous;
}

/* libogc has no way to end another thread, so a cancelled thread is
 * suspended for good: it never runs again, which is all the game asks. */
void OSCancelThread(OSThread *thread) {
    BOOL enabled = OSDisableInterrupts();
    ThreadLink *link = LinkFor(thread);

    if (link != NULL && !link->terminated) {
        if (link->started && link->suspend == 0) {
            WiiThreadSuspend(link->thread);
        }
        link->terminated = TRUE;
        thread->state = OS_THREAD_STATE_MORIBUND;
    }
    OSRestoreInterrupts(enabled);
}

BOOL OSIsThreadTerminated(OSThread *thread) {
    ThreadLink *link = LinkFor(thread);

    return link == NULL || link->terminated;
}

void OSYieldThread(void) { WiiThreadYield(); }

/* --- Message queues ----------------------------------------------------------- */

void OSInitMessageQueue(OSMessageQueue *mq, void *msgArray, s32 msgCount) {
    OSInitThreadQueue(&mq->queueSend);
    OSInitThreadQueue(&mq->queueReceive);
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
    mq->firstIndex = 0;
    mq->usedCount = 0;
}

int OSSendMessage(OSMessageQueue *mq, void *msg, s32 flags) {
    BOOL enabled = OSDisableInterrupts();

    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
        OSSleepThread(&mq->queueSend);
    }
    ((OSMessage *) mq->msgArray)[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    mq->usedCount++;
    OSWakeupThread(&mq->queueReceive);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

int OSJamMessage(OSMessageQueue *mq, void *msg, s32 flags) {
    BOOL enabled = OSDisableInterrupts();

    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
        OSSleepThread(&mq->queueSend);
    }
    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    ((OSMessage *) mq->msgArray)[mq->firstIndex] = msg;
    mq->usedCount++;
    OSWakeupThread(&mq->queueReceive);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

int OSReceiveMessage(OSMessageQueue *mq, void *msg, s32 flags) {
    BOOL enabled = OSDisableInterrupts();

    while (mq->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            OSRestoreInterrupts(enabled);
            return FALSE;
        }
        OSSleepThread(&mq->queueReceive);
    }
    if (msg != NULL) {
        *(OSMessage *) msg = ((OSMessage *) mq->msgArray)[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    OSWakeupThread(&mq->queueSend);
    OSRestoreInterrupts(enabled);
    return TRUE;
}

/* --- Mutexes and conditions ----------------------------------------------- */

void OSInitMutex(OSMutex *mutex) {
    OSInitThreadQueue(&mutex->queue);
    mutex->thread = NULL;
    mutex->count = 0;
}

void OSLockMutex(OSMutex *mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread *self = OSGetCurrentThread();

    while (mutex->thread != NULL && mutex->thread != self) {
        OSSleepThread(&mutex->queue);
    }
    mutex->thread = self;
    mutex->count++;
    OSRestoreInterrupts(enabled);
}

BOOL OSTryLockMutex(OSMutex *mutex) {
    BOOL enabled = OSDisableInterrupts();
    OSThread *self = OSGetCurrentThread();
    BOOL locked = FALSE;

    if (mutex->thread == NULL || mutex->thread == self) {
        mutex->thread = self;
        mutex->count++;
        locked = TRUE;
    }
    OSRestoreInterrupts(enabled);
    return locked;
}

void OSUnlockMutex(OSMutex *mutex) {
    BOOL enabled = OSDisableInterrupts();

    if (mutex->thread == OSGetCurrentThread() && --mutex->count == 0) {
        mutex->thread = NULL;
        OSWakeupThread(&mutex->queue);
    }
    OSRestoreInterrupts(enabled);
}

void OSInitCond(OSCond *cond) { OSInitThreadQueue(&cond->queue); }

void OSWaitCond(OSCond *cond, OSMutex *mutex) {
    BOOL enabled = OSDisableInterrupts();

    if (mutex->thread == OSGetCurrentThread()) {
        s32 count = mutex->count;

        mutex->count = 0;
        mutex->thread = NULL;
        OSWakeupThread(&mutex->queue);
        OSSleepThread(&cond->queue);
        OSLockMutex(mutex);
        mutex->count = count;
    }
    OSRestoreInterrupts(enabled);
}

void OSSignalCond(OSCond *cond) { OSWakeupThread(&cond->queue); }

/* --- Time ---------------------------------------------------------------- */

OSTime OSGetTime(void) { return (OSTime) WiiTime(); }
OSTick OSGetTick(void) { return (OSTick) WiiTime(); }

/* --- Memory -------------------------------------------------------------- */

/* The game's arena is MEM2: the Wii's 64MB, where its heap gets the full
 * 24MB it asks for. MEM1 is left to the program and libogc. */
void *OSGetArenaLo(void) { return WiiArena2Lo(); }
void *OSGetArenaHi(void) { return WiiArena2Hi(); }
void OSSetArenaLo(void *newLo) { WiiSetArena2Lo(newLo); }
void OSSetArenaHi(void *newHi) { WiiSetArena2Hi(newHi); }

/* --- Caches ---------------------------------------------------------------- */

#define CACHE_LINE 32u

#define CACHE_RANGE(op, addr, nBytes)                                                                \
    do {                                                                                             \
        u32 line = (u32) (addr) & ~(CACHE_LINE - 1);                                                 \
        u32 end = (u32) (addr) + (nBytes);                                                           \
        for (; line < end; line += CACHE_LINE) {                                                     \
            asm volatile(op " 0, %0" : : "r"(line) : "memory");                                      \
        }                                                                                            \
    } while (0)

void DCFlushRange(void *addr, u32 nBytes) {
    CACHE_RANGE("dcbf", addr, nBytes);
    asm volatile("sync" ::: "memory");
}

void DCFlushRangeNoSync(void *addr, u32 nBytes) { CACHE_RANGE("dcbf", addr, nBytes); }

void DCStoreRange(void *addr, u32 nBytes) {
    CACHE_RANGE("dcbst", addr, nBytes);
    asm volatile("sync" ::: "memory");
}

void DCStoreRangeNoSync(void *addr, u32 nBytes) { CACHE_RANGE("dcbst", addr, nBytes); }

void DCInvalidateRange(void *addr, u32 nBytes) { CACHE_RANGE("dcbi", addr, nBytes); }

void ICInvalidateRange(void *addr, u32 nBytes) {
    CACHE_RANGE("icbi", addr, nBytes);
    asm volatile("sync\n\tisync" ::: "memory");
}

/* The locked cache, which only the SDK's own fast copies use. */
void LCEnable(void) {}
void LCDisable(void) {}

void PPCSync(void) { asm volatile("sync" ::: "memory"); }

/* GX's write-gather pipe settings. */
u32 PPCMfhid2(void) {
    u32 value;

    asm volatile("mfspr %0, 920" : "=r"(value));
    return value;
}

void PPCMthid2(u32 value) { asm volatile("mtspr 920, %0" : : "r"(value)); }
void PPCMtwpar(u32 value) { asm volatile("mtspr 921, %0" : : "r"(value)); }

u32 PPCMfwpar(void) {
    u32 value;

    asm volatile("sync\n\tmfspr %0, 921" : "=r"(value));
    return value;
}

/* --- The rest ------------------------------------------------------------- */

/* Links the thread that runs main, so GX can suspend it when the FIFO
 * fills. */
void OSInit(void) {
    ThreadLink *link = &sThreads[0];

    if (link->os == &sMainThread) {
        return;
    }
    memset(link, 0, sizeof(*link));
    link->os = &sMainThread;
    link->thread = WiiThreadSelf();
    link->priority = 16;
    link->started = TRUE;
    sMainThread.state = OS_THREAD_STATE_RUNNING;
    sMainThread.priority = 16;
    sMainThread.base = 16;
}
void OSRegisterVersion(const char *id) { (void) id; }
void OSRegisterResetFunction(OSResetFunctionInfo *info) { (void) info; }

static u32 sSoundMode = OS_SOUND_MODE_STEREO;

u32 OSGetSoundMode(void) { return sSoundMode; }
void OSSetSoundMode(u32 mode) { sSoundMode = mode; }

BOOL OSGetResetButtonState(void) { return WiiResetPressed(); }

/* The game resets after the player holds the reset combination, and after
 * some errors. On the Wii that goes back to the Homebrew Channel. */
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu) {
    (void) reset;
    (void) resetCode;
    (void) forceMenu;
    WiiSysExit();
}
