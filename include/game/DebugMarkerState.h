#ifndef GAME_DEBUGMARKERSTATE_H
#define GAME_DEBUGMARKERSTATE_H

#include <dolphin/types.h>

/* Real global (.sbss, 1 byte) - gates the debug/marker-visualization
 * system (see game/InvokeMarker.c's own InvokeDebugMarkerWrapper callee, which reads
 * this same address at -0x7698(r13)); disabled by default in this
 * shipped build. */
extern u8 g_debugMarkerEnabled;

#endif
