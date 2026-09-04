#ifndef _GAME_CHECKANDSETACTOREXTRADATAFIELDS0X1C0X1E0X1F
#define _GAME_CHECKANDSETACTOREXTRADATAFIELDS0X1C0X1E0X1F

#include <dolphin/types.h>

void MaybeResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(void *actor);

void MaybeSetActorExtraDataShortField0x1C(void *actor, s16 value);

#endif
