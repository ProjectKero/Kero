#ifndef GAME_FORWARDTOGETSOUNDMODEBYTE_H
#define GAME_FORWARDTOGETSOUNDMODEBYTE_H

#include <dolphin/types.h>

/* GetAppliedSoundMode through a forwarder. */
s32 GetSoundMode(void);

/* A no-op hook LevelStateUpdate calls with 0 (see game/GetSoundMode.c's own
 * doc comment). */
void OnLevelMessageClosed(s32 message);

#endif
