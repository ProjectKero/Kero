#include <dolphin/types.h>
#include "game/AppendActorExtraDataFields.h"


typedef struct {
    s32 value;
} IntElem;

/**
 * @note Address: 0x80049D80
 * @note Size: 0x20
 *
 * Appends `value` to a u32 array at the actor's own extra-data
 * (`*(void**)((u8*)actor+0x74)`, same buffer game/AllocExtraBuffer.c
 * manages) +0x22C, indexed by the byte counter at +0x26, then
 * increments that counter (post-increment array-store form - a plain
 * "compute idx, store counter+1, then array[idx]" phrasing compiles
 * to the same instructions but with 2 locals swapped into the other
 * register). True 100%. Real struct/field names unconfirmed.
 */
void MaybeAppendActorExtraDataIntArray0x22C(void *actor, s32 value) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    IntElem *arr = (IntElem *) (extraData + 0x22C);

    arr[extraData[0x26]++].value = value;
}

/**
 * @note Address: 0x80049DA0
 * @note Size: 0x20
 *
 * Writes `value` to the actor's own extra-data +0x25 byte, then also
 * appends it to a byte array at +0x28, indexed by the byte counter at
 * +0x27 (which is incremented afterward). Real struct/field names
 * unconfirmed.
 */
void MaybeSetAndAppendActorExtraDataByte0x25And0x28(void *actor, s32 value) {
    u8 *extraData = *(void **) ((u8 *) actor + 0x74);
    u8 idx;

    extraData[0x25] = (u8) value;
    idx = extraData[0x27];
    extraData[0x27] = idx + 1;
    extraData[0x28 + idx] = (u8) value;
}
