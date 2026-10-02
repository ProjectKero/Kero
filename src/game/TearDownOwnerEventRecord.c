#include <dolphin/types.h>
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/TearDownOwnerEventRecord.h"

/**
 * @note Address: 0x80134AE8
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * If `ownerPtr[flag]`'s own `+0x4D8` pointer field is non-NULL, calls
 * ToggleRecordFlagAndTeardown on it and clears the field.
 */
void TearDownOwnerEventRecord(void *ownerPtr, s32 flag) {
    u8 *entry = (u8 *) ownerPtr + flag * 4;
    void *field = *(void **) (entry + 0x4D8);

    if (field != NULL) {
        ToggleRecordFlagAndTeardown(field);
        *(void **) (entry + 0x4D8) = NULL;
    }
}

#include "game/fn_80134B2C.h"
#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x80134B2C
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Given `ownerPtr[b]`'s own struct (`entry`, same +0x4D8 pointer
 * convention as this file's own TearDownOwnerEventRecord): if `entry->0x4D8` is
 * NULL, allocates a new widget record via `AllocWidgetRecord` using
 * 4 halfword params read from a table entry at `ownerPtr's own
 * +0x52C`-indexed (8-byte stride) offset base +0x4EC, storing the
 * result into `entry->0x4D8`. If that succeeds AND `ownerPtr`'s own
 * +0x4E8 callback pointer is set, invokes it with the new record as
 * its sole argument. Finally sets `ownerPtr`'s own +0x4D4 flag to 1
 * and returns `entry->0x4D8` (the record, new or pre-existing). Real
 * caller confirmed (game/ActorEventHandlerCluster_80029A40.c).
 */
void *fn_80134B2C(void *ownerPtr, s32 b) {
    u8 *base = (u8 *) ownerPtr;
    u8 *entry = base + b * 4;

    if (*(void **) (entry + 0x4d8) == NULL) {
        u16 idx = *(u16 *) (base + 0x52c);
        u8 *tableEntry = base + idx * 8 + 0x4ec;
        s32 x = *(u16 *) (tableEntry + 0);
        s32 y = *(u16 *) (tableEntry + 2);
        s32 cols = *(u16 *) (tableEntry + 4);
        s32 rows = *(u16 *) (tableEntry + 6);
        void *record = AllocWidgetRecord(x, y, cols, rows);

        *(void **) (entry + 0x4d8) = record;

        if (record != NULL) {
            void (*callback)(void *) = *(void (**)(void *)) (base + 0x4e8);

            if (callback != NULL) {
                callback(*(void **) (entry + 0x4d8));
            }
        }
    }

    *(s32 *) (base + 0x4d4) = 1;

    return *(void **) (entry + 0x4d8);
}
