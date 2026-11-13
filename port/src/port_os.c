/* OS threads, messages, mutexes and conditions for the port.
 *
 * The GameCube's scheduler is single-core and cooperative by priority: a
 * thread runs until it blocks, and the highest-priority ready thread runs
 * next. That maps directly onto Emscripten fibers, so every OSThread is a
 * fiber and this file is the scheduler. The main thread is the page's own
 * context; when nothing at all can run, it gives the browser a frame (see
 * PortIdleTick in port_vi.c), which is where time passes. */
#include <dolphin/os.h>
#include <dolphin/os/OSMessage.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/os/OSThread.h>
#include <emscripten/fiber.h>
#include <stdlib.h>
#include <string.h>

#include "port.h"

#define PORT_MAX_THREADS 32
#define PORT_C_STACK_SIZE (512 * 1024)
#define PORT_ASYNCIFY_STACK_SIZE (256 * 1024)

enum {
    PT_READY = 1,
    PT_RUNNING = 2,
    PT_WAITING = 4,
    PT_MORIBUND = 8,
};

typedef struct PortThread {
    OSThread *os;
    emscripten_fiber_t fiber;
    void *cStack;
    void *asyncifyStack;
    void *(*func)(void *);
    void *arg;
    s32 state;
    s32 suspend;
    s32 priority;
    const void *waitObj; /* what a PT_WAITING thread waits on */
    void *result;
} PortThread;

#ifdef PORT_TRACE_THREADS
#define PORT_TRACE(...) PortLog(__VA_ARGS__)
#else
#define PORT_TRACE(...) ((void) 0)
#endif

static PortThread sThreads[PORT_MAX_THREADS];
static s32 sThreadCount;
static PortThread *sMain;
static PortThread *sCurrent;
static OSThread sMainOSThread;
static char sMainAsyncifyStack[PORT_ASYNCIFY_STACK_SIZE];

static PortThread *FindThread(OSThread *os) {
    s32 i;

    for (i = 0; i < sThreadCount; i++) {
        if (sThreads[i].os == os) {
            return &sThreads[i];
        }
    }
    return NULL;
}

void PortInitThreads(void) {
    sMain = &sThreads[sThreadCount++];
    memset(sMain, 0, sizeof(*sMain));
    sMain->os = &sMainOSThread;
    sMain->state = PT_RUNNING;
    sMain->priority = 16;
    emscripten_fiber_init_from_current_context(&sMain->fiber, sMainAsyncifyStack, sizeof(sMainAsyncifyStack));
    sCurrent = sMain;
}

BOOL PortOnMainThread(void) { return sCurrent == sMain; }

static BOOL Runnable(const PortThread *t) {
    return (t->state == PT_READY || t->state == PT_RUNNING) && t->suspend <= 0;
}

/* The highest-priority runnable thread other than `except`, or NULL. */
static PortThread *PickThread(const PortThread *except) {
    PortThread *best = NULL;
    s32 i;

    for (i = 0; i < sThreadCount; i++) {
        PortThread *t = &sThreads[i];

        if (t != except && Runnable(t) && (best == NULL || t->priority < best->priority)) {
            best = t;
        }
    }
    return best;
}

static void SwitchTo(PortThread *next) {
    PortThread *prev = sCurrent;

    if (next == prev) {
        return;
    }
    if (prev->state == PT_RUNNING) {
        prev->state = PT_READY;
    }
    if (next->state == PT_READY) {
        next->state = PT_RUNNING;
    }
    PORT_TRACE("switch %d -> %d", (int) (prev - sThreads), (int) (next - sThreads));
    sCurrent = next;
    emscripten_fiber_swap(&prev->fiber, &next->fiber);
}

/* Blocks the current thread until something clears its waitObj. */
static void BlockOn(const void *obj) {
    PortThread *self = sCurrent;

    self->state = PT_WAITING;
    self->waitObj = obj;
    while (self->state == PT_WAITING) {
        PortThread *next;

        PortRunPendingCallbacks();
        if (self->state != PT_WAITING) {
            break;
        }
        next = PickThread(self);
        if (next != NULL) {
            SwitchTo(next);
        } else if (self == sMain) {
            /* Nothing else can run: let a frame go by. */
            PortIdleTick();
        } else {
            /* The main thread is waiting too; it is the one that idles. */
            SwitchTo(sMain);
        }
    }
    self->state = PT_RUNNING;
    self->waitObj = NULL;
}

/* Lets a higher-priority thread that just became ready run now, as the
 * console would. */
static void Preempt(void) {
    PortThread *best = PickThread(sCurrent);

    if (best != NULL && best->priority < sCurrent->priority) {
        SwitchTo(best);
    }
}

/* Wakes every thread waiting on `obj`. Returns how many woke. */
static s32 WakeAll(const void *obj) {
    s32 woke = 0;
    s32 i;

    for (i = 0; i < sThreadCount; i++) {
        PortThread *t = &sThreads[i];

        if (t->state == PT_WAITING && t->waitObj == obj) {
            t->state = PT_READY;
            t->waitObj = NULL;
            woke++;
        }
    }
    return woke;
}

void PortWakeAll(const void *obj) { WakeAll(obj); }
void PortBlockOn(const void *obj) { BlockOn(obj); }
void PortYield(void) { Preempt(); }

/* Background threads that busy-poll hardware (the drive status thread)
 * get preempted on the console. Here each poll gives up the rest of the
 * frame instead. */
static u8 sPollTime;

void PortPollPoint(void) {
    if (sCurrent != sMain) {
        BlockOn(&sPollTime);
    }
}

void PortWakePollers(void) { WakeAll(&sPollTime); }

static void ThreadEntry(void *arg) {
    PortThread *self = arg;

    self->result = self->func(self->arg);
    OSExitThread(self->result);
}

BOOL OSCreateThread(OSThread *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize,
                    OSPriority priority, u16 attr) {
    PortThread *t = FindThread(thread);

    (void) stack;
    (void) stackSize;
    if (t == NULL) {
        s32 i;

        for (i = 0; i < sThreadCount; i++) {
            if (sThreads[i].state == PT_MORIBUND && sThreads[i].os != NULL && sThreads[i].cStack != NULL) {
                break; /* reuse a finished slot */
            }
        }
        if (i == sThreadCount) {
            if (sThreadCount == PORT_MAX_THREADS) {
                return FALSE;
            }
            sThreadCount++;
        }
        t = &sThreads[i];
    }
    if (t->cStack == NULL) {
        /* The wasm ABI keeps the stack pointer 16-byte aligned, and the compiler relies on it (it
         * forms addresses in a frame with OR instead of ADD), so plain malloc's 8 isn't enough. */
        t->cStack = aligned_alloc(16, PORT_C_STACK_SIZE);
        t->asyncifyStack = malloc(PORT_ASYNCIFY_STACK_SIZE);
    }
    t->os = thread;
    t->func = func;
    t->arg = param;
    t->priority = priority;
    t->suspend = 1; /* created suspended, like the SDK */
    t->state = PT_READY;
    t->waitObj = NULL;
    t->result = NULL;
    PORT_TRACE("create thread %d func %p prio %d", (int) (t - sThreads), (void *) func, (int) priority);
    emscripten_fiber_init(&t->fiber, ThreadEntry, t, t->cStack, PORT_C_STACK_SIZE, t->asyncifyStack,
                          PORT_ASYNCIFY_STACK_SIZE);
    memset(thread, 0, sizeof(*thread));
    thread->state = OS_THREAD_STATE_READY;
    thread->attr = attr;
    thread->suspend = 1;
    thread->priority = priority;
    thread->base = priority;
    return TRUE;
}

void OSExitThread(void *val) {
    PortThread *self = sCurrent;

    self->result = val;
    self->state = PT_MORIBUND;
    self->os->state = OS_THREAD_STATE_MORIBUND;
    self->os->val = val;
    WakeAll(self);
    for (;;) {
        PortThread *next = PickThread(self);

        SwitchTo(next != NULL ? next : sMain);
    }
}

void OSCancelThread(OSThread *thread) {
    PortThread *t = FindThread(thread);

    if (t == NULL) {
        return;
    }
    if (t == sCurrent) {
        OSExitThread(NULL);
    }
    t->state = PT_MORIBUND;
    t->os->state = OS_THREAD_STATE_MORIBUND;
    WakeAll(t);
}

BOOL OSIsThreadTerminated(OSThread *thread) {
    PortThread *t = FindThread(thread);

    return t == NULL || t->state == PT_MORIBUND;
}

s32 OSResumeThread(OSThread *thread) {
    PortThread *t = FindThread(thread);
    s32 prev;

    if (t == NULL) {
        return 0;
    }
    prev = t->suspend;
    if (t->suspend > 0) {
        t->suspend--;
    }
    thread->suspend = t->suspend;
    if (t->suspend == 0) {
        Preempt();
    }
    return prev;
}

s32 OSSuspendThread(OSThread *thread) {
    PortThread *t = FindThread(thread);
    s32 prev;

    if (t == NULL) {
        return 0;
    }
    prev = t->suspend++;
    thread->suspend = t->suspend;
    if (t == sCurrent) {
        while (t->suspend > 0) {
            PortThread *next = PickThread(t);

            if (next == NULL) {
                if (t == sMain) {
                    PortIdleTick();
                    continue;
                }
                next = sMain;
            }
            SwitchTo(next);
        }
    }
    return prev;
}

OSThread *OSGetCurrentThread(void) { return sCurrent ? sCurrent->os : NULL; }

void OSYieldThread(void) {
    PortThread *next = PickThread(sCurrent);

    if (next != NULL && next->priority <= sCurrent->priority) {
        SwitchTo(next);
    }
}

BOOL OSJoinThread(OSThread *thread, void **val) {
    PortThread *t = FindThread(thread);

    if (t == NULL) {
        return FALSE;
    }
    while (t->state != PT_MORIBUND) {
        BlockOn(t);
    }
    if (val != NULL) {
        *val = t->result;
    }
    return TRUE;
}

void OSSleepThread(OSThreadQueue *queue) { BlockOn(queue); }

void OSWakeupThread(OSThreadQueue *queue) {
    WakeAll(queue);
    Preempt();
}

/* --- Interrupts: nothing preempts a fiber, so these track the flag, and an
 * interrupt the port raised while they were off (PortDspInterrupt) is
 * taken when they come back on, as the CPU would. */

static BOOL sInterruptsEnabled = TRUE;

static void TakePendingInterrupts(void) {
    sInterruptsEnabled = FALSE;
    PortDspInterrupt();
    sInterruptsEnabled = TRUE;
}

BOOL OSDisableInterrupts(void) {
    BOOL prev = sInterruptsEnabled;

    sInterruptsEnabled = FALSE;
    return prev;
}

BOOL OSEnableInterrupts(void) {
    BOOL prev = sInterruptsEnabled;

    sInterruptsEnabled = TRUE;
    if (!prev) {
        TakePendingInterrupts();
    }
    return prev;
}

BOOL OSRestoreInterrupts(BOOL level) {
    BOOL prev = sInterruptsEnabled;

    sInterruptsEnabled = level;
    if (level && !prev) {
        TakePendingInterrupts();
    }
    return prev;
}

/* --- Message queues. */

void OSInitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount) {
    memset(mq, 0, sizeof(*mq));
    mq->msgArray = msgArray;
    mq->msgCount = msgCount;
}

BOOL OSSendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags) {
    while (mq->usedCount >= mq->msgCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            return FALSE;
        }
        BlockOn(&mq->queueSend);
    }
    mq->msgArray[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    mq->usedCount++;
    WakeAll(&mq->queueReceive);
    Preempt();
    return TRUE;
}

BOOL OSJamMessage(OSMessageQueue *mq, OSMessage msg, s32 flags) {
    while (mq->usedCount >= mq->msgCount) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            return FALSE;
        }
        BlockOn(&mq->queueSend);
    }
    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    mq->msgArray[mq->firstIndex] = msg;
    mq->usedCount++;
    WakeAll(&mq->queueReceive);
    Preempt();
    return TRUE;
}

BOOL OSReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags) {
    while (mq->usedCount == 0) {
        if (!(flags & OS_MESSAGE_BLOCK)) {
            return FALSE;
        }
        BlockOn(&mq->queueReceive);
    }
    if (msg != NULL) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    WakeAll(&mq->queueSend);
    Preempt();
    return TRUE;
}

/* --- Mutexes and condition variables. */

void OSInitMutex(OSMutex *mutex) { memset(mutex, 0, sizeof(*mutex)); }

void OSLockMutex(OSMutex *mutex) {
    OSThread *self = OSGetCurrentThread();

    while (mutex->thread != NULL && mutex->thread != self) {
        BlockOn(mutex);
    }
    mutex->thread = self;
    mutex->count++;
}

BOOL OSTryLockMutex(OSMutex *mutex) {
    OSThread *self = OSGetCurrentThread();

    if (mutex->thread != NULL && mutex->thread != self) {
        return FALSE;
    }
    mutex->thread = self;
    mutex->count++;
    return TRUE;
}

void OSUnlockMutex(OSMutex *mutex) {
    if (mutex->thread != OSGetCurrentThread() || mutex->count <= 0) {
        return;
    }
    if (--mutex->count == 0) {
        mutex->thread = NULL;
        WakeAll(mutex);
        Preempt();
    }
}

void OSInitCond(OSCond *cond) { memset(cond, 0, sizeof(*cond)); }

void OSWaitCond(OSCond *cond, OSMutex *mutex) {
    s32 count = mutex->count;

    mutex->count = 0;
    mutex->thread = NULL;
    WakeAll(mutex);
    BlockOn(cond);
    while (mutex->thread != NULL) {
        BlockOn(mutex);
    }
    mutex->thread = OSGetCurrentThread();
    mutex->count = count;
}

void OSSignalCond(OSCond *cond) {
    WakeAll(cond);
    Preempt();
}

/* --- Reset and sound settings. */

static u32 sSoundMode = 1; /* OS_SOUND_MODE_STEREO */

u32 OSGetSoundMode(void) { return sSoundMode; }
void OSSetSoundMode(u32 mode) { sSoundMode = mode; }
BOOL OSGetResetButtonState(void) { return FALSE; }

void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu) {
    (void) reset;
    (void) resetCode;
    (void) forceMenu;
    PortLog("OSResetSystem: the game asked to reset; stopping");
    abort();
}
