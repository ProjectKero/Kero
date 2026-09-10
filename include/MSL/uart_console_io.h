#ifndef _MSL_UART_CONSOLE_IO
#define _MSL_UART_CONSOLE_IO

#include <dolphin/types.h>

/* Still undecompiled - real TRK/EXIUart internals (__TRK_write_console is
 * fn_800F747C). See src/MSL/uart_console_io.c's own file comment. */
s32 InitializeUART(u32 baud);
s32 WriteUARTN(s32 buf, s32 len);
s32 __TRK_write_console(s32 handle, s32 buf, s32 *count, s32 devEnv);
s32 __close_console(s32 handle);

#endif
