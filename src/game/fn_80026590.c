#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>

extern void fn_800065CC(void *vec);
extern f32 lbl_8029CFB4;

/**
 * @note Address: 0x80026590
 * @note Size: 0x48
 *
 * Entry 476 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: `record`/`list` are unused; builds a Vec3
 * from g_levelData's own +0x2DC/+0x2E0/+0x2E4 fields (with +0x2E0
 * offset by a constant) and forwards it to fn_800065CC (not
 * independently landed). NonMatching: 4-byte instruction-scheduling
 * residual only (the constant's lfs lands one instruction later than
 * retail); values/logic verified correct.
 */
void fn_80026590(ActorEventRecord *record, void *list) {
    f32 vec[3];

    vec[0] = *(f32 *) ((u8 *) g_levelData + 0x2DC);
    vec[1] = *(f32 *) ((u8 *) g_levelData + 0x2E0) - lbl_8029CFB4;
    vec[2] = *(f32 *) ((u8 *) g_levelData + 0x2E4);
    fn_800065CC(vec);
}
