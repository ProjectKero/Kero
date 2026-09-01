#include <dolphin/os.h>

/* Address: 0x800D4044, Size: 0x38 */
void OSInitMutex(OSMutex* mutex)
{
    OSInitThreadQueue(&mutex->queue);
    mutex->thread = NULL;
    mutex->count = 0;
}

/* Address: 0x800D407C, Size: 0xDC */
void OSLockMutex(OSMutex* mutex)
{
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();
    OSThread* ownerThread;

    while (TRUE) {
        ownerThread = mutex->thread;
        if (ownerThread == 0) {
            mutex->thread = currentThread;
            mutex->count++;
            AddTailMutex(&currentThread->queueMutex, mutex, link);
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            __OSPromoteThread(mutex->thread, currentThread->priority);
            OSSleepThread(&mutex->queue);
            currentThread->mutex = NULL;
        }
    }
    OSRestoreInterrupts(enabled);
}

/* Address: 0x800D4158, Size: 0xC8 */
void OSUnlockMutex(OSMutex* mutex)
{
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();

    if (mutex->thread == currentThread && --mutex->count == 0) {
        RemoveItemMutex(&currentThread->queueMutex, mutex, link);
        mutex->thread = NULL;
        if (currentThread->priority < currentThread->base) {
            currentThread->priority = __OSGetEffectivePriority(currentThread);
        }

        OSWakeupThread(&mutex->queue);
    }
    OSRestoreInterrupts(enabled);
}

/* Address: 0x800D4220, Size: 0x70 */
void __OSUnlockAllMutex(OSThread* thread)
{
    OSMutex* mutex;

    while (thread->queueMutex.head) {
        RemoveHeadMutex(&thread->queueMutex, mutex, link);
        mutex->count = 0;
        mutex->thread = NULL;
        OSWakeupThread(&mutex->queue);
    }
}

/* Address: 0x800D4290, Size: 0x20 */
void OSInitCond(OSCond* cond)
{
    OSInitThreadQueue(&cond->queue);
}

/* Address: 0x800D42B0, Size: 0xD4 */
void OSWaitCond(OSCond* cond, OSMutex* mutex)
{
    BOOL enabled = OSDisableInterrupts();
    OSThread* currentThread = OSGetCurrentThread();
    s32 count;

    if (mutex->thread == currentThread) {
        count = mutex->count;
        mutex->count = 0;
        RemoveItemMutex(&currentThread->queueMutex, mutex, link);
        mutex->thread = NULL;

        if (currentThread->priority < currentThread->base) {
            currentThread->priority = __OSGetEffectivePriority(currentThread);
        }

        OSDisableScheduler();
        OSWakeupThread(&mutex->queue);
        OSEnableScheduler();
        OSSleepThread(&cond->queue);
        OSLockMutex(mutex);
        mutex->count = count;
    }

    OSRestoreInterrupts(enabled);
}

/* Address: 0x800D4384, Size: 0x20 */
void OSSignalCond(OSCond* cond)
{
    OSWakeupThread(&cond->queue);
}
