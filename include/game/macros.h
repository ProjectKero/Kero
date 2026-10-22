#ifndef GAME_MACROS_H
#define GAME_MACROS_H

/* The number of elements in array `a` (not a pointer). */
#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* The smaller and the larger of `a` and `b`; each argument may be evaluated twice. */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* The absolute value of `x`; the argument may be evaluated twice. */
#define ABS(x) ((x) < 0 ? -(x) : (x))

#endif
