#ifndef GAME_INSERTSLOTRECORDFREELISTNODE
#define GAME_INSERTSLOTRECORDFREELISTNODE

#include <dolphin/types.h>

/* Confirmed 2-arg via game/AllocAndInitSlotRecord.c's own disasm (0x80111aac-
 * 0x80111ab4): r3=rec, r4=arg12, both freshly set immediately before the
 * `bl`. `arg1` declared as the natural register width (`u32`, not `u8`)
 * even though the caller only ever passes an already-narrow byte value -
 * this function only ever tests it against 0, never stores it narrow,
 * and retail's own disasm has no masking instruction on entry; a `u8`
 * declaration here forces a spurious `clrlwi.` retail doesn't have (see
 * game/InsertSlotRecordFreelistNode.c's own doc comment). Return sentinel-checked as a
 * 16-bit -1. */
s32 InsertSlotRecordFreelistNode(void *ctx, u32 arg1);

#endif
