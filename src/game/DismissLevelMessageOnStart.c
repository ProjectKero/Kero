#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "main.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/FadeColors.h"
#include "game/GetLanguage.h"
#include "game/ForwardVoidCallToGetDebugStateFlagByte.h"
#include "game/DismissLevelMessageOnStart.h"

/**
 * @note Address: 0x8000623C
 * @note Size: 0xA0
 *
 * If the level message hasn't been shown yet (`ctx[0x8619]` clear) and
 * START was just pressed, clears the message-pending flag `ctx[0x8618]` and
 * fades g_screenFadeOverlay with Champion mode's fade colors
 * (`lbl_80164850` -> `lbl_80164860`, kind 2, easing type 2).
 *
 * NonMatching: retail leaves the early return through a separate `b`.
 */
void DismissLevelMessageOnStart(void *ctx_, PadSlot *activePad) {
    extern const f32 lbl_8029C8C0;
    extern const f32 lbl_8029C8C4;

    u8 *ctx = (u8 *) ctx_;

    GetLanguage();

    if ((s32) ctx[0x8619] != 0) {
        return;
    }
    if (activePad->trg & PAD_BUTTON_START) {
        ctx[0x8618] = 0;
        Nop_800CD024(0);
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860, lbl_8029C8C0, lbl_8029C8C4);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
    }
}

/**
 * @note Address: 0x800062DC
 * @note Size: 0x84
 *
 * Whether this frame's per-substate dispatch should wait on the level
 * message: returns 0 (run the dispatch) if the active player (`ctx[0xE]`)
 * has no pad slot, if that pad holds the reset combo START+X+B (which also
 * sets g_resetButtonPressed), or if the substate `ctx[0]` is one of the
 * terminal states 5, 7, 8, 9 or 0xA; otherwise returns the message-pending
 * byte `ctx[0x8618]`. game/LevelStateUpdate.c has the same checks inlined
 * rather than calling this.
 *
 * NonMatching: retail forms the player record's address before loading
 * padSlotIndex (ours indexes with lbzx), and tests the terminal states one
 * at a time where MWCC merges 9 and 0xA into a range check.
 */
s32 fn_800062DC(void *ctx_, PadSlot *pad, f32 dt) {
    u8 *ctx = (u8 *) ctx_;
    PlayerRecord *player = (PlayerRecord *) (ctx + ctx[0xE] * 0xA0);
    s8 activeSlot = player->padSlotIndex;
    u8 state;

    if (activeSlot == -1) {
        return 0;
    }
    if ((pad->held & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
            == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
        g_resetButtonPressed = TRUE;
        return 0;
    }
    state = ctx[0];
    if (state == 9 || state == 0xA || state == 5 || state == 7 || state == 8) {
        return 0;
    }
    return ctx[0x8618];
}
