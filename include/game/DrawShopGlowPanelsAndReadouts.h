#ifndef GAME_DRAWSHOPGLOWPANELSANDREADOUTS_H
#define GAME_DRAWSHOPGLOWPANELSANDREADOUTS_H

#include <dolphin/types.h>

struct ShopState;

/*
 * The Shop screen's (game state 5) second per-frame draw helper, called
 * from UpdateShopState (game/ShopStateUpdate.c) as `DrawShopGlowPanelsAndReadouts(ctx)`
 * where `ctx` is the SAME shop state block (g_shopState) that function
 * and game/ShopMenuGrid.c's UpdateShopMenuGrid both already use - see
 * game/DrawShopGlowPanelsAndReadouts.c's own top comment for the full structural writeup
 * (background pattern + 2 highlight-glow panels + 2 numeric HUD
 * readouts). Left as `DrawShopGlowPanelsAndReadouts` rather than a real name: the function
 * bundles several distinct-looking UI pieces and no single confident name
 * covers all of them - see that file's own comment for what IS confirmed
 * of each piece.
 */
void DrawShopGlowPanelsAndReadouts(struct ShopState *ctx);

#endif
