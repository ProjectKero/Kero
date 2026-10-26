#ifndef _GAME_SHOPMENUGRID
#define _GAME_SHOPMENUGRID

#include <dolphin/types.h>

struct ShopState;

/* The shop panel's 9-state animation mode (`ctx->0`, a plain u8, switched on
 * in UpdateShopMenuGrid - see its comment for every case). IDLE waits for input and CAMERA_PAN is a camera-pan animation; the
 * other 7 are the steps of one post-purchase open/close animation ring
 * (SHOP_GRID_MODE_IDLE -(buy)-> UNKNOWN_2 -> UNKNOWN_3 -> UNKNOWN_4 ->
 * UNKNOWN_5 -> CAMERA_PAN -> UNKNOWN_7 -> UNKNOWN_8 -> UNKNOWN_1 -> IDLE),
 * whose roles are not known. */
typedef enum ShopMenuGridMode {
    SHOP_GRID_MODE_IDLE = 0,      /* awaiting input: PAD_BUTTON_B->GAME_STATE_WORLD_HUB, X->GAME_STATE_PICWICK, A->buy the selected item (-> UNKNOWN_2), else d-pad/stick moves the grid cursor */
    SHOP_GRID_MODE_UNKNOWN_1 = 1, /* purpose unknown -reconciles ctx->4 against g_currentSaveSlot->0x70 (the money/points total), ticking down with a sound cue (0x42) each frame it's still short; returns to IDLE once caught up */
    SHOP_GRID_MODE_UNKNOWN_2 = 2, /* purpose unknown -closes the purchased-item highlight, then eases the shared per-tab camera-target anchor (g_shopTabCameraTargets[tab]+0x3C) toward the item; on arrival seeds display fields 0x2F0-0x314/0xAC/0xB4/0xB0 and the item-id cache (ctx->0xA5), advances to UNKNOWN_3 */
    SHOP_GRID_MODE_UNKNOWN_3 = 3, /* purpose unknown -continues easing the camera-target anchor; plays sound 0x46 on arrival, advances to UNKNOWN_4 */
    SHOP_GRID_MODE_UNKNOWN_4 = 4, /* purpose unknown -eases ctx->0xA8 (wraps mod a cap)/ctx->0xAC toward a 2nd cap, advances to UNKNOWN_5 */
    SHOP_GRID_MODE_UNKNOWN_5 = 5, /* purpose unknown -eases ctx->0xB0/0xB4/0xAC/0xA8 toward a resting state, advances to CAMERA_PAN */
    SHOP_GRID_MODE_CAMERA_PAN = 6, /* builds/applies a rotation matrix (Mtx33ToMtx44Alt/BuildRotationMatrices/Mtx44ToMtx33) - a camera-pan animation; resets to identity and advances to UNKNOWN_7 on completion */
    SHOP_GRID_MODE_UNKNOWN_7 = 7, /* purpose unknown -updates per-tab purchase/badge counters (ctx->0x8/0xB/0x10/... from g_currentSaveSlot) and a 3-category completion check (GetItemPurchaseCount(slot,i)>=0x63 for i=0..2), advances to UNKNOWN_8 */
    SHOP_GRID_MODE_UNKNOWN_8 = 8  /* purpose unknown -blends final display-position fields (0x2F0-0x2FC) via factor ctx->0x310, then on completion seeds the next item-info record's own threshold fields and returns to UNKNOWN_1 */
} ShopMenuGridMode;

#endif
