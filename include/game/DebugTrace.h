#ifndef GAME_DEBUGTRACE_H
#define GAME_DEBUGTRACE_H

/* TRACE(fmt, ...) prints through OSReport in a `configure.py --trace` build
 * (which defines KERO_TRACE) and compiles to nothing otherwise, so traces
 * can stay in the source without touching the matching build. */
#ifdef KERO_TRACE
#include <dolphin/os.h>
#define TRACE(...) OSReport(__VA_ARGS__)
#else
#define TRACE(...) ((void) 0)
#endif

#endif
