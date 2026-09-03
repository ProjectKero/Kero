#ifndef _STDLIB_H_
#define _STDLIB_H_

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned long size_t;
#endif

void free(void* ptr);

typedef int (*_compare_function)(const void* elem1, const void* elem2);
void qsort(void* table_base, size_t num_members, size_t member_size, _compare_function compare_members);

#endif
