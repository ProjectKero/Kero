#include <dolphin/types.h>

/* The word between UpdateMotionNode's jump table and the next object;
 * split out so that jump table can own its .data range. */
u32 gap_05_80167DC4_data[1] = {
    0x00000000,
};
