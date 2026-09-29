#ifndef GAME_INITRANDOMHEADINGPRESETB_H
#define GAME_INITRANDOMHEADINGPRESETB_H

#include <dolphin/types.h>

/* InitRandomHeadingPreset's sibling with another set of fixed values; the
 * heading (+0x28, +0x30) is scaled by kPresetInitTwo here. */
void InitRandomHeadingPresetB(void *owner, f32 *record);

#endif
