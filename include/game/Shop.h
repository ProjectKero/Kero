#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include <dolphin/types.h>
#include "game/ShopMenuGrid.h"

void UpdateShopState(s32 elapsedFrames);

/* Called only by UpdateShopState as `UpdateShopMenuGrid(g_shopState, arg)`,
 * where `arg` is UpdateShopState's own parameter forwarded unchanged. */
void UpdateShopMenuGrid(struct ShopState *state, s32 catchUpFrames);

/*
 * The Shop screen's (GAME_STATE_SHOP) second per-frame draw helper, called
 * from UpdateShopState with the shop state block (g_shopState): draws the
 * background pattern, 2 highlight-glow panels and 2 numeric HUD readouts
 * (see the function's own comment).
 */
void DrawShopGlowPanelsAndReadouts(struct ShopState *ctx);

/* The Shop screen's (GAME_STATE_SHOP) third per-frame draw helper - called
 * from UpdateShopState right after DrawShopGlowPanelsAndReadouts, with the
 * same shop state block (g_shopState). See the function's own comment. */
void DrawShopGridBadges(struct ShopState *ctx);

void ExitShopState(void);
void InitShopState(void);

#endif
