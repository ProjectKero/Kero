#ifndef _GAME_INVOKEMARKERCALLBACKE
#define _GAME_INVOKEMARKERCALLBACKE

#include <dolphin/types.h>

/* Real canonical return type is s32, not void: PlaySfx is a genuine
 * tail call to ForwardToSndFXStartEx (itself s32-returning) - see
 * game/InvokeMarkerCallbackE.c's own doc comment. */
s32 PlaySfx(s32 sfxId);

#endif
