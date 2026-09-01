#ifndef _DOLPHIN_AI
#define _DOLPHIN_AI

#include <dolphin/types.h>

u32 AIGetStreamSampleRate(void);
void AISetStreamVolLeft(u8 volume);
u8 AIGetStreamVolLeft(void);
void AISetStreamVolRight(u8 volume);
u8 AIGetStreamVolRight(void);
void AISetStreamPlayState(u32 playState);

#endif
