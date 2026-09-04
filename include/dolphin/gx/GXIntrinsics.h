#ifndef _DOLPHIN_GX_GXINTRINSICS
#define _DOLPHIN_GX_GXINTRINSICS

/* MWCC register-level intrinsic mapping directly to the PPC `rlwimi`
 * instruction (declared exactly as tww's global.h does - a plain extern
 * with this exact name is what makes MWCC recognize it as a builtin).
 * Confirmed needed: a hand-rolled mask-and-or macro (tried first)
 * compiled to a DIFFERENT-but-equivalent instruction sequence
 * (clrlwi/oris/etc) instead of the real rlwimi diff showed, even though
 * that same idiom works for GXMisc.c's simpler single-field cases - this
 * macro's more generic runtime-computed-looking mask expression didn't
 * fold the same way. Not a real function - has no definition anywhere in
 * this project. GX_SET_REG (dolphin/gx/GXFifo.h) expands through this. */
extern int __rlwimi(int, int, int, int, int);

#endif
