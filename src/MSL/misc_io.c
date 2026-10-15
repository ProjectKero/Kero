#include <MSL/ansi_files.h>

typedef void (*__close_all_proc)(void);

extern void (*__stdio_exit)(void);

/**
 * @note Match: 100%
 */
void __stdio_atexit(void)
{
    __stdio_exit = __close_all;
}
