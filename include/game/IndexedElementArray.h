#ifndef _GAME_INDEXEDELEMENTARRAY
#define _GAME_INDEXEDELEMENTARRAY

#include <dolphin/types.h>

struct CourseMeshNode;

/* A heap array of fixed-size elements that grows in `growBy` steps. */
typedef struct IndexedElementArray {
    u32 stride;          /* +0x00: element size */
    u32 capacity;        /* +0x04: elements `data` has room for */
    u32 count;           /* +0x08 */
    u32 growBy;          /* +0x0C */
    u32 initialCapacity; /* +0x10 */
    void *data;          /* +0x14: `capacity` elements of `stride` bytes */
} IndexedElementArray;

s32 SealIndexedElementArray(IndexedElementArray *array, BOOL flush);
s32 GetIndexedElementIndex(IndexedElementArray *array, struct CourseMeshNode *element);
s32 ShrinkIndexedElementArray(IndexedElementArray *array);
s32 GrowIndexedElementArray(IndexedElementArray *array, u32 count);
void *AppendIndexedElementArray(IndexedElementArray *array, u32 n);
void *PushIndexedElement(IndexedElementArray *array);
void *GetIndexedElement(IndexedElementArray *array, u32 index);
void FreeIndexedElementArray(IndexedElementArray *array);
IndexedElementArray *CreateIndexedElementArray(u32 stride, u32 initialCapacity, u32 growBy);

static inline void *GetIndexedElementData(IndexedElementArray *array) {
    return array->data;
}

BOOL ResetIndexedElementCapacity(IndexedElementArray *array);

#endif
