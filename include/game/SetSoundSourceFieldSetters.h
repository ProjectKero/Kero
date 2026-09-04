#ifndef _GAME_SETSOUNDSOURCEFIELDSETTERS
#define _GAME_SETSOUNDSOURCEFIELDSETTERS

#include <dolphin/types.h>

void SetSoundSourceField0x10(s32 *handle, s32 value);
void SetSoundSourceField0x14(f32 *handle, f32 value);
void SetSoundSourceField0x18(f32 *handle, f32 value);
void SetSoundSourceField0x26(s8 *handle, s8 value);
void SetSoundSourceFontAtlasFields(void *handle, s32 fontId);

#endif
