#include <dolphin/types.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/IndexedElementArray.h"

/**
 * @note Address: 0x8012F23C
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the index of `element` in `array`, or -1 if it isn't one of its
 * elements.
 */
s32 GetIndexedElementIndex(IndexedElementArray *array, void *element) {
    u32 stride = array->stride;
    u32 base = (u32) array->data;
    s32 index = ((u32) element - base) / stride;

    if (index < 0 || (u32) index >= array->count) {
        return -1;
    }

    return index;
}

/**
 * @note Address: 0x8012F26C
 * @note Size: 0x88
 * @note Match: 100.00% (fuzzy)
 *
 * Trims `data` down to `count` elements (freeing it when empty). Returns
 * 0 only if the reallocation fails.
 */
s32 ShrinkIndexedElementArray(IndexedElementArray *array) {
    u8 *data;
    u32 count;

    count = array->count;
    if (count < array->capacity) {
        if (count == 0) {
            GameHeapFree(array->data);
            array->data = NULL;
            return 1;
        }
        data = Z_Realloc(array->data, count * array->stride);
        if (data == NULL) {
            return 0;
        }
        array->capacity = array->count;
        array->data = data;
    }
    return 1;
}

/**
 * @note Address: 0x8012F2F4
 * @note Size: 0xB0
 * @note Match: 100.00% (fuzzy)
 *
 * Raises `count` to `count` (never lowers it), growing `data` to the next
 * multiple of `growBy` elements if needed. Returns 0 only if the
 * allocation fails.
 */
s32 GrowIndexedElementArray(IndexedElementArray *array, u32 count) {
    u32 growBy;
    u32 newCapacity;
    u8 *data;

    if (count > array->count) {
        if (count > array->capacity) {
            growBy = array->growBy;
            newCapacity = (count + growBy - 1) / growBy;
            newCapacity = newCapacity * growBy;
            if (array->data != NULL) {
                data = Z_Realloc(array->data, newCapacity * array->stride);
            } else {
                data = GameHeapAlloc(newCapacity * array->stride);
            }
            if (data == NULL) {
                return 0;
            }
            array->capacity = newCapacity;
            array->data = data;
        }
        array->count = count;
    }
    return 1;
}

/**
 * @note Address: 0x8012F3A4
 * @note Size: 0xD8
 * @note Match: 100.00% (fuzzy)
 *
 * Appends `n` elements and returns the first of them (NULL if growing
 * fails).
 */
void *AppendIndexedElementArray(IndexedElementArray *array, u32 n) {
    u32 oldCount = array->count;

    if (GrowIndexedElementArray(array, oldCount + n)) {
        return array->data + array->stride * oldCount;
    }
    return NULL;
}

/**
 * @note Address: 0x8012F47C
 * @note Size: 0xA4
 * @note Match: 100.00% (fuzzy)
 *
 * Appends one element, growing `data` by `growBy` elements when it is
 * full, and returns the new element (NULL if the allocation fails).
 */
void *PushIndexedElement(IndexedElementArray *array) {
    if (array->count >= array->capacity) {
        u32 capacity = array->capacity + array->growBy;
        u8 *data;

        if (array->data != NULL) {
            data = Z_Realloc(array->data, capacity * array->stride);
        } else {
            data = GameHeapAlloc(capacity * array->stride);
        }
        if (data == NULL) {
            return NULL;
        }
        array->capacity = capacity;
        array->data = data;
    }
    return array->data + array->stride * array->count++;
}

/**
 * @note Address: 0x8012F520
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Returns element `index`, or NULL past the end. The bound check is
 * `count >= index`, so `index == count` is accepted, as in retail.
 */
void *GetIndexedElement(IndexedElementArray *array, u32 index) {
    if (array->count >= index) {
        return array->data + array->stride * index;
    }
    return NULL;
}

/**
 * @note Address: 0x8012F548
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy)
 */
void FreeIndexedElementArray(IndexedElementArray *array) {
    if (array->data != NULL) {
        GameHeapFree(array->data);
    }
    GameHeapFree(array);
}

/* Replaces `data` with room for exactly `initialCapacity` elements. */
inline BOOL ResetIndexedElementCapacity(IndexedElementArray *array) {
    if (array->capacity == array->initialCapacity) {
        return TRUE;
    }
    if (array->data != NULL) {
        GameHeapFree(array->data);
    }
    array->capacity = 0;
    if (array->initialCapacity != 0) {
        array->data = GameHeapAlloc(array->stride * array->initialCapacity);
        if (array->data == NULL) {
            return FALSE;
        }
        array->capacity = array->initialCapacity;
    } else {
        array->data = NULL;
    }
    return TRUE;
}

/**
 * @note Address: 0x8012F588
 * @note Size: 0x104
 * @note Match: 100.00% (fuzzy)
 *
 * Allocates an empty array with room for `initialCapacity` elements of
 * `stride` bytes, growing by `growBy`. Returns NULL if either allocation
 * fails.
 */
IndexedElementArray *CreateIndexedElementArray(u32 stride, u32 initialCapacity, u32 growBy) {
    IndexedElementArray *array = GameHeapAlloc(sizeof(IndexedElementArray));

    if (array != NULL) {
        memset(array, 0, sizeof(IndexedElementArray));
        array->stride = stride;
        array->initialCapacity = initialCapacity;
        array->growBy = growBy;
        array->count = 0;
        if (!ResetIndexedElementCapacity(array)) {
            GameHeapFree(array);
            array = NULL;
        }
    }
    return array;
}
