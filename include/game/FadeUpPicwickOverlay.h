#ifndef _GAME_FADEUPPICWICKOVERLAY
#define _GAME_FADEUPPICWICKOVERLAY

#include <dolphin/types.h>

/* Real 2-arg signature (a 2nd m2c-inferred pointer arg was a spurious
 * argument-count bug, fixed by hand - see game/PicwickState.c's own
 * comment on its real caller). See src/game/FadeUpPicwickOverlay.c for the full
 * writeup. */
void FadeUpPicwickOverlay(void *dst, f32 value);

/* The "fade DOWN" mirror of FadeUpPicwickOverlay above, address-contiguous and
 * defined in the same file - see src/game/FadeUpPicwickOverlay.c's own comment on
 * FadeDownPicwickOverlay for the full writeup. */
void FadeDownPicwickOverlay(void *dst, f32 value);

#endif
