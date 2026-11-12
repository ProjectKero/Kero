#ifndef GAME_SHAPERECORD_H
#define GAME_SHAPERECORD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXStruct.h>
#include "game/SkinnedMeshEntry.h"
#include "game/PortHooks.h"

/* ShapeRecord.flags */
#define SHAPE_RECORD_COLLISION_MESH 0x1 /* a collision mesh: left out of a model's bounds and vertex buffer, tested by the sweeps */
#define SHAPE_RECORD_HIDDEN 0x2   /* SetModelShapeHidden's `visible` clears it; its
                                   * callers swap a part between two models with it */
#define SHAPE_RECORD_UNUSED_4 0x4   /* set with HIDDEN on a DISABLED shape when its model loads; never read */
#define SHAPE_RECORD_COLLIDES 0x20 /* set in the asset: of the face meshes chained to a shape table entry, only these take part in sweep and segment tests */
#define SHAPE_RECORD_UNUSED_80 0x80 /* cleared when the shape joins a shape table */
#define SHAPE_RECORD_HEAP_OWNED 0x40 /* allocated on its own (the ring shape);
                                      * ResetShapeTable frees it */

/* ShapePrimitive.flags */
#define SHAPE_PRIMITIVE_INDEXED_UVS 0x1 /* DrawShapePrimitiveIndexed: texture coordinates come from `uvCount` s16 pairs
                                         * after the vertices, indexed per triangle corner */
#define SHAPE_PRIMITIVE_HAS_COLOR 0x2 /* each vertex carries an RGBA8 color at +0x14, making it 0x18 bytes, not 0x14 */
#define SHAPE_PRIMITIVE_TRANSLUCENT 0x4 /* drawn depth-sorted */
#define SHAPE_PRIMITIVE_ALT_HANDLER 0x8 /* picks the second draw handler of its kind's pair */
#define SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER 0x40 /* skinned: AllocShapeVertexBuffer reserves a 0x14-byte entry per vertex */
#define SHAPE_PRIMITIVE_SEPARATE_UVS 0x80 /* texture coordinates follow the vertices as `uvCount` rows of
                                           * `uvSetCount` s16 pairs instead of trailing each vertex */
#define SHAPE_PRIMITIVE_FACE_KINDS 0x200 /* each face's vertex indices are followed by a u16 kind */
#define SHAPE_PRIMITIVE_FADED 0x800 /* hides the view's focus node, so drawn depth-sorted (see-through) */
#define SHAPE_PRIMITIVE_REFLECTION_CENTERED 0x1000 /* DrawShapePrimitive centers the reflection texgen on its bounding box */
#define SHAPE_PRIMITIVE_HIDDEN 0x2000 /* not drawn */

/* One vertex of a primitive, as CreateActorRingShapeRecord builds them. */
typedef struct ShapeVertex {
    Vec pos;    /* 0x00 */
    S16Vec normal; /* 0x0C: 14 fraction bits */
    u16 normalW;   /* 0x12: the normal's unused fourth component; builders zero it */
    s16 u;      /* 0x14: texture coordinates, 1024 = 1.0 */
    s16 v;      /* 0x16 */
} ShapeVertex; /* size 0x18 */

/* One vertex of a skinned primitive (SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER),
 * and of the skinned copy SkinShapePrimitive writes. */
typedef struct ShapeSkinVertex {
    Vec pos;       /* 0x00 */
    S16Vec normal; /* 0x0C: 14 fraction bits */
    u16 normalW;   /* 0x12: the normal's unused fourth component */
} ShapeSkinVertex; /* size 0x14 */

/* One vertex of a primitive with SHAPE_PRIMITIVE_HAS_COLOR. */
typedef struct ShapeColorVertex {
    Vec pos;       /* 0x00 */
    S16Vec normal; /* 0x0C: 14 fraction bits */
    u16 pad12;
    GXColor color; /* 0x14 */
} ShapeColorVertex; /* size 0x18 */

/* One variable-size primitive of a shape: a bounding box, the texture it is
 * drawn with, and its vertices. `size` is its whole byte size, so the next
 * primitive starts `size` bytes after this one. The vertices are followed
 * by the separate texture coordinates (SHAPE_PRIMITIVE_SEPARATE_UVS), then
 * a u16 triangle count, a u16 quad count and the index streams drawn
 * through g_triangleDrawFns/g_quadDrawFns. */
typedef struct ShapePrimitive {
    Vec min;            /* 0x00 */
    u16 flags;          /* 0x0C: SHAPE_PRIMITIVE_* */
    u16 textureId;      /* 0x0E: texBindingCache index; a loaded model's ids
                         * are rebased by its firstTexBindingIndex */
    Vec max;            /* 0x10 */
    u16 vertexCount;    /* 0x1C */
    u16 unused1E;       /* 0x1E: the ring shape builder sets 0x7A; never read */
    u32 size;           /* 0x20 */
    u32 skinDataSize;   /* 0x24: bytes between the texture coordinates and the index streams of a
                         * skinned (SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) primitive */
    u16 uvCount;        /* 0x28: rows of separate texture coordinates (SHAPE_PRIMITIVE_SEPARATE_UVS) */
    u16 triangleCount;  /* 0x2A: the triangles DrawShapePrimitiveIndexed draws */
    u8 unused2C;        /* 0x2C: the ring shape builder sets 1; never read */
    u8 uvSetCount;      /* 0x2D: texture coordinate sets per vertex (GX_VA_TEX0 onwards) */
    u16 unused2E;       /* 0x2E: the ring shape builder zeroes it; never read */
    ShapeVertex vertices[1]; /* 0x30: really `vertexCount` */
} ShapePrimitive;

/* The body of a collision face mesh (a shape a Actor with
 * ACTOR_FLAG_FACE tests against; its SHAPE_RECORD_COLLISION_MESH is
 * set, keeping it out of rendering): `vertexCount` vertices, then
 * `normalCount` face normals, then per face a u16 index count followed by
 * that many u16 vertex indices. */
typedef struct ShapeFaceMesh {
    u16 vertexCount;  /* 0x20 */
    u16 normalCount;  /* 0x22 */
    u16 faceCount;    /* 0x24 */
    u16 pad26;
    u16 pad28;
    u16 unused2A;     /* 0x2A: zeroed on load, never read */
#ifdef KERO_PORT_64BIT
    s32 next; /* the data's 32-bit slot, holding the next mesh as PortOffsetFromPtr does */
#else
    struct ShapeRecord *next; /* 0x2C: NULL on load; the sweep tests (game/SweepCollision.c)
                               * walk a chain of face meshes through it (FaceMeshNext) */
#endif
    Vec vertices[1];  /* 0x30: really `vertexCount`, followed by the normals */
} ShapeFaceMesh;

/* A shape (a model's mesh node, or a Scene.shapeTable entry): a bounding box
 * over `primitiveCount` variable-size primitives packed from +0x20, or, for
 * a collision face mesh, a ShapeFaceMesh there instead. */
typedef struct ShapeRecord {
    Vec min;               /* 0x00 */
    u8 flags;              /* 0x0C: SHAPE_RECORD_* */
    u8 kind;               /* 0x0D: 0 and 1 are drawn primitive shapes (the ring shape is 1); only
                            * those take a scrolling texture. Probably the shape's kind. */
    u16 primitiveCount;    /* 0x0E */
    Vec max;               /* 0x10 */
    f32 radius;            /* 0x1C: a sphere or capsule collision shape's
                            * radius; the ring shape's outer radius */
    union {
        ShapePrimitive firstPrimitive; /* 0x20 */
        ShapeFaceMesh faceMesh;        /* 0x20 */
        SkinnedMeshEntry skinnedMesh;  /* 0x20: a model's collision mesh (SHAPE_RECORD_COLLISION_MESH), skinned or not */
    };
} ShapeRecord;

/* The next face mesh in a chain (see ShapeTableEntry.faceMeshes), or NULL. */
#ifdef KERO_PORT_64BIT
#define FaceMeshNext(mesh) ((ShapeRecord *) PortPtrFromOffset((mesh)->faceMesh.next))
#else
#define FaceMeshNext(mesh) ((mesh)->faceMesh.next)
#endif

static inline void SetFaceMeshNext(ShapeRecord *mesh, ShapeRecord *next) {
#ifdef KERO_PORT_64BIT
    mesh->faceMesh.next = PortOffsetFromPtr(next);
#else
    mesh->faceMesh.next = next;
#endif
}

/* Sets GQR6 to the quantization of a skinned vertex's normal: s16 with 14
 * fraction bits.
 * Asm: it writes a GQR (GQR6), a special-purpose register that C cannot
 * reach. */
static inline void SetShapeNormalGQR(void) {
#ifdef __MWERKS__ // clang-format off
    register u32 gqr = 0x0E070E07;

    asm { mtspr GQR6, gqr }
#else // clang-format on
    /* No GQRs without paired singles: the GQR6 helpers scale by 1 << 14 themselves. */
#endif
}

/* The primitive packed after `prim`. */
#define NextShapePrimitive(prim) ((ShapePrimitive *) ((u8 *) (prim) + (prim)->size))

#endif
