#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8006E3AC.h"

extern u8 lbl_80263DA8[0x10]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 lbl_80263DA8[0x10]` - see game/fn_8006E288.c/fn_8006E1CC.c/fn_8006DEA4.c for the confirmed per-field usage. */

/**
 * @note Address: 0x8006E3AC
 * @note Size: 0x30
 *
 * Confirmed via ground-truth disasm. Zeroes all 0x10 real bytes of
 * lbl_80263DA8. Both known callers (game/LevelStateAttractMode.c, game/
 * LevelStateStrokePlay.c) call this at their own level-init time,
 * immediately alongside game/fn_80066F10.c's own sibling reset call.
 */
void fn_8006E3AC(void) {
    memset(lbl_80263DA8, 0, 0x10);
}
