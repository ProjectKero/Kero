#ifndef _GAME_APPENDACTOREXTRADATAFIELDS
#define _GAME_APPENDACTOREXTRADATAFIELDS

#include <dolphin/types.h>
#include "game/Actor.h"

void AppendActorExtraDataIntArray0x22C(Actor *actor, s32 value);
void MaybeSetAndAppendActorExtraDataByte0x25And0x28(Actor *actor, s32 value);

#endif
