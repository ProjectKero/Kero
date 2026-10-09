#ifndef GAME_SOUNDGROUPSTACK_H
#define GAME_SOUNDGROUPSTACK_H

#include <dolphin/types.h>

/* The sound group stack as SoundSystem.c's callers see it: they pass
 * PushSoundGroup the full track id word, while the definition takes a u16
 * (retail masks it on entry), so SoundSystem.c does not include this. */

s32 GetTopSoundGroup(void);
/* Pops the top group (callers pass its id, which the pop doesn't need). */
void PopSoundGroup(s32 groupId);
/* Pushes an ambient track's loaded sound data; returns its stack index. */
s32 PushSoundGroup(s32 trackId, void *data);

#endif
