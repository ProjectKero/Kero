#ifndef GAME_APPENDCURVESAMPLEREF_H
#define GAME_APPENDCURVESAMPLEREF_H

#include <dolphin/types.h>
#include "game/ScaleRecord.h"

/* AppendCurveSampleRef: bounds-checked, order-preserving "append a
 * pointer" primitive - see its doc comment in src/game/ScaleRecord.c for the
 * full disasm-confirmed writeup. */
BOOL AppendCurveSampleRef(ScaleRecord *dest, void *src);

#endif
