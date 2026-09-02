#include <dolphin/types.h>

extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;

/**
 * @note Address: 0x8002A718
 * @note Size: 0x18
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - retail and this compile swap which register holds
 * g_gameStateFlags vs the index constant (r3 vs r0), a register
 * tie-break recurring identically across all 6 RequestXxxTransition
 * siblings, not chased.
 * Requests a transition to game state 15 ("bocap" feature, per
 * [[kero_mainloop_exoskeleton]] memory) by setting g_nextGameStateIndex
 * and MainLoop's own pending-transition bit (g_gameStateFlags |=
 * 0x1000). Byte-identical shape to the other RequestXxxTransition
 * siblings at different target indices (see game/RequestVsSetupTransition.c
 * and friends).
 */
void MaybeRequestBocapTransition(void) {
    g_nextGameStateIndex = 0xF;
    g_gameStateFlags |= 0x1000;
}
