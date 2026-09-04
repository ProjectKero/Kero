#ifndef _GAME_SETCURRENTACTORCONTEXT
#define _GAME_SETCURRENTACTORCONTEXT

#include <dolphin/types.h>

void MaybeSetCurrentActorContext(void *actor);
void MaybeSetCurrentActorExtraDataField0x1CAndFlag0x26(void *dest, s16 value);
void MaybeSetCurrentActorExtraDataShortField0x1C(s16 value);

#endif
