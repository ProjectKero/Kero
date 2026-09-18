#include <dolphin/types.h>
#include <stdarg.h>
#include <stdlib.h>
#include "MSL/pformatter.h"

/* Real address 0x800F9F90 - the very FIRST function in Kero's own real
 * link order for this whole printf/parse_format range (confirmed via
 * config/GKREB2/splits.txt), split from MSL/printf.c (where every
 * reference decomp - pikmin2, tww, smstrikers-decomp - keeps this whole
 * function family in one TU with sprintf calling __pformatter/
 * __StringWrite directly) purely so the other 11 functions in that file
 * can ship their own independently-verified src/ bytes as Matching
 * without being held hostage by this one function's still-open residual. */
typedef struct {
    char* CharStr;
    unsigned long MaxCharCount;
    unsigned long CharsWritten;
} __OutStrCtrl;

/**
 * @note Address: 0x800F9F90
 * @note Size: 0xE0
 *
 * NonMatching: one extra callee-saved register vs retail (r25-r31 vs
 * r26-r31); logic is correct and verified against real disassembly.
 * Retail keeps `s` resident across the __pformatter call in its own
 * dedicated register; tried re-deriving the post-call pointer from
 * `osc.CharStr` instead of `s` (same value, might avoid the extra
 * register) - that traded the extra register for an extra reload
 * instruction instead, same net size difference, reverted. A real
 * register-allocation tie-break, not chased further this pass.
 */
int sprintf(const char* s, const char* format, ...)
{
    int end;
    __OutStrCtrl osc;
    va_list args;

    osc.CharStr = (char*) s;
    osc.MaxCharCount = 0x02000000;
    osc.CharsWritten = 0;

    va_start(args, format);
    end = __pformatter(&__StringWrite, &osc, format, args);

    if (s) {
        int idx = -2;
        if (end != -1) {
            idx = end;
        }
        ((char*) s)[idx] = 0;
    }

    return end;
}
