#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/FlagParentGroup.h"
#include "game/DolphinRuntimeState.h"
#include "game/LevelTransitionParams.h"
#include "game/MTRandomFloat.h"
#include "game/SharedConstants.h"
#include "game/InstallChannel6ScrollMtx.h"
#include "game/TurnSlot7ToRandomHeading.h"

/**
 * @note Address: 0x80007C20
 * @note Size: 0x130
 * @note Match: 100.00% (fuzzy)
 *
 * Turns the level's slot-7 render slot to a random heading: a turn about Y
 * of up to half a circle either way (pi * (2 * random - 1)). The third row
 * of that turn is kept in `ctx` (+0x2E8) and the slot gets all three rows as
 * its basis, is flagged (0x20000040), re-checked and given InstallChannel6ScrollMtx as its
 * callback. `ctx`+0x2F4 becomes 1.0 when the level flags say so (bit 0 of
 * the transition flags, or +0x85F1 being 1), otherwise a random 0 to 2.5.
 * `a`, `flags` and `actorObj` are dead.
 */
void TurnSlot7ToRandomHeading(void *ctx, s32 a, s32 flags, void *actorObj) {
    u8 *level = ctx;
    AlignedMtx44 turn;
    Actor *slot;

    RotYToMtx44(turn.m, lbl_8029C908 * (lbl_8029C900 * MTRandomFloat() - lbl_8029C8DC));
    *(f32 *) (level + 0x2E8) = turn.m[2][0];
    *(f32 *) (level + 0x2EC) = turn.m[2][1];
    *(f32 *) (level + 0x2F0) = turn.m[2][2];
    if ((g_levelTransitionParams.flags & 1) || level[0x85F1] == 1) {
        *(f32 *) (level + 0x2F4) = lbl_8029C8D8;
    } else {
        *(f32 *) (level + 0x2F4) = lbl_8029C90C * MTRandomFloat();
    }
    slot = g_actorTable[7];
    if (slot != NULL) {
        slot->flags |= 0x20000000 | 0x40;
        slot->rot[0].x = turn.m[0][0];
        slot->rot[0].y = turn.m[0][1];
        slot->rot[0].z = turn.m[0][2];
        slot->rot[1].x = turn.m[1][0];
        slot->rot[1].y = turn.m[1][1];
        slot->rot[1].z = turn.m[1][2];
        slot->rot[2].x = turn.m[2][0];
        slot->rot[2].y = turn.m[2][1];
        slot->rot[2].z = turn.m[2][2];
        FlagParentGroup(slot);
        slot->callback = (void *) InstallChannel6ScrollMtx;
    }
}
