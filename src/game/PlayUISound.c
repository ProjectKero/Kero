#include <dolphin/types.h>

extern void fn_800CD3C8(s32 a, u8 b, u8 c);

/**
 * @note Address: 0x800CC5E0
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm. Same fn_800CD3C8 target and same
 * fixed (0x7F, 0x40) constants as fn_800CC594 (game/InvokeMarkerCallbackE.c),
 * just under its own real name - MaybePlayUISound's 1-arg `s32 soundId`
 * signature is already confirmed project-wide via its many callers
 * (game/MainMenuState.c, game/OptionsMenu.c, game/TitleScreenState.c,
 * game/MaybeForwardActorInitValue12.c, game/ActorEventHandlerCluster_80026F00.c's
 * fn_80026F34). fn_800CD3C8's
 * own first parameter must therefore be (at least) s32-wide, not u16 as
 * game/InvokeMarkerCallbackC.c's local extern guesses - no clrlwi/extsb
 * truncation happens here at the call site, unlike what a u16 parameter
 * would force when passed an s32 argument.
 */
void MaybePlayUISound(s32 soundId) {
    fn_800CD3C8(soundId, 0x7f, 0x40);
}
