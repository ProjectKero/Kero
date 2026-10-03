#ifndef GAME_PARTICLETEXCOORDS_H
#define GAME_PARTICLETEXCOORDS_H

#include <dolphin/types.h>

/* The particle quads' texture-coordinate tables: 8-byte rows (left and right
 * texture coordinates, then top and bottom), picked by a task's `vertexArray`. */
extern u8 g_ringUvRows[];

/* The row of g_ringUvRows each frame of a flipbook draw uses. */
extern u8 g_flipbookTexCoordIndex[8];

#endif
