#ifndef _STDLIB_H_
#define _STDLIB_H_

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned long size_t;
#endif

#ifndef _WCHAR_T
#define _WCHAR_T
typedef unsigned short wchar_t;
#endif

void free(void* ptr);

typedef int (*_compare_function)(const void* elem1, const void* elem2);
void qsort(void* table_base, size_t num_members, size_t member_size, _compare_function compare_members);

/* real MSL body: src/MSL/mbstring.c. Returns the number of bytes written
 * (size_t), never a negative sentinel - src/MSL/printf.c's own `< 0`
 * error check against this call's result is dead code under the real
 * body (its only early-out returns 0), not evidence the real return type
 * is signed. */
size_t wcstombs(char* s, const wchar_t* pwcs, size_t n);

#ifdef __MWERKS__
#define abs(x) __abs(x)
#else
static inline int abs(int x) {
    int mask = x >> 31;
    return (x + mask) ^ mask;
}
#endif

#endif
