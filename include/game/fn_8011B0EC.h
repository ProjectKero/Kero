#ifndef GAME_FN_8011B0EC
#define GAME_FN_8011B0EC

#include <dolphin/types.h>
#include "game/Pose.h"

/* out = pose->rot * point + pose->pos - see game/Pose.h for the real
 * struct shape. */
void salApplyMatrix(Pose *pose, f32 *point, f32 *out);

/* Normalizes `vec` in place by dividing each component by its own real
 * length (computed via a 3x Newton-Raphson-refined frsqrte, scalar not
 * paired-single - a different idiom than game/ComputeNormalizedDelta.c's
 * own paired-single version, same underlying math). Below a small
 * epsilon, uses the raw squared length as the divisor instead (a cheap
 * degenerate-case fallback, not a proper normalize). */
void salNormalizeVector(f32 *vec);

#endif
