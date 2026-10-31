#ifndef _GAME_SHOPMENUGRID
#define _GAME_SHOPMENUGRID

#include <dolphin/types.h>

struct ShopState;

/* The shop panel's 9-state animation mode (`ctx->0`, a plain u8, switched on
 * in UpdateShopMenuGrid - see its comment for every case). IDLE waits for input and the other 8 are the steps of one
 * post-purchase animation ring
 * (SHOP_GRID_MODE_IDLE -(buy)-> PURCHASE_START -> PLACE_ITEM -> SPIN -> SETTLE ->
 * CAMERA_PAN -> RESTOCK -> POPUP_SETTLE -> COUNT_MONEY -> IDLE). */
typedef enum ShopMenuGridMode {
    SHOP_GRID_MODE_IDLE = 0,      /* awaiting input: PAD_BUTTON_B->GAME_STATE_WORLD_HUB, X->GAME_STATE_PICWICK, A->buy the selected item (-> PURCHASE_START), else d-pad/stick moves the grid cursor */
    SHOP_GRID_MODE_COUNT_MONEY = 1, /* reconciles ctx->4 against g_currentSaveSlot->0x70 (the money/points total), ticking down with SFX_COIN each frame it's still short; returns to IDLE once caught up */
    SHOP_GRID_MODE_PURCHASE_START = 2, /* closes the purchased-item highlight, then eases the shared per-tab camera-target anchor (g_shopTabCameraTargets[tab]+0x3C) toward the item; on arrival seeds display fields 0x2F0-0x314/0xAC/0xB4/0xB0 and the item-id cache (ctx->0xA5), advances to PLACE_ITEM */
    SHOP_GRID_MODE_PLACE_ITEM = 3, /* continues easing the camera-target anchor; plays SFX_SHOP_ITEM_PLACED on arrival, advances to SPIN */
    SHOP_GRID_MODE_SPIN = 4, /* eases ctx->0xA8 (wraps mod a cap)/ctx->0xAC toward a 2nd cap, advances to SETTLE */
    SHOP_GRID_MODE_SETTLE = 5, /* eases ctx->0xB0/0xB4/0xAC/0xA8 toward a resting state, advances to CAMERA_PAN */
    SHOP_GRID_MODE_CAMERA_PAN = 6, /* builds/applies a rotation matrix (Mtx33ToMtx44Alt/BuildRotationMatrices/Mtx44ToMtx33) - a camera-pan animation; resets to identity and advances to RESTOCK on completion */
    SHOP_GRID_MODE_RESTOCK = 7, /* updates per-tab purchase/badge counters (ctx->0x8/0xB/0x10/... from g_currentSaveSlot) and a 3-category completion check (GetItemPurchaseCount(slot,i)>=0x63 for i=0..2), advances to POPUP_SETTLE */
    SHOP_GRID_MODE_POPUP_SETTLE = 8  /* blends final display-position fields (0x2F0-0x2FC) via factor ctx->0x310, then on completion seeds the next item-info record's own threshold fields and returns to COUNT_MONEY */
} ShopMenuGridMode;

#endif
