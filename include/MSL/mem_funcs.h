#ifndef _MSL_MEM_FUNCS
#define _MSL_MEM_FUNCS

#include <string.h>

void __copy_longs_aligned(void* dst, const void* src, size_t n);
void __copy_longs_rev_aligned(void* dst, const void* src, size_t n);
void __copy_longs_unaligned(void* dst, const void* src, size_t n);
void __copy_longs_rev_unaligned(void* dst, const void* src, size_t n);

#endif
