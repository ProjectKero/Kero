#ifndef _GAME_SOUNDLISTENER
#define _GAME_SOUNDLISTENER

#include <dolphin/types.h>
#include <dolphin/mtx.h>

void RemoveSoundListener(void);
void UpdateSoundListener(void *owner, Vec *pos, Vec *heading, Vec *up, f32 dt);

#endif
