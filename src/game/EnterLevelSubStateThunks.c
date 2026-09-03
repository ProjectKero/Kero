#include <dolphin/types.h>

extern void SetLevelSubState(s32 newState);

/**
 * @note Address: 0x8002764C / 0x80027670
 * @note Size: 0x24 each
 *
 * A pair of void(void) forwarders each hardcoding one literal state into
 * the confirmed SetLevelSubState (game/SetLevelSubState.c, was
 * fn_800085AC) - transitions g_levelData's sub-state field to 4 or 6
 * respectively. Neither has a confirmed direct `bl` caller (both reached
 * only through data/indirect dispatch). Graduated out of the sweep pile
 * (was game/sweep/sweep_8002764C.c) once SetLevelSubState's real target
 * was identified via disasm; both still true 100% (raw_bytes_match
 * unaffected by the move/extern rename).
 */
void Thunk_8002764C(void) {
    SetLevelSubState(4);
}

void Thunk_80027670(void) {
    SetLevelSubState(6);
}
