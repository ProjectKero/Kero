#ifndef DOLPHIN_OS_OSLINKSYMBOLS_H
#define DOLPHIN_OS_OSLINKSYMBOLS_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Symbols defined by the linker script.
extern u8 _stack_addr[];
extern u8 _stack_end[];
extern u8 __ArenaLo[];
extern u8 __ArenaHi[];

#ifdef __cplusplus
}
#endif

#endif
