#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8012C390
 * @note Size: 0x50
 * @note Match: 79.5%
 *
 * First-time decompile of a previously fully-unclaimed gap. Address-
 * contiguous sibling of game/SwitchAnimChannel.c/game/MaybeGetAnimChannelDuration.c
 * (same "anim" struct - `arg0`'s own +0x74 field - and same channelSet
 * layout, whose own +0x2 s16 channel count and +0x10 per-channel
 * descriptor array are already confirmed there). This function instead
 * indexes channelSet's own +0x4 field - a SEPARATE per-channel pointer
 * array (not the +0x10 fixed-stride descriptor array) - bounds-checked
 * against the same +0x2 count, and toggles bit 0x2 of the pointed-to
 * node's own +0xC flags byte: `arg2` nonzero clears the bit, zero sets
 * it. Returns the node pointer, or NULL if `arg1` is out of bounds. No
 * caller found yet (same as SwitchAnimChannel.c); real struct/field/function
 * name and the flag's own meaning are unconfirmed.
 */
void *fn_8012C390(void *arg0, s32 arg1, s32 arg2) {
    void *channelSet;
    void **array;
    u8 *node;

    channelSet = M2C_FIELD(arg0, void **, 0x74);
    channelSet = M2C_FIELD(channelSet, void **, 0xD0);

    if (arg1 >= M2C_FIELD(channelSet, u16 *, 2)) {
        return NULL;
    }

    array = M2C_FIELD(channelSet, void ***, 4);
    node = (u8 *) array[arg1];
    if (arg2 != 0) {
        node[0xC] &= ~2;
    } else {
        node[0xC] |= 2;
    }
    return node;
}
