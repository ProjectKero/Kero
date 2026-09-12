#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSMutex.h>

#define OSCurrentThread (*(OSThread**) 0x800000E4)
#define OSActiveThreadQueueHead (*(OSThread**) 0x800000DC)
#define OSActiveThreadQueueTail (*(OSThread**) 0x800000E0)

/* same memory as OSActiveThreadQueueHead/Tail above, typed as the real
 * OSThreadQueue struct (head then tail) for __OSThreadInit's
 * OSInitThreadQueue/ENQUEUE_THREAD calls */
extern OSThreadQueue __OSActiveThreadQueue AT_ADDRESS(0x800000DC);

typedef void (*OSSwitchThreadCallback)(OSThread* from, OSThread* to);

static OSThreadQueue RunQueue[32];
static OSThread IdleThread;
static OSThread DefaultThread;
static OSContext IdleContext;

static vu32 RunQueueBits;
static volatile long RunQueueHint;
static volatile s32 Reschedule;

/* Real retail value CONFIRMED via direct DOL byte read at 0x8029BE30
 * (immediately before this file's own .sdata claim below): the real
 * DefaultSwitchThreadCallback body is `{}` (empty), which retail's build
 * folded into the same shared single-`blr` stub as Nop_800D5BCC (this
 * project's own game/Nop_800D5BCC.c, address-contiguous immediately
 * before this file's own .text) rather than emitting its own out-of-line
 * copy - same pattern as dolphin/dvd/dvd.c's checkOptionalCommand, whose
 * real default value folds into Nop_800D8828 the same way. Referencing
 * the existing stub directly (instead of defining a fresh empty function
 * here, which would add real .text bytes to this file's own already-
 * fully-claimed range and shift every later function's address) keeps
 * this file's own codegen unaffected. */
extern void Nop_800D5BCC(void);
static OSSwitchThreadCallback SwitchThreadCallback = (OSSwitchThreadCallback)Nop_800D5BCC;

/* __OSErrorTable is really OSErrorHandler[16] (see OSError.h) - byte offset
 * 0x40 below is one past the real 16-entry array (0x40/4 == 16), reading
 * into whatever global the real linker places directly after it */

#define ENQUEUE_THREAD(thread, queue, link)                                   \
    do {                                                                     \
        OSThread* __prev = (queue)->tail;                                    \
        if (__prev == NULL) {                                                \
            (queue)->head = (thread);                                        \
        } else {                                                             \
            __prev->link.next = (thread);                                   \
        }                                                                    \
        (thread)->link.prev = __prev;                                       \
        (thread)->link.next = 0;                                            \
        (queue)->tail = (thread);                                           \
    } while (0)

#define ENQUEUE_THREAD_PRIO(thread, queue, link)                             \
    do {                                                                     \
        OSThread* __prev;                                                    \
        OSThread* __next;                                                    \
        for (__next = (queue)->head;                                        \
             __next && (__next->priority <= (thread)->priority);             \
             __next = __next->link.next)                                    \
            ;                                                               \
        if (__next == NULL) {                                                \
            ENQUEUE_THREAD(thread, queue, link);                            \
        } else {                                                             \
            (thread)->link.next = __next;                                   \
            __prev = __next->link.prev;                                     \
            __next->link.prev = (thread);                                   \
            (thread)->link.prev = __prev;                                   \
            if (__prev == NULL) {                                            \
                (queue)->head = (thread);                                   \
            } else {                                                        \
                __prev->link.next = (thread);                               \
            }                                                                \
        }                                                                    \
    } while (0)

#define DEQUEUE_THREAD(thread, queue, link)                                  \
    do {                                                                     \
        OSThread* __next = (thread)->link.next;                             \
        OSThread* __prev = (thread)->link.prev;                             \
        if (__next == NULL) {                                                \
            (queue)->tail = __prev;                                         \
        } else {                                                             \
            __next->link.prev = __prev;                                     \
        }                                                                    \
        if (__prev == NULL) {                                                \
            (queue)->head = __next;                                         \
        } else {                                                             \
            __prev->link.next = __next;                                     \
        }                                                                    \
    } while (0)

/* real SDK stack bounds, verbatim (pikmin2 os.h/__ppc_eabi_linker.h) - real
 * linker-provided symbols, not constants */
extern u8 _stack_addr[];
extern u8 _stack_end[];

#define OS_THREAD_ATTR_DETACH 0x1
#define OS_PRIORITY_MIN 0
#define OS_PRIORITY_MAX 31

/* pikmin2-decomp-authored inline helper (their own comment: "Fabricated
 * helper inlines"), not confirmed-verbatim real SDK source - represents a
 * commonly-inlined pattern rather than a real named function */
static void InitMutexQueue(OSMutexQueue* queue) {
    queue->head = queue->tail = NULL;
}

static void SetCurrentThread(OSThread* thread) {
    SwitchThreadCallback(OSCurrentThread, thread);
    OSCurrentThread = thread;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/os/OSThread.c) */
void __OSThreadInit(void) {
    OSThread* thread = &DefaultThread;
    int prio;

    thread->state = OS_THREAD_STATE_RUNNING;
    thread->attr = OS_THREAD_ATTR_DETACH;
    thread->priority = thread->base = 16;
    thread->suspend = 0;
    thread->val = (void*) -1;
    thread->mutex = NULL;
    OSInitThreadQueue(&thread->queueJoin);
    InitMutexQueue(&thread->queueMutex);

    OS_CURRENT_FPU_CONTEXT = &thread->context;

    OSClearContext(&thread->context);
    OSSetCurrentContext(&thread->context);
    thread->stackBase = (void*) _stack_addr;
    thread->stackEnd = (void*) _stack_end;
    *(thread->stackEnd) = 0xDEADBABE;

    SetCurrentThread(thread);
    OSClearStack(0);

    RunQueueBits = 0;
    RunQueueHint = FALSE;
    for (prio = OS_PRIORITY_MIN; prio <= OS_PRIORITY_MAX; ++prio) {
        OSInitThreadQueue(&RunQueue[prio]);
    }

    OSInitThreadQueue(&__OSActiveThreadQueue);
    ENQUEUE_THREAD(thread, (&__OSActiveThreadQueue), linkActive);
    OSClearContext(&IdleContext);
    Reschedule = 0;
}

OSThread* OSGetCurrentThread(void) {
    return OSCurrentThread;
}

void OSInitThreadQueue(OSThreadQueue* queue) {
    queue->tail = NULL;
    queue->head = NULL;
}

/* real body confirmed via disasm to also treat state 0 ("never started") as
 * terminated, unlike tww's simpler `state == OS_THREAD_STATE_MORIBUND` - a
 * real Kero-specific extension, not a guess. */
BOOL OSIsThreadTerminated(OSThread* thread) {
    u16 state = thread->state;
    return state == OS_THREAD_STATE_MORIBUND || state == 0;
}

/* NonMatching: 10/16 words differ - a real register-preservation-copy
 * choice (retail loads `old` into a caller-saved register, then copies it
 * to a callee-saved one before the OSRestoreInterrupts call clobbers the
 * first; this compile skipped the copy and loaded straight into the
 * callee-saved register). Manual source reordering/retyping of `old`
 * couldn't influence it (same class as this project's other documented
 * "value must survive a call" register-allocation residuals). Closed via
 * decomp-permuter (tools/permuter_work/OSDisableScheduler, ~2060
 * iterations, found a real 0-diff candidate): introducing a second local
 * (`updated`) tangled with `old` via a chained assignment nudges MWCC's
 * register allocator into reproducing retail's exact copy. This is a
 * genuinely artificial, semantically-empty perturbation with no confirmed
 * basis in retail's real source shape - `updated` and the chained
 * assignment exist ONLY to influence codegen, not because retail is
 * believed to have had a second logical variable here. Verified
 * byte-identical via raw_bytes_match. */
s32 OSDisableScheduler(void) {
    s32 enabled = OSDisableInterrupts();
    s32 updated;
    s32 old = Reschedule;
    old = (updated = old);
    Reschedule = updated + 1;
    OSRestoreInterrupts(enabled);
    return old;
}

/* Same register-preservation-copy residual/fix as OSDisableScheduler's own
 * comment above (its exact mirror, `- 1` instead of `+ 1`) - see that
 * comment for the full explanation. `updated` is the same kind of
 * artificial, semantically-empty perturbation, not a claim about
 * retail's real source shape. Verified byte-identical via
 * raw_bytes_match. */
s32 OSEnableScheduler(void) {
    s32 enabled = OSDisableInterrupts();
    s32 updated;
    s32 old = Reschedule;
    old = (updated = old);
    Reschedule = updated - 1;
    OSRestoreInterrupts(enabled);
    return old;
}

/* removes a READY thread from its run queue, clearing the RunQueueBits bit
 * if it was the last thread at that priority. Used whenever a READY
 * thread's state changes and it needs to leave the run queue. */
void UnsetRun(OSThread* thread) {
    OSThreadQueue* queue = thread->queue;
    DEQUEUE_THREAD(thread, queue, link);
    if (queue->head == NULL) {
        RunQueueBits &= ~(1 << (31 - thread->priority));
    }
    thread->queue = NULL;
}

s32 __OSGetEffectivePriority(OSThread* thread) {
    s32 priority = thread->base;
    OSMutex* mutex;

    for (mutex = thread->queueMutex.head; mutex != NULL; mutex = mutex->link.next) {
        OSThread* waiter = mutex->queue.head;
        if (waiter != NULL && waiter->priority < priority) {
            priority = waiter->priority;
        }
    }
    return priority;
}

static OSThread* SetEffectivePriority(OSThread* thread, s32 priority) {
    switch (thread->state) {
    case OS_THREAD_STATE_READY:
        UnsetRun(thread);
        thread->priority = priority;
        thread->queue = &RunQueue[thread->priority];
        ENQUEUE_THREAD(thread, thread->queue, link);
        RunQueueBits |= 1 << (31 - thread->priority);
        RunQueueHint = 1;
        return NULL;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = 1;
        thread->priority = priority;
        return NULL;
    case OS_THREAD_STATE_WAITING:
        DEQUEUE_THREAD(thread, thread->queue, link);
        thread->priority = priority;
        ENQUEUE_THREAD_PRIO(thread, thread->queue, link);
        return thread->mutex ? thread->mutex->thread : NULL;
    default:
        return NULL;
    }
}

void __OSPromoteThread(OSThread* thread, s32 priority) {
    OSThread* next = thread;
    while (next->suspend <= 0 && next->priority > priority) {
        next = SetEffectivePriority(next, priority);
        if (next == NULL) {
            break;
        }
    }
}

static OSThread* SelectThread(BOOL yield) {
    OSThread* current;
    OSThread* next;
    OSThread* nextNext;
    s32 priority;

    if (Reschedule > 0) {
        return NULL;
    }

    current = OSCurrentThread;
    if (OSGetCurrentContext() != (OSContext*) current) {
        return NULL;
    }

    if (current != NULL) {
        if (current->state == OS_THREAD_STATE_RUNNING) {
            if (!yield && current->priority <= __cntlzw(RunQueueBits)) {
                return NULL;
            }
            current->state = OS_THREAD_STATE_READY;
            current->queue = &RunQueue[current->priority];
            ENQUEUE_THREAD(current, current->queue, link);
            RunQueueBits |= 1 << (31 - current->priority);
            RunQueueHint = 1;
        }
        if (!(current->state & OS_THREAD_STATE_MORIBUND) && OSSaveContext((OSContext*) current)) {
            return NULL;
        }
    }

    if (RunQueueBits == 0) {
        SwitchThreadCallback(OSCurrentThread, NULL);
        OSCurrentThread = NULL;
        OSSetCurrentContext(&IdleContext);
        do {
            OSEnableInterrupts();
            while (RunQueueBits == 0) {
            }
            OSDisableInterrupts();
        } while (RunQueueBits == 0);
        OSClearContext(&IdleContext);
    }

    RunQueueHint = 0;
    priority = __cntlzw(RunQueueBits);
    next = RunQueue[priority].head;
    nextNext = next->link.next;
    DEQUEUE_THREAD(next, &RunQueue[priority], link);
    if (RunQueue[priority].head == NULL) {
        RunQueueBits &= ~(1 << (31 - priority));
    }
    next->queue = NULL;
    next->state = OS_THREAD_STATE_RUNNING;

    SwitchThreadCallback(OSCurrentThread, next);
    OSCurrentThread = next;
    OSSetCurrentContext((OSContext*) next);
    OSLoadContext((OSContext*) next);
    return next;
}

void __OSReschedule(void) {
    if (RunQueueHint) {
        SelectThread(0);
    }
}

BOOL OSCreateThread(OSThread* thread, void* func, void* param, void* stackBase, u32 stackSize, OSPriority priority,
                     u16 attr) {
    u32* stack;
    s32 enabled;

    if (priority < 0 || priority > 31) {
        return FALSE;
    }

    thread->state = OS_THREAD_STATE_READY;
    thread->attr = attr & 1;
    thread->base = priority;
    thread->priority = priority;
    thread->suspend = 1;
    thread->val = (void*) -1;
    thread->mutex = NULL;
    thread->linkActive.next = NULL;
    thread->queueJoin.head = NULL;
    thread->queueJoin.tail = NULL;
    thread->queueMutex.head = NULL;
    thread->queueMutex.tail = NULL;

    stack = (u32*) ((u32) stackBase & ~7);
    stack[-2] = 0;
    stack[-1] = 0;

    OSInitContext((OSContext*) thread, (u32) func, (u32) (stack - 2));
    thread->context.gpr[3] = (u32) param;
    thread->context.lr = (u32) OSExitThread;
    thread->stackBase = (u8*) stackBase;
    thread->stackEnd = (u32*) ((u32) stackBase - stackSize);
    *thread->stackEnd = 0xDEADBABE;
    thread->error = 0;
    thread->specific[0] = NULL;
    thread->specific[1] = NULL;

    enabled = OSDisableInterrupts();
    if (*(u32*) ((u8*) __OSErrorTable + 0x40) != 0) {
        /* real per-Kero debug-context poisoning, confirmed via disasm:
         * fills every fpr[]/ps[] double (all 32 of each) with -1, gated by
         * a debug/JTAG-style flag at __OSErrorTable+0x40 - likely never
         * true in the retail build */
        s32 i;
        u32* fpr = (u32*) thread->context.fpr;
        u32* ps = (u32*) thread->context.ps;
        for (i = 0; i < 64; i++) {
            fpr[i] = -1;
            ps[i] = -1;
        }
    }

    if (OSActiveThreadQueueTail == NULL) {
        OSActiveThreadQueueHead = thread;
    } else {
        OSActiveThreadQueueTail->linkActive.next = thread;
    }
    thread->linkActive.prev = OSActiveThreadQueueTail;
    thread->linkActive.next = NULL;
    OSActiveThreadQueueTail = thread;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

/**
 * TRUE 100% (raw_bytes_match, near-100% hunt pass, 2026-09). Real logic
 * and shape confirmed against pikmin2's own matching OSExitThread (same
 * SDK build - see kero_pikmin2_sdk_match). Closed from an inherited
 * 14-raw-diff gap via 3 real structural fixes, all recovered by
 * comparing directly against pikmin2's own real `OSExitThread` and its
 * `RemoveItem` macro (include/Dolphin/OS/OSThread.h there): (1)
 * `OSDisableInterrupts()` must be called BEFORE reading
 * `OSCurrentThread`, not after - matches pikmin2's own real evaluation
 * order (`enable = OSDisableInterrupts(); thread = __OSCurrentThread;`)
 * exactly; harmless to reorder semantically (nothing else can touch
 * OSCurrentThread between the two reads) but changes register
 * allocation; (2) the active-thread-queue unlink block must follow the
 * real `RemoveItem` macro shape exactly - declare `next` before `prev`
 * (matching the macro's own `next = ...; prev = ...;` assignment
 * order) and check `next == NULL` (updating the queue TAIL) BEFORE
 * checking `prev == NULL` (updating the queue HEAD), not the
 * intuitively-ordered head-then-tail this project's inherited version
 * used; (3) the unlink block's `queue->head`/`queue->tail` writes must
 * go through the real `__OSActiveThreadQueue` struct global (its own
 * `.head`/`.tail` fields, same struct RemoveItem's macro parameter
 * addresses) rather than this file's own separately-`#define`d
 * `OSActiveThreadQueueHead`/`OSActiveThreadQueueTail` raw-address
 * macros - even though both forms read/write the identical 8 bytes at
 * 0x800000DC, going through one shared struct lvalue instead of two
 * independent pointer-cast expressions freed up the exact register
 * (r3) retail keeps free for the immediately-following `lis r3,
 * 0x8000`/OSActiveThreadQueueHead-address reuse. Fix (3) alone closed
 * the final 5-byte residual that fixes (1)+(2) left behind.
 */
void OSExitThread(void* val) {
    OSThread* self;
    s32 enabled = OSDisableInterrupts();

    self = OSCurrentThread;
    OSClearContext((OSContext*) self);
    if (self->attr & 1) {
        OSThread* next = self->linkActive.next;
        OSThread* prev = self->linkActive.prev;
        if (next == NULL) {
            __OSActiveThreadQueue.tail = prev;
        } else {
            next->linkActive.prev = prev;
        }
        if (prev == NULL) {
            __OSActiveThreadQueue.head = next;
        } else {
            prev->linkActive.next = next;
        }
        self->state = 0;
    } else {
        self->state = OS_THREAD_STATE_MORIBUND;
        self->val = val;
    }

    __OSUnlockAllMutex(self);
    OSWakeupThread(&self->queueJoin);
    RunQueueHint = 1;
    __OSReschedule();
    OSRestoreInterrupts(enabled);
}

s32 OSResumeThread(OSThread* thread) {
    s32 suspend = thread->suspend;
    s32 enabled = OSDisableInterrupts();

    thread->suspend = suspend - 1;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_READY:
            thread->priority = __OSGetEffectivePriority(thread);
            thread->queue = &RunQueue[thread->priority];
            ENQUEUE_THREAD(thread, thread->queue, link);
            RunQueueBits |= 1 << (31 - thread->priority);
            RunQueueHint = 1;
            break;
        case OS_THREAD_STATE_WAITING:
            DEQUEUE_THREAD(thread, thread->queue, link);
            thread->priority = __OSGetEffectivePriority(thread);
            ENQUEUE_THREAD_PRIO(thread, thread->queue, link);
            if (thread->mutex != NULL) {
                __OSPromoteThread(thread->mutex->thread, thread->priority);
            }
            break;
        }
        if (RunQueueHint) {
            SelectThread(0);
        }
    }

    OSRestoreInterrupts(enabled);
    return suspend;
}

s32 OSSuspendThread(OSThread* thread) {
    s32 suspend = thread->suspend;
    s32 enabled = OSDisableInterrupts();

    thread->suspend = suspend + 1;
    if (suspend == 0) {
        switch (thread->state) {
        case OS_THREAD_STATE_WAITING:
            break;
        case OS_THREAD_STATE_RUNNING:
            RunQueueHint = 1;
            thread->state = OS_THREAD_STATE_READY;
            break;
        case OS_THREAD_STATE_READY:
            UnsetRun(thread);
            break;
        case OS_THREAD_STATE_MORIBUND:
            DEQUEUE_THREAD(thread, thread->queue, link);
            thread->priority = 32;
            thread->queue = &RunQueue[thread->priority];
            ENQUEUE_THREAD(thread, thread->queue, link);
            if (thread->mutex != NULL) {
                __OSPromoteThread(thread->mutex->thread, thread->priority);
            }
            break;
        }
        if (RunQueueHint) {
            SelectThread(0);
        }
    }

    OSRestoreInterrupts(enabled);
    return suspend;
}

void OSCancelThread(OSThread* thread) {
    u16 state = thread->state;
    s32 enabled = OSDisableInterrupts();

    switch (state) {
    case OS_THREAD_STATE_READY:
        if (thread->suspend <= 0) {
            UnsetRun(thread);
        }
        break;
    case OS_THREAD_STATE_RUNNING:
        RunQueueHint = 1;
        break;
    case OS_THREAD_STATE_WAITING:
        DEQUEUE_THREAD(thread, thread->queue, link);
        thread->queue = NULL;
        if (thread->suspend <= 0 && thread->mutex != NULL) {
            __OSPromoteThread(thread->mutex->thread, __OSGetEffectivePriority(thread->mutex->thread));
        }
        break;
    default:
        OSRestoreInterrupts(enabled);
        return;
    }

    OSClearContext((OSContext*) thread);
    if (thread->attr & 1) {
        OSThread* prev = thread->linkActive.prev;
        OSThread* next = thread->linkActive.next;
        if (prev == NULL) {
            OSActiveThreadQueueHead = next;
        } else {
            prev->linkActive.next = next;
        }
        if (next == NULL) {
            OSActiveThreadQueueTail = prev;
        } else {
            next->linkActive.prev = prev;
        }
        thread->state = 0;
    } else {
        thread->state = OS_THREAD_STATE_MORIBUND;
    }

    __OSUnlockAllMutex(thread);
    OSWakeupThread(&thread->queueJoin);
    if (RunQueueHint) {
        SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
}

void OSSleepThread(OSThreadQueue* queue) {
    int enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();

    currentThread->state = OS_THREAD_STATE_WAITING;
    currentThread->queue = queue;
    ENQUEUE_THREAD_PRIO(currentThread, queue, link);

    RunQueueHint = 1;
    __OSReschedule();

    OSRestoreInterrupts(enabled);
}

void OSWakeupThread(OSThreadQueue* queue) {
    s32 enabled = OSDisableInterrupts();
    OSThread* thread;

    while ((thread = queue->head) != NULL) {
        DEQUEUE_THREAD(thread, queue, link);
        thread->state = OS_THREAD_STATE_READY;
        if (thread->suspend <= 0) {
            thread->queue = &RunQueue[thread->priority];
            ENQUEUE_THREAD(thread, thread->queue, link);
            RunQueueBits |= 1 << (31 - thread->priority);
            RunQueueHint = 1;
        }
    }

    if (RunQueueHint) {
        SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/os/OSThread.c) */
void OSClearStack(u8 val) {
    register u32 sp;
    register u32* p;
    register u32 pattern;

    pattern = ((u32) val << 24) | ((u32) val << 16) | ((u32) val << 8) | (u32) val;
    sp = (u32) OSGetStackPointer();
    for (p = OSCurrentThread->stackEnd + 1; p < (u32*) sp; ++p) {
        *p = pattern;
    }
}
