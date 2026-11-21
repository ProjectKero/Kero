/* The SDK's basic types for the Wii build, from <stdint.h> so they are the
 * same types libogc uses. */
#ifndef _DOLPHIN_TYPES_H_
#define _DOLPHIN_TYPES_H_

#include <stdint.h>

typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;
typedef int64_t s64;
typedef uint64_t u64;

typedef volatile s8 vs8;
typedef volatile u8 vu8;
typedef volatile s16 vs16;
typedef volatile u16 vu16;
typedef volatile s32 vs32;
typedef volatile u32 vu32;
typedef volatile s64 vs64;
typedef volatile u64 vu64;

typedef float f32;
typedef double f64;

typedef volatile f32 vf32;
typedef volatile f64 vf64;

typedef unsigned int uint;

typedef char *Ptr;

typedef int BOOL;

#define FALSE 0
#define TRUE 1

#define AT_ADDRESS(addr)
#define ATTRIBUTE_ALIGN(num) __attribute__((aligned(num)))

#ifndef INT_MAX
#define INT_MAX 2147483647
#endif

#ifndef NULL
#define NULL 0
#endif

#endif
