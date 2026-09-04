#ifndef GAME_SHOPGRIDBADGEDRAW_H
#define GAME_SHOPGRIDBADGEDRAW_H

#include <dolphin/types.h>

/* The Shop screen's (game state 5) third per-frame draw helper - called
 * from MaybeUpdateShopState (game/ShopStateUpdate.c) as
 * `MaybeDrawShopGridBadges(ctx)` right after fn_80065680 (game/
 * fn_80065680.c), `ctx` being the same shop state block (lbl_8029C0D0)
 * used throughout this subsystem. See game/ShopGridBadgeDraw.c's own top
 * comment for the full writeup. */
void MaybeDrawShopGridBadges(void *ctx);

#endif
