/* Model draws as display lists.
 *
 * The game draws a model's triangles and quads with the stream functions in
 * g_triangleDrawFns and g_quadDrawFns (DrawPrimitiveStreams.c), which send
 * every index of every vertex to the GPU one at a time, each frame (and
 * again for an in-between frame). That keeps the Wii's CPU busy. The
 * indices come from the model's data and don't change while the model is
 * loaded, so the first time a stream is drawn its commands are recorded as
 * a display list, and from then on the GPU reads that instead. The vertex
 * arrays and all other state are still set each time, as the game does.
 *
 * A list is dropped when the zone block holding its indices is freed or
 * resized, and is checked against a few of the indices each time it's used
 * in case they were rewritten in place. Blocks can be freed by the loading
 * thread, so a free only notes the block, and the drawing thread drops the
 * lists before it next looks one up. */
#include <malloc.h>
#include <stdlib.h>
#include <string.h>

#include <dolphin/gx.h>
#include <dolphin/os.h>

#include "doom/z_zone.h"
#include "game/DrawPrimitiveStreams.h"
#include "wii.h"

/* How each stream function writes its indices. Every slot of the tables
 * that draws anything reads, per triangle or quad, one record of indices
 * (one or two per corner) and writes each index a number of times in
 * order: `repeat[0]` times for even places in the record, `repeat[1]`
 * times for odd ones. Slots with no shape draw nothing. */
typedef struct StreamShape {
    u8 perCorner; /* indices per corner: 1 or 2 (0: draws nothing) */
    u8 repeat[2];
} StreamShape;

static const StreamShape sStreamShapes[36] = {
    [0] = {1, {2, 2}},  [1] = {1, {3, 3}},  [2] = {1, {4, 4}},  [3] = {1, {5, 5}},
    [9] = {1, {3, 3}},  [10] = {1, {4, 4}}, [11] = {1, {5, 5}}, [12] = {1, {6, 6}},
    [18] = {1, {2, 2}}, [19] = {2, {2, 1}}, [20] = {2, {2, 2}}, [21] = {2, {2, 3}},
    [27] = {1, {3, 3}}, [28] = {2, {3, 1}}, [29] = {2, {3, 2}}, [30] = {2, {3, 3}},
};

enum { STREAM_TRIANGLES, STREAM_QUADS, STREAM_KINDS };

static const u8 sCorners[STREAM_KINDS] = {3, 4};
static const GXPrimitive sPrimitives[STREAM_KINDS] = {GX_TRIANGLES, GX_QUADS};

/* The game's own functions, for draws too small to be worth a list. */
static PrimitiveDrawFn sGameFns[STREAM_KINDS][36];

/* Below this many triangles or quads, calling a list costs about what it
 * saves. */
#define MIN_LIST_COUNT 4
/* The most memory the lists may take. Past it, new streams draw the game's
 * way. */
#define MAX_LIST_BYTES (3 * 1024 * 1024)
#define BUCKETS 4096
/* How long a dropped list is kept for the GPU to finish with it. */
#define RETIRE_TICKS ((OSTime) OS_TIMER_CLOCK / 10)

typedef struct ModelList {
    struct ModelList *next;
    const u16 *data;
    u32 indexCount; /* u16s the stream reads */
    s32 fmt;
    u16 count;
    u8 kind;
    u8 slot;
    u16 check[5]; /* indices at a few places, to notice a rewrite */
    u32 size;
    u8 *list; /* 32-byte aligned, `size` bytes */
    OSTime retired;
} ModelList;

static ModelList *sBuckets[BUCKETS];
/* Every live list, by `data`, to find the ones a freed block held. */
static ModelList **sByAddress;
static u32 sByAddressCount;
static u32 sByAddressCapacity;
static ModelList *sRetiredHead;
static ModelList *sRetiredTail;
static u32 sListBytes;

/* Zone blocks freed since the last draw, from any thread. */
#define PENDING_FREES 256
static struct {
    const void *start;
    u32 size;
} sPendingFrees[PENDING_FREES];
static volatile u32 sPendingCount;
static volatile BOOL sPendingOverflow;

static u32 Bucket(const u16 *data, u32 kind, u32 slot) {
    return (((u32) data >> 1) * 31u + kind * 36u + slot) % BUCKETS;
}

static u32 CheckPlace(u32 indexCount, u32 i) { return (indexCount - 1) * i / 4; }

/* The indices the stream sends for one triangle or quad. */
static u32 OutputPerRecord(const StreamShape *shape, u32 recordSize) {
    u32 k, n = 0;

    for (k = 0; k < recordSize; k++) {
        n += shape->repeat[k & 1];
    }
    return n;
}

/* Writes the stream's command as the game's function would send it. */
static u8 *WriteStream(u8 *out, u32 kind, const StreamShape *shape, s32 fmt, u32 count, const u16 *data) {
    u32 vertices = count * sCorners[kind];
    u32 recordSize = sCorners[kind] * shape->perCorner;
    u32 i, k, r;

    *out++ = (u8) (sPrimitives[kind] | fmt);
    *out++ = (u8) (vertices >> 8);
    *out++ = (u8) vertices;
    for (i = 0; i < count; i++, data += recordSize) {
        for (k = 0; k < recordSize; k++) {
            for (r = 0; r < shape->repeat[k & 1]; r++) {
                *out++ = (u8) (data[k] >> 8);
                *out++ = (u8) data[k];
            }
        }
    }
    return out;
}

static u32 FindByAddress(const u16 *data) {
    u32 lo = 0, hi = sByAddressCount;

    while (lo < hi) {
        u32 mid = (lo + hi) / 2;

        if (sByAddress[mid]->data < data) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

static BOOL AddByAddress(ModelList *list) {
    u32 at;

    if (sByAddressCount == sByAddressCapacity) {
        u32 capacity = sByAddressCapacity ? sByAddressCapacity * 2 : 1024;
        ModelList **grown = realloc(sByAddress, capacity * sizeof(ModelList *));

        if (grown == NULL) {
            return FALSE;
        }
        sByAddress = grown;
        sByAddressCapacity = capacity;
    }
    at = FindByAddress(list->data);
    memmove(&sByAddress[at + 1], &sByAddress[at], (sByAddressCount - at) * sizeof(ModelList *));
    sByAddress[at] = list;
    sByAddressCount++;
    return TRUE;
}

static void FreeRetired(void) {
    OSTime now = OSGetTime();

    while (sRetiredHead != NULL && now - sRetiredHead->retired >= RETIRE_TICKS) {
        ModelList *list = sRetiredHead;

        sRetiredHead = list->next;
        sListBytes -= list->size;
        free(list->list);
        free(list);
    }
    if (sRetiredHead == NULL) {
        sRetiredTail = NULL;
    }
}

/* Takes a list out of the hash table and queues it to be freed once the
 * GPU can no longer be reading it. The caller takes it out of sByAddress. */
static void Retire(ModelList *list) {
    ModelList **link = &sBuckets[Bucket(list->data, list->kind, list->slot)];

    while (*link != list) {
        link = &(*link)->next;
    }
    *link = list->next;
    list->next = NULL;
    list->retired = OSGetTime();
    if (sRetiredTail != NULL) {
        sRetiredTail->next = list;
    } else {
        sRetiredHead = list;
    }
    sRetiredTail = list;
}

/* Drops the lists whose indices are in [start, start + size). */
static void DropRange(const void *start, u32 size) {
    const u16 *lo = start;
    const u16 *hi = (const u16 *) ((const u8 *) start + size);
    u32 first = FindByAddress(lo);
    u32 last = first;

    while (last < sByAddressCount && sByAddress[last]->data < hi) {
        Retire(sByAddress[last]);
        last++;
    }
    if (last != first) {
        memmove(&sByAddress[first], &sByAddress[last], (sByAddressCount - last) * sizeof(ModelList *));
        sByAddressCount -= last - first;
    }
}

static ModelList *Build(u32 kind, u32 slot, s32 fmt, u32 count, const u16 *data) {
    const StreamShape *shape = &sStreamShapes[slot];
    u32 recordSize = sCorners[kind] * shape->perCorner;
    u32 size = (3 + count * OutputPerRecord(shape, recordSize) * sizeof(u16) + 31) & ~31u;
    ModelList *list;
    u8 *out;
    u32 i;

    if (sListBytes + size > MAX_LIST_BYTES) {
        return NULL;
    }
    list = malloc(sizeof(ModelList));
    if (list == NULL) {
        return NULL;
    }
    list->list = memalign(32, size);
    if (list->list == NULL || !AddByAddress(list)) {
        free(list->list);
        free(list);
        return NULL;
    }
    out = WriteStream(list->list, kind, shape, fmt, count, data);
    memset(out, GX_NOP, list->list + size - out);
    DCFlushRange(list->list, size);

    list->data = data;
    list->indexCount = count * recordSize;
    list->fmt = fmt;
    list->count = (u16) count;
    list->kind = (u8) kind;
    list->slot = (u8) slot;
    for (i = 0; i < 5; i++) {
        list->check[i] = data[CheckPlace(list->indexCount, i)];
    }
    list->size = size;
    sListBytes += size;
    list->next = sBuckets[Bucket(data, kind, slot)];
    sBuckets[Bucket(data, kind, slot)] = list;
    return list;
}

static ModelList *Find(u32 kind, u32 slot, s32 fmt, u32 count, const u16 *data) {
    ModelList *list;
    u32 i;

    for (list = sBuckets[Bucket(data, kind, slot)]; list != NULL; list = list->next) {
        if (list->data == data && list->kind == kind && list->slot == slot && list->count == count &&
            list->fmt == fmt) {
            break;
        }
    }
    if (list != NULL) {
        for (i = 0; i < 5; i++) {
            if (list->check[i] != data[CheckPlace(list->indexCount, i)]) {
                break;
            }
        }
        if (i == 5) {
            return list;
        }
        /* Rewritten in place: record it again. */
        DropRange(data, sizeof(u16));
    }
    return Build(kind, slot, fmt, count, data);
}

/* Drops the lists of the blocks freed since the last draw. */
static void DropPendingFrees(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 i;

    if (sPendingOverflow) {
        for (i = 0; i < sByAddressCount; i++) {
            Retire(sByAddress[i]);
        }
        sByAddressCount = 0;
    } else {
        for (i = 0; i < sPendingCount; i++) {
            DropRange(sPendingFrees[i].start, sPendingFrees[i].size);
        }
    }
    sPendingCount = 0;
    sPendingOverflow = FALSE;
    OSRestoreInterrupts(enabled);
}

static void NoteFree(const void *start, u32 size) {
    BOOL enabled = OSDisableInterrupts();

    if (sPendingCount < PENDING_FREES) {
        sPendingFrees[sPendingCount].start = start;
        sPendingFrees[sPendingCount].size = size;
        sPendingCount++;
    } else {
        sPendingOverflow = TRUE;
    }
    OSRestoreInterrupts(enabled);
}

static void *DrawStream(u32 kind, u32 slot, s32 fmt, s32 count, void *data) {
    const ModelList *list = NULL;

    if (sPendingCount != 0 || sPendingOverflow) {
        DropPendingFrees();
    }
    if (sRetiredHead != NULL) {
        FreeRetired();
    }
    if (count >= MIN_LIST_COUNT && count <= 0xFFFF) {
        list = Find(kind, slot, fmt, (u32) count, data);
    }
    if (list == NULL) {
        return sGameFns[kind][slot](fmt, count, data);
    }
    WiiCallDisplayList(list->list, list->size);
    return (u16 *) data + list->indexCount;
}

#define STREAM_FN(kind, slot)                                                                                  \
    static void *Stream##kind##_##slot(s32 fmt, s32 count, void *data) { return DrawStream(kind, slot, fmt, count, data); }
#define STREAM_FNS(kind)                                                                                       \
    STREAM_FN(kind, 0) STREAM_FN(kind, 1) STREAM_FN(kind, 2) STREAM_FN(kind, 3) STREAM_FN(kind, 9)             \
    STREAM_FN(kind, 10) STREAM_FN(kind, 11) STREAM_FN(kind, 12) STREAM_FN(kind, 18) STREAM_FN(kind, 19)        \
    STREAM_FN(kind, 20) STREAM_FN(kind, 21) STREAM_FN(kind, 27) STREAM_FN(kind, 28) STREAM_FN(kind, 29)        \
    STREAM_FN(kind, 30)
STREAM_FNS(0)
STREAM_FNS(1)

#define STREAM_TABLE(kind)                                                                                     \
    {                                                                                                          \
        [0] = Stream##kind##_0, [1] = Stream##kind##_1, [2] = Stream##kind##_2, [3] = Stream##kind##_3,         \
        [9] = Stream##kind##_9, [10] = Stream##kind##_10, [11] = Stream##kind##_11, [12] = Stream##kind##_12,   \
        [18] = Stream##kind##_18, [19] = Stream##kind##_19, [20] = Stream##kind##_20, [21] = Stream##kind##_21, \
        [27] = Stream##kind##_27, [28] = Stream##kind##_28, [29] = Stream##kind##_29, [30] = Stream##kind##_30  \
    }
static const PrimitiveDrawFn sListFns[STREAM_KINDS][36] = {STREAM_TABLE(0), STREAM_TABLE(1)};

/* Puts the list-drawing functions in the game's tables, keeping the
 * game's own for small draws. Called once, before the game starts. */
void WiiInitModelLists(void) {
    PrimitiveDrawFn *tables[STREAM_KINDS] = {g_triangleDrawFns, g_quadDrawFns};
    u32 kind, slot;

    for (kind = 0; kind < STREAM_KINDS; kind++) {
        for (slot = 0; slot < 36; slot++) {
            sGameFns[kind][slot] = tables[kind][slot];
            if (sListFns[kind][slot] != NULL) {
                tables[kind][slot] = sListFns[kind][slot];
            }
        }
    }
}

/* The zone tells the port each block it frees (port_interp.c's hook,
 * wrapped here). */
void __real_PortInterpZoneFree(void *ptr, u32 size);
void __wrap_PortInterpZoneFree(void *ptr, u32 size) {
    NoteFree(ptr, size);
    __real_PortInterpZoneFree(ptr, size);
}

/* A resize can split a block's tail off without freeing it. */
void *__real_Z_Realloc(void *ptr, s32 newSize);
void *__wrap_Z_Realloc(void *ptr, s32 newSize) {
    const memblock_t *block = (const memblock_t *) ((const u8 *) ptr - sizeof(memblock_t));

    NoteFree(ptr, block->size - sizeof(memblock_t));
    return __real_Z_Realloc(ptr, newSize);
}
