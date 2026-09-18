#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/fn_8012D7E0.h"

/* The task-manager singleton - see game/AllocTaskManager.c/game/AllocTask.c.
 * This file's 3 functions confirm the real meaning of the manager's own
 * +0x20..+0x3C fields (previously flagged "unconfirmed" in
 * AllocTaskManager.c's own comment): 8 fixed "current task" slots,
 * indexed 0-7, set by MaybeSetTaskManagerSlot and read by
 * MaybeGetTaskManagerSlotId - a completely separate mechanism from the
 * manager's own variable-length pooled task array at +0x40 (count)/
 * +0x44+ (pointers), which FreeTaskFromPool below searches.
 * Modeled as an `s32[]` (word-indexed) rather than raw byte-offset
 * casts - the exact word indices below (+8, +16, +17) are +0x20/+0x40/
 * +0x44 divided by 4, chosen because it's what let MWCC's -O4 reproduce
 * retail's real constant-offset addressing/shared-exit-block codegen
 * exactly (a byte-offset-cast version of the same logic round-tripped
 * to different, still-correct, instruction selection - see git history
 * for the byte-cast draft this replaced). */
extern void *lbl_8029C888;

/**
 * @note Address: 0x80136160
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Stores `task` into the task manager's fixed slot `slot` (one of 8 -
 * see this file's own top comment). A no-op if the manager hasn't been
 * allocated yet. TRUE 100% (raw_bytes_match, 7/7 instructions).
 * 4 `bl` callers found (0x8000D2BC inside game/LevelState.c's
 * InitLevelState - `MaybeSetTaskManagerSlot(0, fn_800B9B10(1))`,
 * plus 0x80047048/0x80094628/0x80098058, all 3 still-unclaimed raw
 * blobs that repeat the EXACT same idiom: MaybeResetActorManager, then
 * `MaybeSetTaskManagerSlot(0, fn_800B9B10(1))`, then ResetFontAtlases/
 * FreeAllWidgetRecords/fn_800BC7EC - almost certainly 3 more "top-level game
 * state init" functions sharing this same generic per-state setup
 * sequence). Every known caller passes a constant slot of 0 and the
 * SAME fn_800B9B10(1) value, suggesting slot 0 holds one shared
 * "current level/gameplay task" handle, not a per-state-specific one.
 */
void MaybeSetTaskManagerSlot(s32 slot, void *task) {
    s32 *manager = (s32 *) lbl_8029C888;

    if (manager != NULL) {
        manager[slot + 8] = (s32) task;
    }
}

/**
 * @note Address: 0x8013617C
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Reads the task manager's fixed slot `slot` (see MaybeSetTaskManagerSlot
 * above) and returns that task's own +0x4 field - a fresh AllocTask
 * object's +0x4 starts at the sentinel -1 (see game/AllocTask.c's own
 * comment), and this function lazily resolves that sentinel the first
 * time it's queried by calling the still-undecompiled `fn_8012D7E0`
 * (real 3-arg `(entry, a, b)` signature independently confirmed by
 * game/FlushMessageTextureCacheEntry.c) with `(task, 0, 0)`. Returns -1
 * if the manager isn't allocated yet or the slot's task pointer is
 * NULL. TRUE 100% (raw_bytes_match, 31/31 instructions) - retail
 * re-reads the slot's task pointer a SECOND time after the fn_8012D7E0
 * call rather than reusing the value already in hand (the "don't cache
 * a pointer field across a call" pattern seen elsewhere in this
 * project), reproduced here by re-indexing `manager[slot + 8]` again in
 * the final expression instead of reusing `task`; both early-return -1
 * paths (manager NULL, slot's task NULL) had to be merged into a single
 * `else` arm (rather than 2 separate `return -1;` statements) to get
 * MWCC to emit retail's real shared-tail-block shape. Sole `bl` caller
 * found is 0x8000D640, a still-unclaimed function right after
 * game/LevelState.c's own object (calls `MaybeGetTaskManagerSlotId(0)`
 * and feeds the result into fn_80130614, part of the
 * game/DrawEngineFlush.c draw-resource-lookup cluster - likely that
 * same still-unclaimed function is game state 2's own per-frame draw).
 */
s32 MaybeGetTaskManagerSlotId(s32 slot) {
    s32 *manager = (s32 *) lbl_8029C888;
    s32 *task;
    s32 result;

    if (manager != NULL && (task = (s32 *) manager[slot + 8]) != NULL) {
        if (task[1] == -1) {
            fn_8012D7E0(task, 0, 0);
        }
        result = ((s32 *) manager[slot + 8])[1];
    } else {
        result = -1;
    }
    return result;
}

/**
 * @note Address: 0x801361E8
 * @note Size: 0x88
 * @note Match: 100%
 *
 * The release counterpart to game/AllocTask.c's `AllocTask`: searches
 * the task manager's own pooled task-slot array (`count` at +0x40,
 * pointers starting at +0x44 - the SAME array AllocTask scans for a
 * free NULL entry) for an exact match to `task`, and if found, frees
 * it via GameHeapFree, clears that array slot to NULL, and returns
 * TRUE. Returns FALSE if the manager isn't allocated yet or `task`
 * isn't present in the pool. TRUE 100% (raw_bytes_match, 36/36
 * instructions) - retail shares one exit block between "manager NULL"
 * and "pool empty/not found", reproduced here via a single trailing
 * `return FALSE;` (no `else` branch) rather than an early return inside
 * the `if`. Sole `bl` caller found is 0x800B1D28, a still-unclaimed gap
 * right before game/InitRenderSlotFromTemplate.c's own object.
 */
BOOL FreeTaskFromPool(void *task) {
    s32 *manager = (s32 *) lbl_8029C888;
    s32 count;
    s32 i;

    if (manager != NULL) {
        count = manager[16];
        for (i = 0; i < count; i++) {
            if (task == (void *) manager[17 + i]) {
                GameHeapFree(task);
                manager[17 + i] = 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}
