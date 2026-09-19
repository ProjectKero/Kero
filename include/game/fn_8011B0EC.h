#ifndef GAME_FN_8011B0EC
#define GAME_FN_8011B0EC

#include <dolphin/types.h>

/* pose: a flat 12-float {f32 rot[9]; f32 pos[3];} block - NOT a standard
 * Dolphin row-major Mtx (translation stored as its own trailing 3-float
 * block after the 3x3 rotation, not interleaved as a 4th column per row).
 * out = pose.rot * point + pose.pos. */
void fn_8011B0EC(f32 *pose, f32 *point, f32 *out);

/* Normalizes `vec` in place by dividing each component by its own real
 * length (computed via a 3x Newton-Raphson-refined frsqrte, scalar not
 * paired-single - a different idiom than game/ComputeNormalizedDelta.c's
 * own paired-single version, same underlying math). Below a small
 * epsilon, uses the raw squared length as the divisor instead (a cheap
 * degenerate-case fallback, not a proper normalize). */
void fn_8011B198(f32 *vec);

#endif
