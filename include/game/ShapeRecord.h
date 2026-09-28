#ifndef GAME_SHAPERECORD_H
#define GAME_SHAPERECORD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/* ShapeRecord.flags */
#define SHAPE_RECORD_DISABLED 0x1 /* left out of a model's bounds and vertex buffer */

/* ShapePrimitive.flags */
#define SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER 0x40 /* AllocShapeVertexBuffer reserves a 0x14-byte entry per vertex */

/* One vertex of a primitive, as CreateActorRingShapeRecord builds them. */
typedef struct ShapeVertex {
    Vec pos;    /* 0x00 */
    u16 unkC;   /* 0x0C: {0, 0x4000, 0, 0} in the ring shape */
    u16 unkE;
    u16 unk10;
    u16 unk12;
    s16 u;      /* 0x14: texture coordinates, 1024 = 1.0 */
    s16 v;      /* 0x16 */
} ShapeVertex; /* size 0x18 */

/* One variable-size primitive of a shape: a bounding box, the texture it is
 * drawn with, and its vertices. `size` is its whole byte size, so the next
 * primitive starts `size` bytes after this one. */
typedef struct ShapePrimitive {
    Vec min;            /* 0x00 */
    u16 flags;          /* 0x0C: SHAPE_PRIMITIVE_* */
    u16 textureId;      /* 0x0E: texBindingCache index; a loaded model's ids
                         * are rebased by its firstTexBindingIndex */
    Vec max;            /* 0x10 */
    u16 vertexCount;    /* 0x1C */
    u16 unk1E;
    u32 size;           /* 0x20 */
    u8 unk24[0xC];
    ShapeVertex vertices[1]; /* 0x30: really `vertexCount` */
} ShapePrimitive;

/* A shape (a model's mesh node, or a Scene.shapeTable entry): a bounding box
 * over `primitiveCount` variable-size primitives packed from +0x20. */
typedef struct ShapeRecord {
    Vec min;               /* 0x00 */
    u8 flags;              /* 0x0C: SHAPE_RECORD_* */
    u8 unkD;
    u16 primitiveCount;    /* 0x0E */
    Vec max;               /* 0x10 */
    f32 unk1C;             /* 0x1C: the ring shape's scale */
    ShapePrimitive firstPrimitive; /* 0x20 */
} ShapeRecord;

#endif
