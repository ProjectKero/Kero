#ifndef _GAME_ZLIB
#define _GAME_ZLIB

/* Kero's own platform hook for the real zlib 1.1.3 port living in
 * src/zlib/+include/zlib/ (verbatim upstream source/headers, never
 * hand-edited - see src/zlib/zutil.c's own top comment). MY_ZCALLOC
 * tells zutil.c's own "#ifndef MY_ZCALLOC" block to skip its stock
 * calloc/free-based zcalloc/zcfree in favor of this project's own (see
 * src/zlib/zcalloc.c/zcfree.c - real zcalloc/zcfree text with
 * GameHeapAlloc/GameHeapFree substituted for calloc/free). STDC/
 * NO_ERRNO_H are passed as real per-Object cflags instead of set here,
 * so the actual ported zlib/*.c files stay byte-verbatim upstream text
 * with no header prepended ahead of their own real first #include. */
#define MY_ZCALLOC

#include "zlib/zutil.h"

#endif
