#include <dolphin/types.h>

extern u8 lbl_802639C0[0x130];

typedef struct {
    void *ptr;
} PtrElem;

typedef struct {
    f32 f;
} FloatElem;

/**
 * @note Address: 0x8004D254
 * @note Size: 0x2C
 *
 * Appends to a global list at `lbl_802639C0`: writes `value` into a
 * u32 array at +0xE8 and `f` into a parallel f32 array at +0x10C, both
 * indexed by the u16 counter at +0xE6, then increments that counter.
 * True 100% - needed both a struct-array-subscript cast (see
 * kero_indexed_load_store_plateau) to fix a register tie-break AND
 * widening the loop-local `count` to `s32` (despite the field itself
 * being u16) to avoid MWCC re-masking the shift-by-2 as an explicit
 * 16-bit-source rlwinm. Real struct/field names and the counter's
 * real meaning unconfirmed. Address-contiguous with
 * MaybeSetActorExtraDataVec3Field0x54 below, fused into this file.
 */
void fn_8004D254(void *value, f32 f) {
    s32 count = *(u16 *) (lbl_802639C0 + 0xE6);

    ((PtrElem *) (lbl_802639C0 + 0xE8))[count].ptr = value;
    ((FloatElem *) (lbl_802639C0 + 0x10C))[count].f = f;

    count = *(u16 *) (lbl_802639C0 + 0xE6);
    *(u16 *) (lbl_802639C0 + 0xE6) = count + 1;
}

/**
 * @note Address: 0x8004D280
 * @note Size: 0x20
 *
 * Writes 3 consecutive f32 fields (+0x54/+0x58/+0x5C, likely a Vec3)
 * into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) from a caller-supplied 3-float array -
 * same "Vec3 into extraData" shape as game/SetActorExtraDataVec3Field0x18.c,
 * but taking a pointer argument instead of 3 separate argSlots values.
 * No decompiled `bl` caller found yet. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeSetActorExtraDataVec3Field0x54(void *actor, f32 *vec) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extraData + 0x54) = vec[0];
    *(f32 *) ((u8 *) extraData + 0x58) = vec[1];
    *(f32 *) ((u8 *) extraData + 0x5C) = vec[2];
}
