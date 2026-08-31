#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSError.h>
#include <dolphin/os/OSThread.h>

extern BOOL __DVDTestAlarm(OSAlarm* alarm);

void OSRegisterVersion(const char* version) {
    OSReport("%s\n", version);
}

static void DecrementerExceptionCallback(register __OSException exception, register OSContext* context);
static void DecrementerExceptionHandler(register __OSException exception, register OSContext* context);

static OSAlarmQueue AlarmQueue;

static BOOL OnReset(BOOL final);

static OSResetFunctionInfo ResetFunctionInfo = {
    OnReset,
    0xFFFFFFFF,
};

void OSInitAlarm(void) {
    if (__OSGetExceptionHandler(8) != DecrementerExceptionHandler) {
        AlarmQueue.head = AlarmQueue.tail = NULL;
        __OSSetExceptionHandler(8, DecrementerExceptionHandler);
        OSRegisterResetFunction(&ResetFunctionInfo);
    }
}

void OSCreateAlarm(OSAlarm* alarm) {
    alarm->handler = NULL;
    alarm->tag = 0;
}

static void SetTimer(OSAlarm* alarm) {
    OSTime delta;

    delta = alarm->fire_time - __OSGetSystemTime();
    if (delta < 0) {
        PPCMtdec(0);
    } else if (delta < 0x80000000) {
        PPCMtdec((u32) delta);
    } else {
        PPCMtdec(0x7fffffff);
    }
}

static void InsertAlarm(OSAlarm* alarm, OSTime fire, OSAlarmHandler handler) {
    OSAlarm* next;
    OSAlarm* prev;

    if (0 < alarm->period_time) {
        OSTime time = __OSGetSystemTime();

        fire = alarm->start_time;
        if (alarm->start_time < time) {
            fire += alarm->period_time * ((time - alarm->start_time) / alarm->period_time + 1);
        }
    }

    alarm->handler = handler;
    alarm->fire_time = fire;

    for (next = AlarmQueue.head; next; next = next->link.next) {
        if (next->fire_time <= fire) {
            continue;
        }

        alarm->link.prev = next->link.prev;
        next->link.prev = alarm;
        alarm->link.next = next;
        prev = alarm->link.prev;
        if (prev) {
            prev->link.next = alarm;
        } else {
            AlarmQueue.head = alarm;
            SetTimer(alarm);
        }
        return;
    }

    alarm->link.next = 0;
    prev = AlarmQueue.tail;
    AlarmQueue.tail = alarm;
    alarm->link.prev = prev;

    if (prev) {
        prev->link.next = alarm;
    } else {
        AlarmQueue.head = AlarmQueue.tail = alarm;
        SetTimer(alarm);
    }
}

void OSSetAlarm(OSAlarm* alarm, OSTime tick, OSAlarmHandler handler) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    alarm->period_time = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + tick, handler);
    OSRestoreInterrupts(enabled);
}

void OSCancelAlarm(OSAlarm* alarm) {
    OSAlarm* next;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    if (alarm->handler == 0) {
        OSRestoreInterrupts(enabled);
        return;
    }

    next = alarm->link.next;
    if (next == 0) {
        AlarmQueue.tail = alarm->link.prev;
    } else {
        next->link.prev = alarm->link.prev;
    }
    if (alarm->link.prev) {
        alarm->link.prev->link.next = next;
    } else {
        AlarmQueue.head = next;
        if (next) {
            SetTimer(next);
        }
    }
    alarm->handler = 0;

    OSRestoreInterrupts(enabled);
}

static void DecrementerExceptionCallback(register __OSException exception, register OSContext* context) {
    OSAlarm* alarm;
    OSAlarm* next;
    OSAlarmHandler handler;
    OSTime time;
    OSContext exceptionContext;
    time = __OSGetSystemTime();
    alarm = AlarmQueue.head;
    if (alarm == 0) {
        OSLoadContext(context);
    }

    if (time < alarm->fire_time) {
        SetTimer(alarm);
        OSLoadContext(context);
    }

    next = alarm->link.next;
    AlarmQueue.head = next;
    if (next == 0) {
        AlarmQueue.tail = 0;
    } else {
        next->link.prev = 0;
    }

    handler = alarm->handler;
    alarm->handler = 0;
    if (0 < alarm->period_time) {
        InsertAlarm(alarm, 0, handler);
    }

    if (AlarmQueue.head) {
        SetTimer(AlarmQueue.head);
    }

    OSDisableScheduler();
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    handler(alarm, context);
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(context);
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

static ASM void DecrementerExceptionHandler(register __OSException exception, register OSContext* context)
{
#ifdef __MWERKS__ // clang-format off
    nofralloc

    stw r0, OSContext.gpr[0](context)
    stw r1, OSContext.gpr[1](context)
    stw r2, OSContext.gpr[2](context)
    stmw r6, OSContext.gpr[6](context)
    mfspr r0, 0x391
    stw r0, OSContext.gqr[1](context)
    mfspr r0, 0x392
    stw r0, OSContext.gqr[2](context)
    mfspr r0, 0x393
    stw r0, OSContext.gqr[3](context)
    mfspr r0, 0x394
    stw r0, OSContext.gqr[4](context)
    mfspr r0, 0x395
    stw r0, OSContext.gqr[5](context)
    mfspr r0, 0x396
    stw r0, OSContext.gqr[6](context)
    mfspr r0, 0x397
    stw r0, OSContext.gqr[7](context)

    stwu r1, -8(r1)
    b DecrementerExceptionCallback
#endif // clang-format on
}

static BOOL OnReset(BOOL final) {
    OSAlarm* alarm;
    OSAlarm* next;

    if (final != FALSE) {
        alarm = AlarmQueue.head;
        next = (alarm) ? alarm->link.next : NULL;

        while (alarm != NULL) {
            if (__DVDTestAlarm(alarm) == FALSE) {
                OSCancelAlarm(alarm);
            }

            alarm = next;
            next = (alarm) ? alarm->link.next : NULL;
        }
    }

    return TRUE;
}
