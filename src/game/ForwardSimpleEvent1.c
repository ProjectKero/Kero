#include <dolphin/types.h>
#include "game/fn_800A5F68.h"
#include "game/ForwardSimpleEvent1.h"


/**
 * @note Address: 0x800A5F44
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Forwards to fn_800A5F68, True 100% as real plain C.
 *
 * CORRECTED 2026-09-05 (user pushback after an earlier pass wrongly
 * declared this irreducible and fell back to hand-written asm): the
 * previous attempt was working from a stale `fn_800A5F68` prototype
 * (include/game/fn_800A5F68.h used to declare it as taking only 1
 * argument). Cross-referencing game/MaybeDrawPicwickFrogsTab.c's own
 * 2 direct callers of fn_800A5F68 (found independently this session,
 * disasm-confirmed `li r10, 0x41` before each `bl`) showed the real
 * signature is 8 args, with the 8th in r10. Once the header was fixed
 * to match, the obvious plain-C guess - this wrapper passing its own
 * `eventId` a second time as that 8th argument - compiles BYTE-FOR-BYTE
 * IDENTICAL to retail (verified via tools/elfutil.py rawdiff), including
 * the `mr r10, r3` that looked like inexplicable dead code from the
 * wrong signature: it's really just `eventId` still sitting in r3,
 * reused for the trailing duplicate argument. No asm needed.
 */
void MaybeForwardSimpleEvent1(s32 eventId, s32 x, s32 y, s32 z, s32 flag, void *data, u32 color) {
    fn_800A5F68(eventId, x, y, z, flag, data, color, eventId);
}
