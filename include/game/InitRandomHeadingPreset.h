#ifndef GAME_INITRANDOMHEADINGPRESET_H
#define GAME_INITRANDOMHEADINGPRESET_H

#include <dolphin/types.h>

/* Fills the effect preset record `record` (the same kind the fn_80088680
 * family fills) with its fixed values and a heading in a random direction
 * at +0x28 (cosine) and +0x30 (sine). */
void InitRandomHeadingPreset(void *owner, f32 *record);

#endif
