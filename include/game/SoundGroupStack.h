#ifndef _GAME_SOUNDGROUPSTACK
#define _GAME_SOUNDGROUPSTACK

#include <dolphin/types.h>

/* The stack of MusyX sound groups pushed for loaded ambient tracks. */
s32 GetTopSoundGroup(void);
/* Pops the top group (callers pass its id, which the pop doesn't need). */
void PopSoundGroup(s32 groupId);
/* Pushes an ambient track's loaded sound data; returns its stack index. */
s32 PushSoundGroup(s32 trackId, void *data);

#endif
