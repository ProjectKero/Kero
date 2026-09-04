#include <dolphin/types.h>

extern const f32 kExtraDataGroupZero;
extern void MaybeResetConfigStateByte(s32 value);

/**
 * @note Address: 0x8006DC00
 * @note Size: 0x34
 *
 * TRUE 100% - named the pooled float constant (kExtraDataGroupZero)
 * instead of a bare 0.0f literal, closing the old anonymous-vs-named
 * relocation gap. Guarded reset: if actor extra-data byte+2 (sign-
 * extended) != -1, sets byte+1 = -1, float+0x38 = 0.0f, byte+2 = 0,
 * byte+3 = 4. Real struct/field names unconfirmed. 2 callers found
 * (0x8005A930, 0x80060710), both still unclaimed.
 */
void MaybeResetActorExtraDataGroup0x38(void *ctx) {
    if ((s8) *((u8 *) ctx + 2) != -1) {
        *((s8 *) ctx + 1) = -1;
        *(f32 *) ((u8 *) ctx + 0x38) = kExtraDataGroupZero;
        *((u8 *) ctx + 2) = 0;
        *((s8 *) ctx + 3) = 4;
    }
}

/**
 * @note Address: 0x8006DC34
 * @note Size: 0x28
 *
 * TRUE 100% - confirmed via raw_bytes_match against the real object.
 * Reads a config-state struct's byte field at +0x1 (the same field
 * fn_8006DC78 treats as a "current tier" index) and forwards it to
 * MaybeResetConfigStateByte, which (see game/SetConfigStateWord.c)
 * ignores its argument entirely - so this call is just a plain reset,
 * with the struct's own tier byte passed along unused. Declaring the
 * param as s8* (not u8* with an explicit cast) matches retail's
 * register allocation (a plain lbz+extsb reusing r3), where the u8*
 * form forced an extra r0 scratch register.
 */
void MaybeResetConfigState(s8 *configState) {
    MaybeResetConfigStateByte(configState[1]);
}

/**
 * @note Address: 0x8006DC5C
 * @note Size: 0x10
 *
 * true 100% - re-derived as (index+9)'s own element (base+index*4+0x24
 * == base+(index+9)*4+0, remainder 0) so a plain s32 array subscript
 * can be used, avoiding the indexed_load_store_plateau codegen.
 * Returns `(base + index * 4)`'s own +0x24 s32 field - an accessor
 * into an array of 4-byte-stride elements (likely an array of
 * pointers, given the stride). Real struct/field names unconfirmed.
 */
s32 MaybeGetIndirectArrayField0x24(u8 *base, s32 index) {
    s32 *elems = (s32 *) base;
    return elems[index + 9];
}

/**
 * @note Address: 0x8006DC6C
 * @note Size: 0xC
 *
 * true 100% - the `& (u64) -1` mask on the loaded byte is a red herring:
 * mathematically a no-op, but its mere presence perturbs MWCC's
 * register allocator enough to load the byte directly into r3 (matching
 * retail's `lbz r3,2(r3); extsb r3,r3`) instead of staging it through r0
 * (found via decomp-permuter). Returns ctx's own +2 byte field, sign-
 * extended. 4 direct bl callers found, none yet identified. Real
 * struct/field names unconfirmed.
 */
s8 MaybeGetSignedByteField(void *ctx) {
    u8 val = *(u8 *) ((u8 *) ctx + 2) & (u64) -1;
    s8 result = (s8) val;
    return result;
}
