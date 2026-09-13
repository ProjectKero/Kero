#ifndef _GAME_SETSCREENFADEOVERLAYEASINGTYPE
#define _GAME_SETSCREENFADEOVERLAYEASINGTYPE

#include <dolphin/types.h>
#include "game/ScreenFadeOverlay.h"

/* Always called with the shared g_screenFadeOverlay global - safe to type
 * `overlay` as ScreenFadeOverlay*. */
void SetScreenFadeOverlayEasingType(ScreenFadeOverlay *overlay, s32 easingType);

#endif
