#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80135220
 * @note Size: 0x30
 *
 * True 100%. Byte-for-byte identical shape to
 * game/ClearBitFlagInRecordArray1.c, but SETS (retail uses `or`, not
 * `andc`) bit `list[-1] & 7` of byte `list[-1] >> 3` in
 * dest->bitFieldArray instead of clearing it. Needed the old byte
 * value named as its own local (`old`) rather than inlined directly
 * into the `|` expression to get retail's register allocation - a
 * pure register-tie between the OR and ANDC forms, Clear's `~`
 * expression didn't need this but Set's plain `|` did.
 */
void MaybeSetBitFlagInRecordArray1(ActorEventRecord *dest, s32 *list) {
    u8 *bits = (u8 *) dest->bitFieldArray;
    s32 idx = list[-1];
    u8 old = bits[idx >> 3];
    u8 set = old | (1 << (idx & 7));

    bits[idx >> 3] = set;
    dest->result = set;
}
