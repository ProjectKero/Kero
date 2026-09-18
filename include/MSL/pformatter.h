#ifndef MSL_PFORMATTER
#define MSL_PFORMATTER

#include <stdarg.h>
#include <stdlib.h>

/* Real internal MSL/printf.c helpers, exposed here only because
 * MSL/sprintf.c is a real separate object in Kero's own link order
 * (sprintf sits at the very start of the combined printf/parse_format
 * range, 0x800F9F90, before __pformatter/__StringWrite themselves -
 * confirmed via config/GKREB2/splits.txt) - every reference decomp
 * (pikmin2, tww, smstrikers-decomp) keeps this whole family in one TU
 * with no cross-file boundary here at all. */
int __pformatter(void *(*WriteProc)(void *, const char *, size_t), void *WriteProcArg, const char *format_str, va_list arg);
void *__StringWrite(void *pCtrl, const char *pBuffer, size_t char_num);

#endif
