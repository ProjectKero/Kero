#ifndef GAME_GASHAPONSTATERODATA_H
#define GAME_GASHAPONSTATERODATA_H

#include "game/Color4f.h"

/* InitGashaponState's .rodata constant block (kGashaponStateRodata, defined in
 * game/sweep_data/sweep_data_80143640.c). Retail addresses the whole block
 * off one base register, so it's one object here rather than separate
 * symbols. */
typedef struct GashaponStateRodata {
    u8 pad0[0xC];            /* +0x00 - all zero, no confirmed reader */
    Color4f fadeColorStart;  /* +0x0C - opaque black */
    Color4f fadeColorEnd;    /* +0x1C - transparent black */
    char name[0xC];          /* +0x2C - "gashapong", passed to SpawnSceneModel */
} GashaponStateRodata;

extern GashaponStateRodata kGashaponStateRodata;

#endif
