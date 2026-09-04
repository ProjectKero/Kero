#ifndef GAME_FN_80065680_H
#define GAME_FN_80065680_H

#include <dolphin/types.h>

/*
 * The Shop screen's (game state 5) second per-frame draw helper, called
 * from MaybeUpdateShopState (game/ShopStateUpdate.c) as `fn_80065680(ctx)`
 * where `ctx` is the SAME shop state block (lbl_8029C0D0) that function
 * and game/ShopMenuGrid.c's MaybeUpdateShopMenuGrid both already use - see
 * game/fn_80065680.c's own top comment for the full structural writeup
 * (background pattern + 2 highlight-glow panels + 2 numeric HUD
 * readouts). Left as `fn_80065680` rather than a real name: the function
 * bundles several distinct-looking UI pieces and no single confident name
 * covers all of them - see that file's own comment for what IS confirmed
 * of each piece.
 */
void fn_80065680(void *ctx);

#endif
