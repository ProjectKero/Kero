#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AppendActorExtraDataFields.h"
#include "game/Actor.h"


typedef struct {
    s32 value;
} IntElem;

/**
 * @note Address: 0x80049D80
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Appends `value` to a u32 array at the actor's own extra-data buffer
 * +0x22C, indexed by the byte counter at +0x26, then increments that
 * counter.
 */
void AppendActorExtraDataIntArray0x22C(Actor *actor, s32 value) {
    u8 *extraData = actor->extraData;
    IntElem *arr = (IntElem *) (extraData + 0x22C);

    arr[extraData[0x26]++].value = value;
}

/**
 * @note Address: 0x80049DA0
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Writes `value` to the actor's own extra-data +0x25 byte, then also
 * appends it to a byte array at +0x28, indexed by the byte counter at
 * +0x27 (which is incremented afterward). Real extra-data struct/field
 * names unconfirmed.
 */
void SetAndAppendActorExtraDataByte0x25And0x28(Actor *actor, s32 value) {
    u8 *extraData = actor->extraData;
    u8 idx;

    extraData[0x25] = (u8) value;
    idx = extraData[0x27];
    extraData[0x27] = idx + 1;
    extraData[0x28 + idx] = (u8) value;
}

#include "game/fn_80049DC0.h"

/**
 * @note Address: 0x80049DC0
 * @note Size: 0x88
 * @note Match: 98.24% (fuzzy)
 *
 * Appends `b` (a Vec3) into a 0xc-byte-stride array at `a`'s own
 * extra-data buffer +0xEC, indexed by the byte counter at +0x21. Then,
 * into a 4-byte-stride array at +0x17C (same index): if the extra-
 * data's own +0x22 byte is set, adds `c` to the value at +0x178
 * relative to the current entry (i.e. the same index's own "previous"
 * slot); otherwise stores `c` directly. Finally increments the +0x21
 * counter. Was previously
 * unclaimed; sole real caller (game/ActorEventHandlerCluster_8002E934.c)
 * already used the pre-existing header's real signature.
 *
 * NonMatching: one instruction. The else arm's index is `(u8) idx << 2`
 * (`clrlslwi`) in retail; this build drops the mask. The tables are indexed
 * from bases with their offsets added, `((f32 *) (extraData + 0x17C))[idx]`,
 * as retail's add then displacement accesses need.
 */
void fn_80049DC0(s32 a, Vec *b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);
    u8 idx;

    ((Vec *) (extraData + 0xec))[extraData[0x21]].x = b->x;
    ((Vec *) (extraData + 0xec))[extraData[0x21]].y = b->y;
    ((Vec *) (extraData + 0xec))[extraData[0x21]].z = b->z;

    if (extraData[0x22] == 0) {
        ((f32 *) (extraData + 0x17c))[extraData[0x21]] = c;
    } else {
        idx = extraData[0x21];
        ((f32 *) (extraData + 0x17c))[idx] = c + ((f32 *) (extraData + 0x178))[idx];
    }

    extraData[0x21] = extraData[0x21] + 1;
}

#include "game/fn_80049E48.h"

/**
 * @note Address: 0x80049E48
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * Tables are indexed from bases with their offsets added, as in fn_80049DC0.
 *
 * Byte-shape-related twin of this file's own fn_80049DC0, but uses a
 * single shared counter at +0x22 for both arrays: appends `b` (a Vec3)
 * into a 0xc-byte-stride array at `a`'s own extra-data buffer +0x2C,
 * indexed by that counter. Then, into a 4-byte-stride array at +0xB4
 * (same index): if the counter is 0, does nothing to this 2nd array;
 * if the counter is 1, stores `c` directly; otherwise (>=2) adds `c`
 * to the value at the previous slot (+0xB4 relative to the current
 * entry). Finally increments the +0x22 counter. Was previously
 * unclaimed; sole real caller (game/ActorEventHandlerCluster_8002E934.c)
 * already used the pre-existing header's real signature.
 */
void fn_80049E48(s32 a, Vec *b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);
    u8 idx;

    ((Vec *) (extraData + 0x2c))[extraData[0x22]].x = b->x;
    ((Vec *) (extraData + 0x2c))[extraData[0x22]].y = b->y;
    ((Vec *) (extraData + 0x2c))[extraData[0x22]].z = b->z;

    idx = extraData[0x22];
    if (idx != 0) {
        if (idx == 1) {
            ((f32 *) (extraData + 0xb8))[idx] = c;
        } else {
            ((f32 *) (extraData + 0xb8))[idx] = c + ((f32 *) (extraData + 0xb4))[idx];
        }
    }

    extraData[0x22] = extraData[0x22] + 1;
}
