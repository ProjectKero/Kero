#ifndef _GAME_FN_80137D7C
#define _GAME_FN_80137D7C

#include <dolphin/types.h>

/* Real definition: game/sweep/sweep_80137D7C.c (arg0[3]=arg1, arg0[4]=arg2,
 * arg0[5]=arg3 - stores a glyph-table pointer plus 2 unconfirmed fields
 * into a FontAtlasContext, see game/MaybeInitTextStringData.c's own call
 * sites). Kept the sweep file's original s32* signature to avoid
 * regressing its already-TRUE-100%-confirmed byte match. */
void fn_80137D7C(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);

#endif
