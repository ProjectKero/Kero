#ifndef _STRING
#define _STRING

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned long size_t;
#endif

void* memset(void* dst, int val, size_t n);
void* memcpy(void* dst, const void* src, size_t n);
void* __memrchr(const void* ptr, int ch, size_t count);
char* strncpy(char* dst, const char* src, size_t n);

#endif
