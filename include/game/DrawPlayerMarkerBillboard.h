#ifndef _GAME_DRAWPLAYERMARKERBILLBOARD
#define _GAME_DRAWPLAYERMARKERBILLBOARD

#include <dolphin/types.h>

/* Real signature is 3 args, NOT the 2-arg (ctx, index) guess
 * game/LevelStateUpdate.c's own call site previously used - confirmed via
 * direct ground-truth disasm of that real call site
 * (build/GKREB2/asm/game/LevelStateUpdate.s, 0x8000CA1C-0x8000CA24): `r4`
 * (actorObj) is NEVER reloaded before the `bl`, it's the SAME register
 * still holding `player->field0x24` from the visibility-flag check 3
 * instructions earlier - a real "value already in the right register"
 * compiler optimization, not a 2-arg call. See game/DrawPlayerMarkerBillboard.c's own
 * top comment for the full body writeup. */
void DrawPlayerMarkerBillboard(void *ctx, void *actorObj, s32 playerIndex);

#endif
