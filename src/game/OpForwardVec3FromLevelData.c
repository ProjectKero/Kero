#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <game/GameState.h>
#include "game/fn_800065CC.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80026590
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Entry 476 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record`/`stack` are
 * unused; builds a Vec3 from g_levelData's own +0x2DC/+0x2E0/+0x2E4
 * fields (with +0x2E0 offset by a constant) and forwards it to
 * fn_800065CC.
 */
void OpForwardVec3FromLevelData(ActorEventRecord *record, void *stack) {
    f32 vec[3];

    vec[0] = *(f32 *) ((u8 *) g_levelData + 0x2DC);
    vec[1] = *(f32 *) ((u8 *) g_levelData + 0x2E0) - lbl_8029CFB4;
    vec[2] = *(f32 *) ((u8 *) g_levelData + 0x2E4);
    fn_800065CC(vec);
}
