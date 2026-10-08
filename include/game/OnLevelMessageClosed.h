#ifndef _GAME_ONLEVELMESSAGECLOSED
#define _GAME_ONLEVELMESSAGECLOSED

#include <dolphin/types.h>

/* Real signature confirmed via ground-truth disasm at its own caller
 * (game/LevelStateUpdate.c) - the caller sets up r3=0 before this
 * exact `bl`, matching retail's real bytes, so this no-op stub really
 * does take an s32 argument (see game/ForwardToGetSoundModeByte.c's
 * own doc comment). This header itself is currently unused - every real
 * caller declares its own matching local extern instead. */
void OnLevelMessageClosed(s32 arg0);

#endif
