#include <dolphin/types.h>
#include <MSL/uart_console_io.h>
#include "PowerPC_EABI_Support/MetroTRK/trk.h"

/* MSL's UART console writer (ac-decomp's uart_console_io.c). Unlike
 * pikmin2's uart_console_io_gcn.c, this build has no OSGetConsoleType()
 * guard around the body. */
static inline int __init_uart_console(void);

int __write_console(__file_handle handle, unsigned char* buffer, size_t* count, __idle_proc idle_proc) {
    if (__init_uart_console() != 0) {
        return 1;
    }

    if ((long) WriteUARTN(buffer, *count) != 0) {
        *count = 0;
        return 1;
    }

    __TRK_write_console(handle, buffer, count, (void*) idle_proc);
    return 0;
}

static inline int __init_uart_console(void) {
    static int initialized = 0;
    int ret = 0;

    if (initialized == 0) {
        ret = InitializeUART(0xE100);
        if (ret == 0) {
            initialized = 1;
        }
    }

    return ret;
}
