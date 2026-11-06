/* Converts the game's big-endian data files to native byte order after
 * they are loaded. Each function handles one file format, in place. */
#include <dolphin/types.h>

#include "game/DrawItemList.h"
#include "game/Font.h"
#include "game/LoadPoolNodeTree.h"
#include "game/ResolvedCourseHandle.h"
#include "game/ShapeRecord.h"
#include "game/TexBindingCache.h"
#include "game/TextureCatalog.h"

static inline u16 Swap16(u16 v) { return __builtin_bswap16(v); }
static inline u32 Swap32(u32 v) { return __builtin_bswap32(v); }

#define SWAP16(field) ((field) = Swap16(field))
#define SWAP32(field) ((field) = Swap32(field))

/* Swaps `count` 16-bit or 32-bit words starting at `p`. */
static void SwapWords16(void *p, u32 count) {
    u16 *w = p;

    while (count-- != 0) {
        *w = Swap16(*w);
        w++;
    }
}

static void SwapWords32(void *p, u32 count) {
    u32 *w = p;

    while (count-- != 0) {
        *w = Swap32(*w);
        w++;
    }
}

static inline void SwapVec(Vec *v) {
    SwapWords32(v, 3);
}

void PortSwapTexImageDesc(TexImageDesc *image) {
    SWAP16(image->width);
    SWAP16(image->height);
    SWAP16(image->flags);
    SWAP32(image->size);
}

void PortSwapTexturePair(TexturePair *pair) {
    if (pair == NULL) {
        return;
    }
    SWAP32(pair->firstOffset);
    SWAP32(pair->secondOffset);
    SWAP32(pair->endOffset);
    PortSwapTexImageDesc(TexturePairFirst(pair));
    PortSwapTexImageDesc(TexturePairSecond(pair));
}

/* A .cat file: an image count, count + 1 offsets (the last one is the end
 * of the file) and the images, each a TexImageDesc and its pixels. Two
 * entries can share an image. */
void PortSwapTextureCatalog(TextureCatalog *catalog) {
    s32 count;
    s32 i;
    s32 j;

    if (catalog == NULL) {
        return;
    }
    SWAP32(catalog->count);
    count = catalog->count;
    for (i = 0; i <= count; i++) {
        SWAP32(catalog->offsets[i]);
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++) {
            if (catalog->offsets[j] == catalog->offsets[i]) {
                break;
            }
        }
        if (j == i && catalog->offsets[i] != catalog->offsets[i + 1]) {
            PortSwapTexImageDesc(TextureCatalogImage(catalog, i));
        }
    }
}

/* A list header and its `itemCount` items, as a course or model stores its
 * texture bindings. Returns the next list. */
static DrawItemListDesc *SwapDrawItemListDesc(DrawItemListDesc *desc) {
    DrawItemRecord *item = &desc->item;
    s32 i;

    SwapWords32(desc, 0x1C / 4); /* colors, transparency: all words */
    SWAP16(desc->flags);
    for (i = 0; i < desc->itemCount; i++, item++) {
        SWAP16(item->texIndex);
        SwapWords32(&item->lodBias, 5);
    }
    return (DrawItemListDesc *) item;
}

static void SwapPoolNodeInitRecord(PoolNodeInitRecord *record) {
    u16 *first = (u16 *) record;
    u16 packed = Swap16(*first);

    /* The big-endian bitfield packs shapeIndex into the top 12 bits; clang
     * on a little-endian target allocates it from the bottom. */
    record->shapeIndex = packed >> 4;
    record->depth = packed & 0xF;
    SWAP16(record->flags);
    SWAP16(record->eventIndex);
    SWAP16(record->actorSlot);
    SwapWords32(&record->pos, 15);
}

/* Each vertex is a position, a normal and its fourth component, an optional
 * RGBA8 color (left as bytes) and per-vertex texture coordinates unless
 * they are separate. Everything from the end of the vertices to the end of
 * the primitive is 16-bit: separate texture coordinates, skinning streams,
 * the triangle and quad counts and the index streams. */
static void SwapShapePrimitive(ShapePrimitive *prim) {
    u8 *v;
    u8 *end;
    u32 stride;
    u32 i;
    u16 flags;

    SwapVec(&prim->min);
    SWAP16(prim->flags);
    SWAP16(prim->textureId);
    SwapVec(&prim->max);
    SWAP16(prim->vertexCount);
    SWAP16(prim->unused1E);
    SWAP32(prim->size);
    SWAP32(prim->skinDataSize);
    SWAP16(prim->uvCount);
    SWAP16(prim->triangleCount);
    SWAP16(prim->unused2E);

    flags = prim->flags;
    if (flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
        stride = sizeof(ShapeSkinVertex);
    } else {
        stride = (flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 0x18 : 0x14;
        if (!((flags & SHAPE_PRIMITIVE_SEPARATE_UVS) && prim->uvSetCount > 0)) {
            stride += prim->uvSetCount * 4;
        }
    }

    v = (u8 *) prim->vertices;
    for (i = 0; i < prim->vertexCount; i++, v += stride) {
        SwapWords32(v, 3);
        SwapWords16(v + 0xC, 4);
        if (!(flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER)) {
            u32 uvStart = (flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 0x18 : 0x14;

            SwapWords16(v + uvStart, (stride - uvStart) / 2);
        }
    }
    end = (u8 *) prim + prim->size;
    SwapWords16(v, (end - v) / 2);
}

/* A shape and its primitives, or its collision mesh, ending at `end`. */
static void SwapShapeRecord(ShapeRecord *shape, u8 *end) {
    SwapVec(&shape->min);
    SWAP16(shape->primitiveCount);
    SwapVec(&shape->max);
    SWAP32(*(u32 *) &shape->radius);

    if (shape->flags & SHAPE_RECORD_COLLISION_MESH) {
        ShapeFaceMesh *mesh = &shape->faceMesh;
        SkinnedMeshEntry *skinned = &shape->skinnedMesh;
        u8 *p;

        SwapWords16(mesh, 6);
        SWAP32(*(u32 *) &mesh->next);
        SwapWords32(mesh->vertices, mesh->vertexCount * 3);
        p = (u8 *) &mesh->vertices[mesh->vertexCount];
        if (skinned->blendStreamByteLen == 0) {
            SwapWords32(p, mesh->normalCount * 3);
            p += mesh->normalCount * sizeof(Vec);
        }
        /* The blend streams and the faces are 16-bit. */
        SwapWords16(p, (end - p) / 2);
    } else {
        ShapePrimitive *prim = &shape->firstPrimitive;
        s32 i;

        for (i = 0; i < shape->primitiveCount; i++) {
            SwapShapePrimitive(prim);
            prim = NextShapePrimitive(prim);
        }
    }
}

/* A shape section: `count` + 1 offsets, then the shapes from the next
 * 16-byte boundary, each starting where the offsets say. */
static void SwapShapeSection(u8 *section, s32 count) {
    u32 *offsets = (u32 *) section;
    u8 *shape;
    s32 i;

    SwapWords32(offsets, count + 1);
    shape = section + (((count + 1) * 4 + 0xF) & ~0xF);
    for (i = 0; i < count; i++) {
        u8 *next = shape + (offsets[i + 1] - offsets[i]);

        SwapShapeRecord((ShapeRecord *) shape, next);
        shape = next;
    }
}

/* `count` textures, each a TexImageDesc and its pixels (left big-endian:
 * Aurora decodes GX textures as the GPU stores them). */
static void SwapTexImageChain(TexImageDesc *image, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        PortSwapTexImageDesc(image);
        image = (TexImageDesc *) ((u8 *) (image + 1) + image->size);
    }
}

/* A script blob (LoadKeroScripts): the entry count and offsets, the code
 * count and 16-bit codes (padded to a word), a word, then the resource
 * table: offsets from the table's start. The resources themselves are
 * typed by the scripts that use them, so their contents are swapped where
 * they are read. */
static void SwapKeroScripts(u32 *scripts, u32 size) {
    u8 *start = (u8 *) scripts;
    u32 count;
    u32 *table;

    SWAP32(scripts[0]);
    count = scripts[0];
    SwapWords32(scripts + 1, count);
    scripts += 1 + count;
    SWAP32(scripts[0]);
    count = scripts[0];
    SwapWords16(scripts + 1, count);
    scripts = (u32 *) ((u8 *) scripts + ((count + 1) / 2) * 4);
    SwapWords32(scripts, 2);
    table = scripts + 2;
    if ((u8 *) table < start + size) {
        SWAP32(table[0]);
        SwapWords32(table + 1, table[0] / 4 - 1);
    }
}

/* A course (.db) file: a ResolvedCourseHandle followed by the sections it
 * describes. */
void PortSwapCourseFile(void *raw) {
    ResolvedCourseHandle *ch = raw;
    u8 *base = raw;
    u32 i;

    SwapWords32(ch, 0x50 / 4);
    SWAP16(ch->startEventId);
    SwapWords16(ch->slotIds, 5);
    SWAP16(ch->ambientTrackSlot2);
    SWAP16(ch->ambientTrackSlot3);
    SWAP16(ch->courseEventId);
    SWAP32(ch->sceneRenderParam);
    SwapWords32(ch->lights, (0x180 - 0x70) / 4); /* lights, depth, fog, zones */
    for (i = 0; i < 24; i++) {
        CourseTemplateEntry *entry = &ch->templates[i];

        SWAP16(entry->packedSlot);
        SWAP16(entry->actorFlags);
        SWAP16(entry->actorEventIndex);
        SwapWords32(&entry->x, 4);
    }

    for (i = 0; i < ch->poolNodeInitRecordCount; i++) {
        SwapPoolNodeInitRecord((PoolNodeInitRecord *) (base + ch->poolNodeInitRecordOffset) + i);
    }
    if (ch->indexFixupRecordCount != 0) {
        DrawItemListDesc *desc = (DrawItemListDesc *) (base + ch->indexFixupRecordOffset);

        for (i = 0; i < ch->indexFixupRecordCount; i++) {
            desc = SwapDrawItemListDesc(desc);
        }
    }
    if (ch->shapeRecordCount != 0) {
        SwapShapeSection(base + ch->shapeRecordOffset, ch->shapeRecordCount);
    }
    if (ch->texCacheRecordCount != 0) {
        SwapTexImageChain((TexImageDesc *) (base + ch->texCacheRecordOffset), ch->texCacheRecordCount);
    }
    if (ch->eventScriptBlobSize != 0) {
        SwapKeroScripts((u32 *) (base + ch->eventScriptBlobOffset), ch->eventScriptBlobSize);
    }
}

/* An ambient track's header: five words, the last four the offsets of the
 * MusyX project, sample directory, pool and samples. */
void PortSwapSoundGroupData(void *header) {
    SwapWords32(header, 5);
}
