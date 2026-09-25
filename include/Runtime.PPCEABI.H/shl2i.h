#ifndef _RUNTIME_PPCEABI_H_SHL2I
#define _RUNTIME_PPCEABI_H_SHL2I

#include <dolphin/types.h>

/* Compiler-synthesized 64-bit shift-left runtime helper (src/Runtime.PPCEABI.H/
 * runtime.c) - its own definition is declared `ASM void __shl2i(void)`
 * because it's a raw nofralloc asm function (no normal C prologue,
 * reads r3/r4/r5 and returns via r3:r4 directly per the real asm body)
 * - same class of cosmetic void/register mismatch as game/fabsf.c's
 * own `asm float fabsf(register float x)`. This is the real, ABI-
 * correct C-callable signature. */
u64 __shl2i(s32 hi, s32 lo, u16 shift);

#endif
