#ifndef _DOLPHIN_OS_OSTHREAD
#define _DOLPHIN_OS_OSTHREAD

#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>

typedef struct OSThread OSThread;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSThreadLink OSThreadLink;
typedef s32 OSPriority;

typedef struct OSMutex OSMutex;
typedef struct OSMutexQueue OSMutexQueue;
typedef struct OSMutexLink OSMutexLink;

struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
};

struct OSThreadLink {
    OSThread* next;
    OSThread* prev;
};

struct OSMutexQueue {
    OSMutex* head;
    OSMutex* tail;
};

struct OSMutexLink {
    OSMutex* next;
    OSMutex* prev;
};

struct OSThread {
    /* 0x000 */ OSContext context;
    /* 0x2C8 */ u16 state;
    /* 0x2CA */ u16 attr;
    /* 0x2CC */ s32 suspend;
    /* 0x2D0 */ OSPriority priority;
    /* 0x2D4 */ OSPriority base;
    /* 0x2D8 */ void* val;
    /* 0x2DC */ OSThreadQueue* queue;
    /* 0x2E0 */ OSThreadLink link;
    /* 0x2E8 */ OSThreadQueue queueJoin;
    /* 0x2F0 */ OSMutex* mutex;
    /* 0x2F4 */ OSMutexQueue queueMutex;
    /* 0x2FC */ OSThreadLink linkActive;
    /* 0x304 */ u8* stackBase;
    /* 0x308 */ u32* stackEnd;
    /* 0x30C */ s32 error;
    /* 0x310 */ void* specific[2];
};

enum OS_THREAD_STATE {
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_RUNNING = 2,
    OS_THREAD_STATE_WAITING = 4,
    OS_THREAD_STATE_MORIBUND = 8
};

/* __OSCurrentContext/__OSFPUContext (pikmin2's real names for the same pair
 * of globals) already exist under this project's own names,
 * OS_CURRENT_CONTEXT/OS_CURRENT_FPU_CONTEXT - see OSContext.h.
 * __OSActiveThreadQueue (real address 0x800000DC) isn't declared here -
 * MWCC's AT_ADDRESS syntax doesn't support a struct-typed declarator. */
extern OSThread* __OSCurrentThread AT_ADDRESS(0x800000E4);

OSThread* OSGetCurrentThread(void);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);
void OSInitThreadQueue(OSThreadQueue* queue);
void __OSThreadInit(void);
void OSClearStack(u8 val);
BOOL OSIsThreadTerminated(OSThread* thread);
void OSYieldThread(void); /* real body not yet ported */
s32 OSDisableScheduler(void);
s32 OSEnableScheduler(void);
s32 __OSGetEffectivePriority(OSThread* thread);
void __OSPromoteThread(OSThread* thread, s32 priority);
void __OSReschedule(void);
BOOL OSCreateThread(OSThread* thread, void* func, void* param, void* stackBase, u32 stackSize, OSPriority priority,
                     u16 attr);
void OSExitThread(void* val);
s32 OSResumeThread(OSThread* thread);
s32 OSSuspendThread(OSThread* thread);
void OSCancelThread(OSThread* thread);

#define AddTailMutex(queue, mutex, link) \
    do { \
        OSMutex* prev; \
        prev = (queue)->tail; \
        if (prev == NULL) \
            (queue)->head = (mutex); \
        else \
            prev->link.next = (mutex); \
        (mutex)->link.prev = prev; \
        (mutex)->link.next = NULL; \
        (queue)->tail = (mutex); \
    } while (0)

#define RemoveHeadMutex(queue, mutex, link) \
    do { \
        OSMutex* next; \
        (mutex) = (queue)->head; \
        next = (mutex)->link.next; \
        if (next == NULL) \
            (queue)->tail = NULL; \
        else \
            next->link.prev = NULL; \
        (queue)->head = next; \
    } while (0)

#define RemoveItemMutex(queue, mutex, link) \
    do { \
        OSMutex* next; \
        OSMutex* prev; \
        next = (mutex)->link.next; \
        prev = (mutex)->link.prev; \
        if (next == NULL) \
            (queue)->tail = prev; \
        else \
            next->link.prev = prev; \
        if (prev == NULL) \
            (queue)->head = next; \
        else \
            prev->link.next = next; \
    } while (0)

#endif
