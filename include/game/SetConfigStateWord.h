#ifndef _GAME_SETCONFIGSTATEWORD
#define _GAME_SETCONFIGSTATEWORD

#include <dolphin/types.h>

s32 MaybeGetConfigStateWord(void);
void MaybeResetConfigStateByte(void);

void MaybeSetConfigStateWord(s32 unused, s32 value);

#endif
