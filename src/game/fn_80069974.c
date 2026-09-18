#include <dolphin/types.h>
#include "game/fn_80069974.h"

/**
 * @note Address: 0x80069974
 * @note Size: 0x34
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Walks a
 * singly-linked list starting at `owner`'s own +0x8 field (next link
 * at each node's own +0x4), searching for a node whose own +0x16 byte
 * equals 8 AND whose own +0x74 sub-object's +0x4 byte equals `kind`;
 * returns the first matching node, or NULL if none match. Already
 * called (as `fn_80069974(arg1, 0x15)`) from the already-landed
 * game/fn_800511C8.c. Real struct/field/function name unconfirmed; no
 * other caller found yet.
 */
void *fn_80069974(void *owner, s32 kind) {
    void *node = *(void **) ((u8 *) owner + 8);

    while (node != NULL) {
        if (*(u8 *) ((u8 *) node + 0x16) == 8) {
            void *sub = *(void **) ((u8 *) node + 0x74);
            if (*(u8 *) ((u8 *) sub + 4) == kind) {
                return node;
            }
        }
        node = *(void **) ((u8 *) node + 4);
    }

    return node;
}
