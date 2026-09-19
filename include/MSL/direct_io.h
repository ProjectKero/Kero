#ifndef MSL_DIRECT_IO_H
#define MSL_DIRECT_IO_H

#include <stdio.h>

size_t __fwrite(const void* buffer, size_t size, size_t count, FILE* stream);

#endif
