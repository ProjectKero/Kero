#include <dolphin/types.h>

/* The word between UpdateRenderSlotNode's jump table and the next
 * object; split out so that jump table can own its .data range. */
u32 gap_05_80166654_data[1] = {
    0x00000000,
};
