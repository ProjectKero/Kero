/* Converts the game's big-endian data files to native byte order after
 * they are loaded. Each function handles one file format, in place. */
#include <dolphin/types.h>
#include <stddef.h>

#include "game/DrawItemList.h"
#include "game/Font.h"
#include "game/LoadPoolNodeTree.h"
#include "game/ModelKeyLookup.h"
#include "game/AnimSkeleton.h"
#include "game/AttachPoint.h"
#include "game/ResolvedCourseHandle.h"
#include "game/ShapeRecord.h"
#include "game/TexBindingCache.h"
#include "game/TextureCatalog.h"
#include "thp/THPPlayer.h"

static inline u16 Swap16(u16 v) { return __builtin_bswap16(v); }
static inline u32 Swap32(u32 v) { return __builtin_bswap32(v); }

#define SWAP16(field) ((field) = Swap16(field))
#define SWAP32(field) ((field) = Swap32(field))

/* Swaps `count` consecutive 16-bit or 32-bit values starting at `first`
 * (a field, an array, or a run of same-sized fields). */
#define SWAP16_ARRAY(first, count) SwapWords16((first), (count))
#define SWAP32_ARRAY(first, count) SwapWords32((first), (count))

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
    SWAP32_ARRAY(v, 3);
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

    SWAP32_ARRAY(desc, 0x1C / 4); /* colors, transparency: all words */
    SWAP16(desc->flags);
    for (i = 0; i < desc->itemCount; i++, item++) {
        SWAP16(item->texIndex);
        SWAP32_ARRAY(&item->lodBias, 5);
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
    SWAP32_ARRAY(&record->pos, 15);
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
        SWAP32_ARRAY(v, 3);
        SWAP16_ARRAY(v + 0xC, 4);
        if (!(flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER)) {
            u32 uvStart = (flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 0x18 : 0x14;

            SWAP16_ARRAY(v + uvStart, (stride - uvStart) / 2);
        }
    }
    end = (u8 *) prim + prim->size;
    SWAP16_ARRAY(v, (end - v) / 2);
}

/* A shape and its primitives, or its collision mesh: the positions, then
 * either the 16-bit blend streams (skinned) or the face normals, then the
 * faces, each a 16-bit index count and that many indices. */
static void SwapShapeRecord(ShapeRecord *shape) {
    SwapVec(&shape->min);
    SWAP16(shape->primitiveCount);
    SwapVec(&shape->max);
    SWAP32(*(u32 *) &shape->radius);

    if (shape->flags & SHAPE_RECORD_COLLISION_MESH) {
        ShapeFaceMesh *mesh = &shape->faceMesh;
        u16 blendStreamByteLen;
        u16 *face;
        u8 *p;
        s32 i;

        SWAP16_ARRAY(mesh, 6);
        SWAP32(*(u32 *) &mesh->next);
        SWAP32_ARRAY(mesh->vertices, mesh->vertexCount * 3);
        p = (u8 *) &mesh->vertices[mesh->vertexCount];
        blendStreamByteLen = shape->skinnedMesh.blendStreamByteLen;
        if (blendStreamByteLen != 0) {
            SWAP16_ARRAY(p, blendStreamByteLen / 2);
            p += blendStreamByteLen;
        } else {
            SWAP32_ARRAY(p, mesh->normalCount * 3);
            p += mesh->normalCount * sizeof(Vec);
        }
        face = (u16 *) p;
        for (i = 0; i < mesh->faceCount; i++) {
            SWAP16(*face);
            SWAP16_ARRAY(face + 1, *face);
            face += 1 + *face;
        }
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

    SWAP32_ARRAY(offsets, count + 1);
    shape = section + (((count + 1) * 4 + 0xF) & ~0xF);
    for (i = 0; i < count; i++) {
        u8 *next = shape + (offsets[i + 1] - offsets[i]);

        SwapShapeRecord((ShapeRecord *) shape);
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

/* A script resource: either text, left as bytes, or a block of 32-bit
 * words whose first word is the count of words after it (particle and
 * light templates, curves, transition scripts), padded to 8 bytes. */
static void SwapKeroResource(u8 *resource, u32 size) {
    u32 count;

    if (size < 4) {
        return;
    }
    count = Swap32(*(u32 *) resource);
    if (count != 0 && 4 + count * 4 <= size && size - (4 + count * 4) < 8) {
        SWAP32_ARRAY(resource, 1 + count);
    }
}

/* A script blob (LoadKeroScripts): the entry count and offsets, the code
 * count and 16-bit codes (padded to a word), a word, then the resource
 * table: offsets from the table's start, each resource running to the next
 * one (the last to the end of the blob). */
static void SwapKeroScripts(u32 *scripts, u32 size) {
    u8 *end = (u8 *) scripts + size;
    u32 count;
    u32 *table;
    u32 i;

    SWAP32(scripts[0]);
    count = scripts[0];
    SWAP32_ARRAY(scripts + 1, count);
    scripts += 1 + count;
    SWAP32(scripts[0]);
    count = scripts[0];
    /* The pad code that rounds the codes to a whole word is a Return the
     * last script falls through to, so it is swapped too. */
    SWAP16_ARRAY(scripts + 1, (count + 1) & ~1);
    /* The loader skips the codes in whole words counted from the code
     * count's own word, landing on the last code word; the word after it
     * is the resource section's size. */
    scripts = (u32 *) ((u8 *) scripts + ((count + 1) / 2) * 4);
    SWAP32(scripts[1]);
    table = scripts + 2;
    if ((u8 *) table >= end) {
        return;
    }
    count = Swap32(table[0]) / 4;
    SWAP32_ARRAY(table, count);
    for (i = 0; i < count; i++) {
        u8 *resource = (u8 *) table + table[i];
        u8 *next = i + 1 < count ? (u8 *) table + table[i + 1] : end;

        SwapKeroResource(resource, next - resource);
    }
}

/* A course (.db) file: a ResolvedCourseHandle followed by the sections it
 * describes. */
void PortSwapCourseFile(void *raw) {
    ResolvedCourseHandle *ch = raw;
    u8 *base = raw;
    u32 i;

    SWAP32_ARRAY(ch, 0x50 / 4);
    SWAP16(ch->startEventId);
    SWAP16_ARRAY(ch->slotIds, 5);
    SWAP16(ch->ambientTrackSlot2);
    SWAP16(ch->ambientTrackSlot3);
    SWAP16(ch->courseEventId);
    SWAP32(ch->sceneRenderParam);
    SWAP32_ARRAY(ch->lights, (0x180 - 0x70) / 4); /* lights, depth, fog, zones */
    for (i = 0; i < 24; i++) {
        CourseTemplateEntry *entry = &ch->templates[i];

        SWAP16(entry->packedSlot);
        SWAP16(entry->actorFlags);
        SWAP16(entry->actorEventIndex);
        SWAP32_ARRAY(&entry->x, 4);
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

/* An ambient track's sound data: a header of five words, the last four the
 * offsets of the MusyX project, sample directory, pool and samples, then
 * those parts (port_swap_musyx.c). */
void PortSwapMusyxProject(void *project);
void PortSwapMusyxSampleDir(void *sdir);
void PortSwapMusyxPool(void *pool);

void PortSwapSoundGroupData(void *data) {
    u32 *header = data;

    SWAP32_ARRAY(header, 5);
    PortSwapMusyxProject((u8 *) data + header[1]);
    PortSwapMusyxSampleDir((u8 *) data + header[2]);
    PortSwapMusyxPool((u8 *) data + header[3]);
}

/* A model (ResourceBlob): textures, texture bindings, a table of shape
 * offsets and the attach points packed after it. */
void PortSwapResourceBlob(void *data) {
    ResourceBlob *blob = data;
    u8 *base = data;
    u32 *table;
    AttachPoint *point;
    s32 i;

    SWAP32_ARRAY(blob, sizeof(ResourceBlob) / 4);
    if (blob->texCount != 0) {
        SwapTexImageChain((TexImageDesc *) (base + blob->texOffset), blob->texCount);
    }
    if (blob->bindingCount != 0) {
        DrawItemListDesc *desc = (DrawItemListDesc *) (base + blob->bindingOffset);

        for (i = 0; i < (s32) blob->bindingCount; i++) {
            desc = SwapDrawItemListDesc(desc);
        }
    }
    table = (u32 *) (base + blob->shapeTableOffset);
    SWAP32_ARRAY(table, blob->shapeCount);
    for (i = 0; i < blob->shapeCount; i++) {
        SwapShapeRecord((ShapeRecord *) (base + table[i]));
    }
    point = (AttachPoint *) (table + blob->shapeCount);
    for (i = 0; i < (s32) blob->attachPointCount; i++) {
        SwapVec(&point->pos);
        SWAP16(point->influenceCount);
        SWAP16_ARRAY(point->influences, point->influenceCount * 2);
        point = (AttachPoint *) &point->influences[point->influenceCount];
    }
}

/* Skeleton data (AnimSkeletonData): the animations, then per bone its
 * parent and child indices (padded to 16 bytes) and one track per
 * animation, each a key count, a matrix and its 16-bit keyframes. */
void PortSwapAnimSkeletonData(void *data) {
    AnimSkeletonData *skeleton = data;
    u8 *cursor;
    s32 i;
    s32 j;

    SWAP32_ARRAY(skeleton, 4);
    SWAP32_ARRAY(skeleton->anims, skeleton->animCount * sizeof(AnimChannelDesc) / 4);
    cursor = (u8 *) &skeleton->anims[skeleton->animCount];
    for (i = 0; i < skeleton->boneCount; i++) {
        AnimBoneDesc *bone = (AnimBoneDesc *) cursor;

        SWAP32_ARRAY(bone, 2);
        SWAP32_ARRAY(bone->children, bone->childCount);
        cursor += (offsetof(AnimBoneDesc, children) + bone->childCount * 4 + 0xF) & ~0xF;
        for (j = 0; j < skeleton->animCount; j++) {
            AnimTrackDesc *track = (AnimTrackDesc *) cursor;

            SWAP32_ARRAY(track, sizeof(AnimTrackDesc) / 4);
            SWAP16_ARRAY(track + 1, track->keyCount * sizeof(AnimKeyframe) / 2);
            cursor += sizeof(AnimTrackDesc) + track->keyCount * sizeof(AnimKeyframe);
        }
    }
}

/* The results screen's demo archive (demoN.cat): a section count, the
 * sections' offsets and the end offset, then the sections, each its
 * inflated size followed by a deflate stream. Only the words are swapped
 * here; PortSwapDemoArchiveSection swaps a section once it is inflated. */
void PortSwapDemoArchive(void *archive) {
    u32 *words = archive;
    u32 headerWords;
    u32 i;

    if (archive == NULL) {
        return;
    }
    headerWords = __builtin_bswap32(words[1]) / 4;
    SWAP32_ARRAY(words, headerWords);
    for (i = 1; i <= words[0] && i < headerWords; i++) {
        SWAP32((*(u32 *) ((u8 *) archive + words[i])));
    }
}

/* Sections 3 and 5 are the "item" and "box" props' models; the others are
 * skeletons. */
void PortSwapDemoArchiveSection(int index, void *data) {
    if (data == NULL) {
        return;
    }
    if (index == 3 || index == 5) {
        PortSwapResourceBlob(data);
    } else {
        PortSwapAnimSkeletonData(data);
    }
}

/* A .msf file: a header of offsets, the model, then its skeleton. */
void PortSwapMsfFile(void *data) {
    u32 *header = data;

    if (data == NULL) {
        return;
    }
    SWAP32_ARRAY(header, 4);
    PortSwapResourceBlob((u8 *) data + header[1]);
    if (header[3] != header[2]) {
        PortSwapAnimSkeletonData((u8 *) data + header[2]);
    }
}

/* THP movies. The headers are all words; each frame starts with the size
 * of the next frame, the size of the previous one and one size per
 * component. The component data itself stays big-endian: Aurora's THP
 * decoders read it as such. */
void PortSwapTHPHeader(THPHeader *header) {
    SWAP32_ARRAY(&header->version, (sizeof(THPHeader) - offsetof(THPHeader, version)) / 4);
}

void PortSwapTHPFrameCompInfo(THPFrameCompInfo *info) { SWAP32(info->numComponents); }

void PortSwapTHPVideoInfo(THPVideoInfo *info) { SWAP32_ARRAY(&info->xSize, sizeof(THPVideoInfo) / 4); }

void PortSwapTHPAudioInfo(THPAudioInfo *info) { SWAP32_ARRAY(&info->sndChannels, sizeof(THPAudioInfo) / 4); }

void PortSwapTHPFrameOffsets(u32 *offsets) { SWAP32_ARRAY(offsets, 2); }

void PortSwapTHPFrame(u8 *frame) { SWAP32_ARRAY((u32 *) frame, 2 + g_thpPlayer->compInfo.numComponents); }

/* A movie played from memory: every frame, chained by their sizes. */
void PortSwapTHPMovieData(THPPlayer *player) {
    u8 *frame = player->movieData;
    u32 size = player->header.firstFrameSize;
    u32 i;

    for (i = 0; i < player->header.numFrames; i++) {
        u32 next;

        PortSwapTHPFrame(frame);
        next = ((u32 *) frame)[0];
        frame += size;
        size = next;
    }
}
