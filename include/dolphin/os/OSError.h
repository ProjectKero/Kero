#ifndef _DOLPHIN_OS_OSERROR
#define _DOLPHIN_OS_OSERROR

#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>

typedef u16 OSError;
typedef u8 __OSException;

#define OS_ERROR_SYSTEM_RESET 0
#define OS_ERROR_MACHINE_CHECK 1
#define OS_ERROR_DSI 2
#define OS_ERROR_ISI 3
#define OS_ERROR_INTERRUPT 4
#define OS_ERROR_ALIGNMENT 5
#define OS_ERROR_PROGRAM 6
#define OS_ERROR_FLOATING_POINT 7
#define OS_ERROR_DECREMENTER 8
#define OS_ERROR_SYSTEM_CALL 9
#define OS_ERROR_TRACE 10
#define OS_ERROR_PERFORMANCE_MONITOR 11
#define OS_ERROR_BREAKPOINT 12
#define OS_ERROR_RESERVED 13
#define OS_ERROR_THERMAL_INTERRUPT 14
#define OS_ERROR_MEMORY_PROTECTION 15
#define OS_ERROR_FLOATING_POINT_EXCEPTION 16

typedef void (*OSErrorHandler)(OSError error, OSContext* context, ...);

OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler);

typedef void (*OSExceptionHandler)(__OSException exception, OSContext* context);

OSExceptionHandler __OSGetExceptionHandler(__OSException exception);
OSExceptionHandler __OSSetExceptionHandler(__OSException exception, OSExceptionHandler handler);

#endif
