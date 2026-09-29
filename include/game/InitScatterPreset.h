#ifndef GAME_INITSCATTERPRESET_H
#define GAME_INITSCATTERPRESET_H

#include <dolphin/types.h>

/* An effect preset initializer (see InitRandomHeadingPreset): fills `record`
 * with fixed values, random spin and a random scatter that moves its
 * position fields, then has the owner's effect add it. `owner` points at
 * the pointer to the effect. */
void InitScatterPreset(void **owner, f32 *record);
void InitScatterPresetCopy(void **owner, f32 *record);

#endif
