#ifndef _MSL_UART_CONSOLE_IO
#define _MSL_UART_CONSOLE_IO

#include <stddef.h>
#include <MSL/ansi_files.h>

int __write_console(__file_handle handle, unsigned char* buffer, size_t* count, __idle_proc idle_proc);

#endif
