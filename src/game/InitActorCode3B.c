#include <dolphin/types.h>
#include "game/ActorCode.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildRotationMatrices.h"
#include "game/MtxRowConcat.h"
#include "game/RenderSlotFlags.h"
#include "game/RotatePoint.h"
#include "game/UnitAxes.h"
#include "game/InitActorCode3B.h"

extern const f32 lbl_8029E800; /* 0.0f */
extern const f32 lbl_8029E82C; /* pi */
extern const f32 lbl_8029E830; /* 180.0f */

/**
 * @note Address: 0x8008EA6C
 * @note Size: 0x108
 * @note Match: 99.0% (fuzzy)
 *
 * Gives `actor` extraData subtype 0x3B and the 0x20 flag, and fills its
 * extra data: `value` (+0x6C), zeroes (+0x68, +0x7C, +0x64), 7 at +0x65 and
 * the two angles in degrees (+0x84 `yaw`, +0x86 `pitch`, both s16). The
 * direction at +0x70 is the third world axis turned by the pitch about X
 * (negated) and then the yaw about Y. Returns `actor`. Real struct names
 * past the offsets used here are unconfirmed - kept as raw offset casts.
 */
Actor *InitActorCode3B(Actor *actor, f32 value, s16 yaw, s16 pitch) {
    Mtx44 yawMtx;
    Mtx44 pitchMtx;
    Mtx44 combined;
    u8 *extra;
    s16 storedPitch;
    s16 storedYaw;

    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_3B);
    extra = (u8 *) actor->extraData;
    actor->flags |= 0x20;
    *(f32 *) (extra + 0x6C) = value;
    *(f32 *) (extra + 0x68) = lbl_8029E800;
    *(f32 *) (extra + 0x68) = lbl_8029E800;
    extra[0x65] = 7;
    extra[0x64] = 0;
    *(f32 *) (extra + 0x7C) = lbl_8029E800;
    *(s16 *) (extra + 0x84) = yaw;
    *(s16 *) (extra + 0x86) = pitch;
    storedPitch = *(s16 *) (extra + 0x86);
    storedYaw = *(s16 *) (extra + 0x84);
    RotXToMtx44(pitchMtx, lbl_8029E82C * (f32) -storedPitch / lbl_8029E830);
    RotYToMtx44(yawMtx, lbl_8029E82C * (f32) storedYaw / lbl_8029E830);
    ConcatMtx44(combined, pitchMtx, yawMtx);
    RotatePoint(extra + 0x70, &g_unitAxes[2], combined);
    return actor;
}
