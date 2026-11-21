#include "musyx/hardware.h"

#ifdef KERO_PORT_WII
#include <malloc.h>

/* On the Wii the game's heap is in MEM2, but the sound microcode only
 * reaches MEM1, so the sound system's memory comes from the C heap there. */
void* salMalloc(size_t len) { return memalign(32, len); }

void salFree(void* addr) { free(addr); }
#else
void* salMalloc(size_t len) { return salHooks.malloc(len); }

#if MUSY_VERSION >= MUSY_VERSION_CHECK(2, 0, 2)
void* salMallocPhysical(size_t len) { return salHooks.mallocPhysical(len); }
#endif

void salFree(void* addr) { salHooks.free(addr); }
#endif
