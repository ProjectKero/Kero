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
void MaybeSetAndAppendActorExtraDataByte0x25And0x28(Actor *actor, s32 value) {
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
 * @note Match: 90.88% (fuzzy)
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
 * NonMatching: D-form-vs-indexed-addressing tiebreak on 2 of the 5
 * writes (after fixing a real inverted flag-check branch caught via
 * disasm re-check, and matching retail's own if/else placement order)
 * - 7/34-instruction residual, accepted as an honest tiebreak.
 */
void fn_80049DC0(s32 a, Vec *b, f32 c) {
    u8 *extraData = *(void **) ((u8 *) a + 0x74);
    u8 idx = extraData[0x21];
    u8 *entry = extraData + idx * 0xc;

    *(f32 *) (entry + 0xec) = b->x;

    idx = extraData[0x21];
    entry = extraData + idx * 0xc;
    *(f32 *) (entry + 0xf0) = b->y;

    idx = extraData[0x21];
    entry = extraData + idx * 0xc;
    *(f32 *) (entry + 0xf4) = b->z;

    if (extraData[0x22] == 0) {
        idx = extraData[0x21];
        entry = extraData + idx * 4;
        *(f32 *) (entry + 0x17c) = c;
    } else {
        idx = extraData[0x21];
        entry = extraData + idx * 4;
        *(f32 *) (entry + 0x17c) = c + *(f32 *) (entry + 0x178);
    }

    extraData[0x21] = extraData[0x21] + 1;
}

#include "game/fn_80049E48.h"

/**
 * @note Address: 0x80049E48
 * @note Size: 0x88
 * @note Match: 92.65% (fuzzy)
 *
 * NonMatching: D-form-vs-indexed-addressing tiebreak on 2 of the 5
 * writes (after computing the per-branch entry pointer separately in
 * each if/else arm, matching retail's own duplicated computation
 * instead of a shared hoisted one) - 6/34-instruction residual,
 * accepted as an honest tiebreak.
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
    u8 idx = extraData[0x22];
    u8 *entry = extraData + idx * 0xc;

    *(f32 *) (entry + 0x2c) = b->x;

    idx = extraData[0x22];
    entry = extraData + idx * 0xc;
    *(f32 *) (entry + 0x30) = b->y;

    idx = extraData[0x22];
    entry = extraData + idx * 0xc;
    *(f32 *) (entry + 0x34) = b->z;

    idx = extraData[0x22];
    if (idx != 0) {
        if (idx == 1) {
            entry = extraData + idx * 4;
            *(f32 *) (entry + 0xb8) = c;
        } else {
            entry = extraData + idx * 4;
            *(f32 *) (entry + 0xb8) = c + *(f32 *) (entry + 0xb4);
        }
    }

    extraData[0x22] = extraData[0x22] + 1;
}
