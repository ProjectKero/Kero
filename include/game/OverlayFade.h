#ifndef _GAME_OVERLAYFADE
#define _GAME_OVERLAYFADE

#include <dolphin/types.h>

/* A menu highlight or panel that fades between 0 and 1, with the level
 * kept beside it as a 0-255 alpha for drawing. Used by the Picwick screen,
 * the VS arena setup and the hole preview. */
typedef struct OverlayFade {
    f32 level;    /* 0x00 */
    u8 alpha;     /* 0x04: 255 * level */
    u8 pad05[3];
} OverlayFade;

void FadeDownOverlay(OverlayFade *fade, f32 step);
void FadeUpOverlay(OverlayFade *fade, f32 step);

#endif
