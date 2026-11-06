/* Port overlay: Aurora's mtx.h plus the types Kero's SDK headers add. */
#ifndef KERO_PORT_DOLPHIN_MTX_H
#define KERO_PORT_DOLPHIN_MTX_H
#include_next <dolphin/mtx.h>

typedef f32 Mtx33[3][3];
typedef f32 (*Mtx3P)[3];
#endif
