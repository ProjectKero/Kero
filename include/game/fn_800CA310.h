#ifndef GAME_FN_800CA310
#define GAME_FN_800CA310

#include <dolphin/types.h>
#include "dolphin/vec.h"
#include "game/fn_800C99F0.h"

/*
 * Real signature confirmed via full ground-truth disasm (0x800CA310-
 * 0x800CAEE0) - the ONLY real call site (game/fn_800CAEE0.c) already had
 * `node`/`ptA`/`delta` right, but its own `outDist` (originally guessed
 * `f32 *` by analogy with game/fn_800C99F0.c's own single-float outDist)
 * is WRONG: this function writes 3 consecutive floats (a real `Vec`, the
 * ray/segment-vs-plane hit point) into it on every success path, not one
 * - confirmed by 4 separate `stw`x3 triples at 0x0/0x4/0x8(r28) across
 * this function's 4 real success paths (triangle array, quad array, and
 * both of the quad array's own sub-triangle fallback retries). Renamed
 * `outHit`/re-typed `Vec *` here and at the fn_800CAEE0.c call site to
 * match. Returns a pointer to the winning GroundProbePlaneRecord (game/
 * fn_800C99F0.h), or NULL if no candidate's ray/segment intersects its
 * plane within range and inside its shape.
 */
GroundProbePlaneRecord *fn_800CA310(void *node, Vec *ptA, Vec *delta, Vec *outHit);

#endif
