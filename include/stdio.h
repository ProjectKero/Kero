#ifndef _STDIO_H_
#define _STDIO_H_

#include <stdarg.h>
#include <MSL/ansi_files.h>

int printf(const char* format, ...);
int vprintf(const char* format, va_list arg);
int sprintf(char* s, const char* format, ...);
int fclose(FILE* file);
int fflush(FILE* file);
long ftell(FILE* stream);
int fseek(FILE* stream, unsigned long offset, int origin);
int fwide(FILE* stream, int mode);
size_t fwrite(const void* buffer, size_t size, size_t count, FILE* stream);

#endif
