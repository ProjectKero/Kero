#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/fn_800065CC.h"

extern f32 lbl_8029CFB4;

/**
 * @note Address: 0x80026590
 * @note Size: 0x48
 * @note Match: 85.56%
 *
 * Entry 476 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: `record`/`stack` are unused; builds a Vec3
 * from g_levelData's own +0x2DC/+0x2E0/+0x2E4 fields (with +0x2E0
 * offset by a constant) and forwards it to fn_800065CC (not
 * independently landed). NonMatching: 4-byte instruction-scheduling
 * residual only (the constant's lfs lands one instruction later than
 * retail); values/logic verified correct. 2026-09-04: tried a named
 * `offset` temp for `lbl_8029CFB4` and reordering vec[0]/vec[1] fill
 * order (regressed) with no improvement; ran the permuter (isolated
 * single-function base.c, base score 60) across 3 sessions now - an
 * initial ~5200 iterations, then a 2026-09-06 re-run of 31,000+
 * iterations specifically testing whether this was a false-negative
 * short run like 2 other files that session - still zero improvement
 * at any point. A genuine, thoroughly-confirmed MWCC -O4 scheduling
 * choice not reachable from source.
 */
void OpForwardVec3FromLevelData(ActorEventRecord *record, void *stack) {
    f32 vec[3];

    vec[0] = *(f32 *) ((u8 *) g_levelData + 0x2DC);
    vec[1] = *(f32 *) ((u8 *) g_levelData + 0x2E0) - lbl_8029CFB4;
    vec[2] = *(f32 *) ((u8 *) g_levelData + 0x2E4);
    fn_800065CC(vec);
}
