#ifndef _DOLPHIN_OS_OSTIME
#define _DOLPHIN_OS_OSTIME

#include <dolphin/types.h>

typedef s64 OSTime;
typedef u32 OSTick;

extern OSTime OS_SYSTEM_TIME AT_ADDRESS(0x800030D8);
extern u32 __OSBusClock AT_ADDRESS(0x800000F8);

#define OS_BUS_CLOCK (__OSBusClock)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))
#define OSMicrosecondsToTicks(usec) (((usec) * (OS_TIMER_CLOCK / 125000)) / 8)
#define OSSecondsToTicks(sec) ((sec) * OS_TIMER_CLOCK)

OSTime OSGetTime(void);
OSTime __OSGetSystemTime(void);
OSTime __OSTimeToSystemTime(OSTime time);

#endif
