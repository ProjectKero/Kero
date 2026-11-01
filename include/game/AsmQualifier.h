#ifndef GAME_ASMQUALIFIER_H
#define GAME_ASMQUALIFIER_H

/* ASM marks a function written in inline assembly; it is empty when the file is built by a
 * compiler other than Metrowerks'. */
#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#endif
