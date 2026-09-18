#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/AnimChannelSet.h"

/**
 * @note Address: 0x8012C390
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Address-contiguous sibling of game/SwitchAnimChannel.c/game/
 * MaybeGetAnimChannelDuration.c (same "anim" struct - `arg0`'s own +0x74
 * field). Reads `channelSet` as `anim`'s own +0xD0 field directly (no
 * further offset applied) - NOT the same object as SwitchAnimChannel's
 * own local "channelSet", which is instead a separately-computed bank
 * pointer (anim->0xD0's raw value plus a 0x10/0x30 byte offset); the
 * relationship between the two is unconfirmed. Bounds-checks `arg1`
 * against channelSet's own +0x2 count, indexes its own +0x4 per-channel
 * node-pointer array, and toggles bit 0x2 of the indexed node's own
 * +0xC flags byte: `arg2` nonzero clears the bit, zero sets it. Returns
 * the node pointer, or NULL if `arg1` is out of bounds. No caller found
 * yet; real struct/field/function name and the flag's own meaning are
 * unconfirmed.
 */
void *SetAnimChannelNodeFlag(void *arg0, s32 arg1, s32 arg2) {
    void *anim;
    AnimChannelSet *channelSet;
    u8 *node;

    anim = M2C_FIELD(arg0, void **, 0x74);
    channelSet = M2C_FIELD(anim, AnimChannelSet **, 0xD0);

    if (arg1 < channelSet->count) {
        node = (u8 *) channelSet->nodes[arg1];
        if (arg2 != 0) {
            node[0xC] &= ~2;
        } else {
            node[0xC] |= 2;
        }
    } else {
        node = NULL;
    }
    return node;
}
