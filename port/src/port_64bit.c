/* What a 64-bit build needs where the game keeps pointers in 32 bits. */
#include <stdint.h>
#include <stdlib.h>

#include "game/AnimSkeleton.h"
#include "game/ShapeRecord.h"
#include "game/ModelKeyLookup.h"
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

void PortFreeAnimBoneChildren(AnimBone **children) {
#ifdef KERO_PORT_64BIT
    free(children);
#else
    (void) children;
#endif
}

s32 PortShapeTableRoom(void *data) {
#ifdef KERO_PORT_64BIT
    /* The table, and up to a pointer's alignment to put it on. */
    return ((ResourceBlob *) data)->shapeCount * (s32) sizeof(ShapeRecord *) + (s32) sizeof(ShapeRecord *);
#else
    (void) data;
    return 0;
#endif
}

ShapeRecord **PortShapeRecordTable(void *offsets, s32 count, void *room) {
#ifdef KERO_PORT_64BIT
    const u32 *offset = offsets;
    ShapeRecord **table = (ShapeRecord **) (((uintptr_t) room + sizeof(ShapeRecord *) - 1) & ~(uintptr_t) (sizeof(ShapeRecord *) - 1));
    s32 i;

    for (i = 0; i < count; i++) {
        table[i] = (ShapeRecord *) (uintptr_t) offset[i];
    }
    return table;
#else
    (void) count;
    (void) room;
    return offsets;
#endif
}

#ifdef KERO_PORT_64BIT
#include <stdio.h>
#include <dolphin/os.h>

/* Where the offsets in the game's 32-bit pointer slots count from. */
static u8 *OffsetBase(void) {
    static u8 *base;

    if (base == NULL) {
        base = OSPhysicalToCached(0);
    }
    return base;
}

s32 PortOffsetFromPtr(const void *ptr) {
    intptr_t offset;

    if (ptr == NULL) {
        return 0;
    }
    if (ptr == (const void *) -1) {
        return -1;
    }
    offset = (const u8 *) ptr - OffsetBase();
    if (offset != (s32) offset) {
        fprintf(stderr, "kero: pointer %p is too far from main memory to keep in 32 bits\n", ptr);
        abort();
    }
    return (s32) offset;
}

void *PortPtrFromOffset(s32 offset) {
    if (offset == 0) {
        return NULL;
    }
    if (offset == -1) {
        return (void *) -1;
    }
    return OffsetBase() + offset;
}
#endif
