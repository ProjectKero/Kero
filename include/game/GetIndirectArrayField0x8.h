#ifndef GAME_MAYBEGETINDIRECTARRAYFIELD0X8
#define GAME_MAYBEGETINDIRECTARRAYFIELD0X8

#include <dolphin/types.h>

s32 GetIndirectArrayField0x8(s32 index);

/* The resource-slot table base: a GameHeapAlloc'd 0xC-byte-stride array
 * built by InitResourceSlotTable, each slot holding a pointer into the
 * loaded descriptor blob (lbl_8029C178) plus load-state fields. */
extern u8 *g_resourceSlotTable;

#endif
