#include <dolphin/types.h>

extern void MaybeResetConfigStateByte(s32 value);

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
