#ifndef _STRING
#define _STRING

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned long size_t;
#endif

void* memset(void* dst, int val, size_t n);
void* memcpy(void* dst, const void* src, size_t n);
void* memmove(void* dst, const void* src, size_t n);
int memcmp(const void* lhs, const void* rhs, size_t n);
void* __memrchr(const void* ptr, int ch, size_t count);
char* strncpy(char* dst, const char* src, size_t n);
int strcmp(const char* str1, const char* str2);
int strncmp(const char* str1, const char* str2, unsigned long n);
char* strchr(const char* s, int c);
void* memchr(const void* s, int c, size_t n);
size_t strlen(const char* s);

char *strcpy(char *dst, const char *src);

#endif
