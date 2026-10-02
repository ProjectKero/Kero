#ifndef GAME_SHOPGRIDBADGEDRAW_H
#define GAME_SHOPGRIDBADGEDRAW_H

#include <dolphin/types.h>

/* The Shop screen's (game state 5) third per-frame draw helper - called
 * from UpdateShopState (game/ShopStateUpdate.c) as
 * `DrawShopGridBadges(ctx)` right after DrawShopGlowPanelsAndReadouts (game/
 * DrawShopGlowPanelsAndReadouts.c), `ctx` being the same shop state block (lbl_8029C0D0)
 * used throughout this subsystem. See game/ShopGridBadgeDraw.c's own top
 * comment for the full writeup. */
void DrawShopGridBadges(void *ctx);

#endif
