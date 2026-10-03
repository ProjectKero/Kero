#ifndef _GAME_SHOPMENUGRID
#define _GAME_SHOPMENUGRID

#include <dolphin/types.h>

struct ShopState;

/* Real signature confirmed from its own body (game/ShopMenuGrid.c) AND
 * independently from its one real caller, UpdateShopState
 * (game/ShopStateUpdate.c): `UpdateShopMenuGrid(g_shopState, arg)`,
 * where `arg` is UpdateShopState's own incoming parameter forwarded
 * unchanged (per-active-controller count). */
void UpdateShopMenuGrid(struct ShopState *shop, s32 frames);

/* `ctx->0`'s real 9-state jump-table-dispatched shop-panel animation mode
 * (jumptable_UpdateShopMenuGrid) - see game/ShopMenuGrid.c's own top comment for the
 * full disasm-confirmed field-level writeup of every case. Only 2 of the 9
 * states have a confidently nameable real-world role (a plain input-driven
 * idle gate, and a state this file's own comment already independently
 * established as a real camera-pan animation); the other 7 are real,
 * distinct, disasm-confirmed steps of one continuous post-purchase
 * open/close animation ring (SHOP_GRID_MODE_IDLE -(buy)-> UNKNOWN_2 ->
 * UNKNOWN_3 -> UNKNOWN_4 -> UNKNOWN_5 -> CAMERA_PAN -> UNKNOWN_7 ->
 * UNKNOWN_8 -> UNKNOWN_1 -> IDLE), each with its own confirmed field
 * mutations/thresholds/sounds (see the switch's own per-case comments) but
 * without an independently confirmed semantic label - named UNKNOWN_N per
 * this project's BootStage precedent (include/game/GameBoot.h) rather than
 * guessed, matching this project's standing rule against inventing
 * plausible-sounding but unverified names. Storage stays plain `u8`
 * (ctx->0's real memory layout, per this project's FrontEndPhase.h precedent:
 * an enum like this is for naming compared/switched literal values, not
 * for retyping the storage itself). */
typedef enum ShopMenuGridMode {
    SHOP_GRID_MODE_IDLE = 0,      /* awaiting input: PAD_BUTTON_B->GAME_STATE_WORLD_HUB, X->GAME_STATE_PICWICK, A->buy the selected item (-> UNKNOWN_2), else d-pad/stick moves the grid cursor */
    SHOP_GRID_MODE_UNKNOWN_1 = 1, /* real purpose not confirmed - reconciles ctx->4 against g_currentSaveSlot->0x70 (the real money/points total), ticking down with a sound cue (0x42) each frame it's still short; returns to IDLE once caught up */
    SHOP_GRID_MODE_UNKNOWN_2 = 2, /* real purpose not confirmed - closes the purchased-item highlight, then eases the shared per-tab camera-target anchor (g_shopTabCameraTargets[tab]+0x3C) toward the item; on arrival seeds display fields 0x2F0-0x314/0xAC/0xB4/0xB0 and the item-id cache (ctx->0xA5), advances to UNKNOWN_3 */
    SHOP_GRID_MODE_UNKNOWN_3 = 3, /* real purpose not confirmed - continues easing the camera-target anchor; plays sound 0x46 on arrival, advances to UNKNOWN_4 */
    SHOP_GRID_MODE_UNKNOWN_4 = 4, /* real purpose not confirmed - eases ctx->0xA8 (wraps mod a cap)/ctx->0xAC toward a 2nd cap, advances to UNKNOWN_5 */
    SHOP_GRID_MODE_UNKNOWN_5 = 5, /* real purpose not confirmed - eases ctx->0xB0/0xB4/0xAC/0xA8 toward a resting state, advances to CAMERA_PAN */
    SHOP_GRID_MODE_CAMERA_PAN = 6, /* builds/applies a rotation matrix (Mtx33ToMtx44Alt/BuildRotationMatrices/Mtx44ToMtx33) - a real camera-pan animation, already established in this file's own top comment; resets to identity and advances to UNKNOWN_7 on completion */
    SHOP_GRID_MODE_UNKNOWN_7 = 7, /* real purpose not confirmed - updates per-tab purchase/badge counters (ctx->0x8/0xB/0x10/... from g_currentSaveSlot) and a 3-category completion check (GetItemPurchaseCount(slot,i)>=0x63 for i=0..2), advances to UNKNOWN_8 */
    SHOP_GRID_MODE_UNKNOWN_8 = 8  /* real purpose not confirmed - blends final display-position fields (0x2F0-0x2FC) via factor ctx->0x310, then on completion seeds the next item-info record's own threshold fields and returns to UNKNOWN_1 */
} ShopMenuGridMode;

#endif
