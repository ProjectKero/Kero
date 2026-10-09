#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include <dolphin/types.h>
#include "game/DrawShopGlowPanelsAndReadouts.h"
#include "game/ShopGridBadgeDraw.h"
#include "game/ShopMenuGrid.h"

void UpdateShopState(s32 elapsedFrames);

/* Real signature confirmed from its own body (game/ShopMenuGrid.c) AND
 * independently from its one real caller, UpdateShopState
 * (game/ShopStateUpdate.c): `UpdateShopMenuGrid(g_shopState, arg)`,
 * where `arg` is UpdateShopState's own incoming parameter forwarded
 * unchanged (per-active-controller count). */
void UpdateShopMenuGrid(struct ShopState *shop, s32 frames);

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

/* The Shop screen's (game state 5) third per-frame draw helper - called
 * from UpdateShopState (game/ShopStateUpdate.c) as
 * `DrawShopGridBadges(ctx)` right after DrawShopGlowPanelsAndReadouts (game/
 * DrawShopGlowPanelsAndReadouts.c), `ctx` being the same shop state block (g_shopState)
 * used throughout this subsystem. See game/ShopGridBadgeDraw.c's own top
 * comment for the full writeup. */
void DrawShopGridBadges(struct ShopState *ctx);

void ExitShopState(void);
void InitShopState(void);

#endif
