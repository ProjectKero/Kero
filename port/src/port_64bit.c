/* What a 64-bit build needs where the game keeps pointers in 32 bits. */
#include <stdint.h>
#include <stdlib.h>

#include "game/AnimSkeleton.h"
#include "game/ShapeRecord.h"
#include "game/PortHooks.h"

AnimBone **PortAnimBoneChildren(AnimBone **indices, s32 count) {
#ifdef KERO_PORT_64BIT
    const s32 *index = (const s32 *) indices;
    AnimBone **children = malloc((size_t) count * sizeof(AnimBone *));
    s32 i;

    for (i = 0; i < count; i++) {
        children[i] = (AnimBone *) (intptr_t) index[i];
    }
    return children;
#else
    (void) count;
    return indices;
#endif
}

ShapeRecord **PortShapeRecordTable(void *offsets, s32 count) {
#ifdef KERO_PORT_64BIT
    const u32 *offset = offsets;
    ShapeRecord **table = malloc((size_t) count * sizeof(ShapeRecord *));
    s32 i;

    for (i = 0; i < count; i++) {
        table[i] = (ShapeRecord *) (uintptr_t) offset[i];
    }
    return table;
#else
    (void) count;
    return offsets;
#endif
}
