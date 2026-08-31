#ifndef _DOLPHIN_OS_OSARENA
#define _DOLPHIN_OS_OSARENA

void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaHi(void* hi);
void OSSetArenaLo(void* lo);
void* OSAllocFromArenaLo(u32 size, s32 alignment);

#endif
