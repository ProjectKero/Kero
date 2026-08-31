#include <dolphin/types.h>
#include <dolphin/os.h>
#include <stdarg.h>
#include <stdio.h>

/* real SDK name/body, verbatim (pikmin2 OSError.c) - split into its own file
 * since OSPanic.c sits address-contiguously right after it in Kero's build,
 * so OSReport can't share a translation unit with OSSetErrorHandler/
 * __OSUnhandledException (see OSError.c) despite being the same real source
 * file - a single compiled object can't be split across non-contiguous DOL
 * addresses */
void OSReport(const char* msg, ...) {
    va_list marker;

    va_start(marker, msg);
    vprintf(msg, marker);
    va_end(marker);
}
