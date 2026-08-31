#include <Runtime.PPCEABI.H/global_destructor_chain.h>
extern void _ExitProcess(void);

extern void (*_dtors[])(void);

extern void (*__atexit_funcs[64])(void);

extern void (*__console_exit)(void);

extern void (*__stdio_exit)(void);

extern int __atexit_curr_func;

extern int __aborting;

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
