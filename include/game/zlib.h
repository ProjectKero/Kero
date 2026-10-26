#ifndef _GAME_ZLIB
#define _GAME_ZLIB

/* Kero's platform hook for zlib 1.1.3 (src/zlib/ and include/zlib/,
 * unmodified upstream source - see src/zlib/zutil.c's top comment).
 * MY_ZCALLOC tells zutil.c's "#ifndef MY_ZCALLOC" block to skip its stock
 * calloc/free-based zcalloc/zcfree in favor of our own
 * (src/zlib/zcalloc.c/zcfree.c, which use Z_Malloc/Z_Free in place of
 * calloc/free). STDC and NO_ERRNO_H are passed as compiler flags instead
 * of being set here, so the zlib/*.c files stay unmodified upstream text. */
#define MY_ZCALLOC

#include "zlib/zutil.h"

#endif
