#include <Runtime.PPCEABI.H/global_destructor_chain.h>
#include <MSL/abort_exit.h>

extern void (*_dtors[])(void);

void (*__atexit_funcs[64])(void);

void (*__console_exit)(void);

void (*__stdio_exit)(void);

int __atexit_curr_func;

int __aborting;

/**
 * @note Match: 100%
 */
void exit(int status)
{
    void (**dtor)(void);

    if (!__aborting) {
        __destroy_global_chain();

        dtor = _dtors;
        while (*dtor != 0) {
            (*dtor)();
            dtor++;
        }

        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }

    while (__atexit_curr_func > 0)
        __atexit_funcs[--__atexit_curr_func]();

    if (__console_exit != 0) {
        __console_exit();
        __console_exit = 0;
    }

    _ExitProcess();
}
