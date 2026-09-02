#include <dolphin/types.h>

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;

/**
 * @note Address: 0x8002AE5C
 * @note Size: 0x18
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - retail and this compile swap which register holds
 * g_gameStateFlags vs the index constant (r3 vs r0), a register
 * tie-break recurring identically across all 6 RequestXxxTransition
 * siblings, not chased.
 * Requests a transition to game state 5 (item Shop, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * MaybeRequestBocapTransition (game/RequestBocapTransition.c).
 */
void MaybeRequestShopTransition(void) {
    g_nextGameStateIndex = 5;
    g_gameStateFlags |= 0x1000;
}
