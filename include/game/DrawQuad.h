#ifndef GAME_DRAWQUAD_H
#define GAME_DRAWQUAD_H

#include <dolphin/types.h>

/* TexturedRect is redefined identically (x0,y0,x1,y1,u0,v0,u1,v1, all s16)
 * in each including .c file; forward-declared here so this header doesn't
 * need to pick one definition to own. */
struct TexturedRect;

void DrawQuad(struct TexturedRect *rect, s16 depth);

#endif
