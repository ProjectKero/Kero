#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/CalcProjectileRange.h"
#include "game/IndexedElementArray.h"
#include "game/MTRandomFloat.h"
#include "game/MotionSweep.h"
#include "game/RotatePoint.h"
#include "game/StartRandomLob.h"
#include "game/CollectSweepHits.h"
#include "game/SimulateProjectileLanding.h"

extern const f32 lbl_8029CBAC; /* pi */
extern const f32 lbl_8029CBB0; /* 45.0f */
extern const f32 lbl_8029CBB4; /* 180.0f */
extern const f32 lbl_8029CBB8; /* 70 degrees, in radians */
extern const f32 lbl_8029CBBC; /* 10 degrees, in radians */

/**
 * @note Address: 0x80021FE8
 * @note Size: 0x120
 * @note Match: 100% (fuzzy)
 *
 * Starts a random lob for `actor`: `sweep` becomes the record at
 * extraData+0x110, extraData+0x44/+0x45 are cleared and the actor's position
 * is kept at +0xEC. The sweep's direction (`anchor`) is turned about the Y
 * axis by up to 22.5 degrees either way into extraData+0xF8, its angle is
 * set to a random one between 70 and 80 degrees down and its speed follows
 * from a random range of 1.5 to 2.5 through CalcProjectileSpeed (divisor
 * extraData+0x18). Then, as in ResetWalkerForLaunch, the path array is created on
 * first use, SimulateProjectileLanding and CollectSweepHits collect the contacts and +0x7E is
 * cleared. Real struct names past the offsets used here are unconfirmed -
 * kept as raw offset casts like game/ResetWalkerForLaunch.c.
 */
void StartRandomLob(Actor *actor, MotionSweep *sweep) {
    u8 *extra = (u8 *) actor->extraData;
    AlignedMtx44 rot;
    f32 turn;

    extra[0x44] = 0;
    extra[0x45] = 0;
    *(MotionSweep **) (extra + 0x110) = sweep;
    *(Vec *) (extra + 0xEC) = actor->pos;
    turn = lbl_8029CBB0 * (MTRandomFloat() - lbl_8029CAE8);
    RotYToMtx44(rot.m, lbl_8029CBAC * turn / lbl_8029CBB4);
    RotatePoint(extra + 0xF8, &sweep->anchor, rot.m);
    sweep->angle = -(lbl_8029CBBC * MTRandomFloat() + lbl_8029CBB8);
    sweep->speed = CalcProjectileSpeed(kProbeForwardScale + MTRandomFloat(), sweep->angle, *(f32 *) (extra + 0x18));
    if (sweep->path == NULL) {
        sweep->path = CreateIndexedElementArray(0xC, 0x100, 0x40);
    }
    if (SimulateProjectileLanding(sweep, &sweep->landing, 0) != 0) {
        CollectSweepHits(sweep);
    }
    sweep->unk7E = 0;
}
