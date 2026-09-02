#ifndef _GAME_SLOTRECORD
#define _GAME_SLOTRECORD

#include <dolphin/types.h>

/* Real struct type for the array pointed to by g_slotRecords (stride 0xF4,
 * confirmed via MWCC's addressing-mode codegen - a struct-typed array
 * subscript is what makes the compiler emit retail's plain immediate-offset
 * load/store instead of an indexed one, meaning retail's own source really
 * did declare this as a typed struct array, not raw pointer arithmetic; see
 * kero_indexed_load_store_plateau memory). Only 5 fields confirmed so far -
 * everything else is unnamed padding until a use is found. */
typedef struct SlotRecord {
    u8 pad_0x00[0x1C];
    s32 field0x1C;
    u8 pad_0x20[0x70 - 0x1C - 4];
    u16 field0x70;
    u8 pad_0x72[0x90 - 0x70 - 2];
    u8 field0x90;
    u8 pad_0x91[0x9C - 0x90 - 1];
    u8 field0x9C;
    u8 pad_0x9D[0xA0 - 0x9C - 1];
    s8 field0xA0;
    u8 pad_0xA1[0xF4 - 0xA0 - 1];
} SlotRecord;

extern SlotRecord *g_slotRecords;

#endif
