#ifndef _GAME_SHOPMENUGRID
#define _GAME_SHOPMENUGRID

#include <dolphin/types.h>

/* Real signature confirmed from its own body (game/ShopMenuGrid.c) AND
 * independently from its one real caller, MaybeUpdateShopState
 * (game/ShopStateUpdate.c): `MaybeUpdateShopMenuGrid(lbl_8029C0D0, arg)`,
 * where `arg` is MaybeUpdateShopState's own incoming parameter forwarded
 * unchanged (per-active-controller count). */
void MaybeUpdateShopMenuGrid(void *ctx, s32 playerCount);

#endif
