/* The course's geometry as display lists.
 *
 * DrawCourseMeshNodeSlot sends every course face's vertex indices to the
 * GPU one byte at a time, each frame (and again for an in-between frame),
 * which keeps the Wii's CPU busy. The indices never change while a course
 * is loaded, so the first time a piece of the course is drawn its commands
 * are recorded as a display list, and from then on the GPU reads that
 * instead. The vertex arrays are still set each time, as the game does. */
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/gx/GXCommandList.h>

#include "__gx.h"
#include "game/CourseMesh.h"
#include "game/CourseMeshNode.h"
#include "game/DrawCourseMeshNodeSlot.h"
#include "wii.h"

#define BUCKETS 4096

typedef struct CourseList {
    struct CourseList *next;
    CourseMeshNode *node;
    s32 slot;
    void *tris;
    void *quads;
    u8 triCount;
    u8 quadCount;
    u8 texGenCount;
    u8 hasColor;
    u32 size;
    u8 *data; /* 32-byte aligned, `size` bytes */
} CourseList;

static CourseList *sBuckets[BUCKETS];

void __real_GXDrawDone(void);
void __real_FreeCourseMesh(CourseMesh *root);
void __real_DrawCourseMeshNodeSlot(CourseMeshNode *node, s32 slot, s32 texGenCount, BOOL hasColor);

static u32 Bucket(const CourseMeshNode *node, s32 slot) { return (((u32) node >> 4) * 31u + (u32) slot) % BUCKETS; }

/* Writes one primitive's command: its type, vertex count, then for each
 * vertex the index once for each attribute. */
static u8 *WritePrimitive(u8 *out, GXPrimitive type, const u8 *faces, u32 faceCount, u32 corners, u32 attributes) {
    u32 vertices = faceCount * corners;
    u32 i, c, a;

    *out++ = (u8) (type | GX_VTXFMT0);
    *out++ = (u8) (vertices >> 8);
    *out++ = (u8) vertices;
    for (i = 0; i < faceCount; i++, faces += 4) {
        for (c = 0; c < corners; c++) {
            for (a = 0; a < attributes; a++) {
                *out++ = faces[c];
            }
        }
    }
    return out;
}

static CourseList *Build(CourseMeshNode *node, s32 slot, s32 texGenCount, BOOL hasColor) {
    CourseList *list = malloc(sizeof(CourseList));
    u32 attributes = 2 + (hasColor ? 1 : 0) + (u32) texGenCount;
    u32 triCount = node->slotTriCount[slot];
    u32 quadCount = node->slotQuadCount[slot];
    u32 size = 0;
    u8 *out;

    if (list == NULL) {
        return NULL;
    }
    if (triCount > 0) {
        size += 3 + triCount * 3 * attributes;
    }
    if (quadCount > 0) {
        size += 3 + quadCount * 4 * attributes;
    }
    size = (size + 31) & ~31u;
    list->data = memalign(32, size);
    if (list->data == NULL) {
        free(list);
        return NULL;
    }
    out = list->data;
    if (triCount > 0) {
        out = WritePrimitive(out, GX_TRIANGLES, (const u8 *) node->slotTris[slot].faces, triCount, 3, attributes);
    }
    if (quadCount > 0) {
        out = WritePrimitive(out, GX_QUADS, (const u8 *) node->slotQuads[slot].faces, quadCount, 4, attributes);
    }
    memset(out, GX_NOP, list->data + size - out);
    DCFlushRange(list->data, size);

    list->node = node;
    list->slot = slot;
    list->tris = node->slotTris[slot].faces;
    list->quads = node->slotQuads[slot].faces;
    list->triCount = (u8) triCount;
    list->quadCount = (u8) quadCount;
    list->texGenCount = (u8) texGenCount;
    list->hasColor = (u8) (hasColor != FALSE);
    list->size = size;
    list->next = sBuckets[Bucket(node, slot)];
    sBuckets[Bucket(node, slot)] = list;
    return list;
}

static CourseList *Find(CourseMeshNode *node, s32 slot, s32 texGenCount, BOOL hasColor) {
    CourseList **link = &sBuckets[Bucket(node, slot)];
    CourseList *list;

    for (list = *link; list != NULL; link = &list->next, list = *link) {
        if (list->node != node || list->slot != slot) {
            continue;
        }
        if (list->tris == node->slotTris[slot].faces && list->quads == node->slotQuads[slot].faces &&
            list->triCount == node->slotTriCount[slot] && list->quadCount == node->slotQuadCount[slot] &&
            list->texGenCount == texGenCount && list->hasColor == (hasColor != FALSE)) {
            return list;
        }
        /* This piece changed: record it again. */
        *link = list->next;
        free(list->data);
        free(list);
        break;
    }
    return Build(node, slot, texGenCount, hasColor);
}

void WiiCallDisplayList(const void *list, u32 size) {
    if (__GXData->dirtyState != 0) {
        __GXSetDirtyState();
    }
    if (*(u32 *) &__GXData->vNumNot == 0) {
        __GXSendFlushPrim();
    }
    GX_WRITE_U8(GX_CMD_CALL_DL);
    GX_WRITE_U32(OSCachedToPhysical(list));
    GX_WRITE_U32(size);
}

void __wrap_DrawCourseMeshNodeSlot(CourseMeshNode *node, s32 slot, s32 texGenCount, BOOL hasColor) {
    const CourseList *list;
    s32 i;

    if (node->slotTriCount[slot] == 0 && node->slotQuadCount[slot] == 0) {
        __real_DrawCourseMeshNodeSlot(node, slot, texGenCount, hasColor);
        return;
    }
    list = Find(node, slot, texGenCount, hasColor);
    if (list == NULL) {
        __real_DrawCourseMeshNodeSlot(node, slot, texGenCount, hasColor);
        return;
    }
    GXSetArray(GX_VA_POS, &node->vertices->pos, sizeof(CourseMeshVertex));
    GXSetArray(GX_VA_NRM, &node->vertices->normal, sizeof(CourseMeshVertex));
    if (hasColor) {
        GXSetArray(GX_VA_CLR0, &node->vertices->color, sizeof(CourseMeshVertex));
    }
    for (i = 0; i < texGenCount; i++) {
        GXSetArray(GX_VA_TEX0 + i, &node->vertices->texCoords[i], sizeof(CourseMeshVertex));
    }
    WiiCallDisplayList(list->data, list->size);
}

/* A course going away takes its display lists with it, once the GPU is
 * done with them. */
void __wrap_FreeCourseMesh(CourseMesh *root) {
    s32 i;

    if (root != NULL) {
        __real_GXDrawDone();
        for (i = 0; i < BUCKETS; i++) {
            while (sBuckets[i] != NULL) {
                CourseList *list = sBuckets[i];

                sBuckets[i] = list->next;
                free(list->data);
                free(list);
            }
        }
    }
    __real_FreeCourseMesh(root);
}
