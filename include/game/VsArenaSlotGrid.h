#ifndef GAME_VSARENASLOTGRID_H
#define GAME_VSARENASLOTGRID_H

#include <dolphin/types.h>

/* The GET READY screen's on-screen slot positions: 17 stocked item slots
 * followed by 5 picked-item review slots (widget indices +0x15/+0x6D and
 * +0x59/+0xB1 in InitVsArenaState). */
typedef struct VsArenaSlotPos {
    u16 x, y;
} VsArenaSlotPos;

extern VsArenaSlotPos lbl_80250300[22];

#endif
