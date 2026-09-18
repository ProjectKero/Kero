#include <dolphin/types.h>
#include "game/StoreIndexedRingEntryAndField.h"

extern f32 lbl_80263DB8[4]; /* real .bss object, size 0x10, real type confirmed via symbols.txt's own data:float detection - see game/DolphinRuntimeState.c's own declaration */

/**
 * @note Address: 0x80074164
 * @note Size: 0x24
 * @note Match: 74.44% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Stores `c`
 * into the shared lbl_80263DB8 float table at index `b`, and stores
 * `d+1` (truncated to a byte) into `a->0x74`'s own object at byte
 * offset `b+0x248`. Real object/field shapes otherwise unconfirmed -
 * part of a large batch-mined "forward 4 values to a 4-arg target"
 * opcode cluster (see this file's sole real caller, game/
 * ActorEventHandlerCluster_8002E934.c) whose targets are mostly not
 * independently landed/verified.
 *
 * NonMatching, real logic 100% confirmed. Real instruction TYPES match
 * retail exactly (lwz/lis/slwi/addi/addi/add/stfsx/stb, 9 total,
 * confirmed via direct objdump comparison) once the `obj+b` pointer
 * arithmetic is separately materialized (`slot` below) instead of
 * folded into one combined `obj+b+0x248` expression (which -O4
 * reassociates into an indexed `stbx`, same class as game/SetPositionVelocityRotateCallbackField.c's
 * documented case) - what remains is a pure register-allocation tie on
 * which physical register holds `obj+b` vs the float-table base. NOTE:
 * report.json's own fuzzy_match_percent for this exact tie is
 * COUNTERINTUITIVELY LOWER (74.4%) than the wrong-instruction-type
 * indexed-store version (83.3%) - trust the instruction-type comparison
 * here, not the raw percentage (see kero_register_tiebreak_playbook).
 */
void StoreIndexedRingEntryAndField(s32 a, s32 b, f32 c, s32 d) {
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);
    u8 value = (u8) (d + 1);
    u8 *slot = obj + b;

    lbl_80263DB8[b] = c;
    *(u8 *) (slot + 0x248) = value;
}
