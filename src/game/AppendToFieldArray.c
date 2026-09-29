#include <dolphin/types.h>
#include "game/AppendToFieldArray.h"

/**
 * @note Address: 0x8008DD40
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Appends `b`
 * to a small array hanging off `a`: reads `a->0x74`'s own object, uses
 * its +0x21 byte as a running count/cursor (post-incrementing it in
 * place), and stores `b` into that object's own `+0x24 + count*4` slot.
 * Real object/array shape otherwise unconfirmed - part of a large
 * batch-mined "forward 2 values to a 2-arg target" opcode cluster (see
 * this file's sole real caller, game/ActorEventHandlerCluster_8002E934.c)
 * whose targets are mostly not independently landed/verified.
 *
 * The table is indexed from a base with its offset added, `((s32 *) (obj + 0x24))[count]`.
 */
void AppendToFieldArray(s32 a, s32 b) {
    u8 count;
    u8 *obj = *(u8 **) ((u8 *) a + 0x74);

    count = *(u8 *) (obj + 0x21);

    *(u8 *) (obj + 0x21) = count + 1;
    ((s32 *) (obj + 0x24))[count] = b;
}
