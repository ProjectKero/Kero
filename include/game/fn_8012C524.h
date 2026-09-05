#ifndef GAME_FN_8012C524_H
#define GAME_FN_8012C524_H

#include <dolphin/types.h>

/* Trivial store-through: *poolFirstField = wordArrayPtr. Real body:
 * src/game/sweep/sweep_8012C524.c (m2c_sweep-integrated, byte-exact;
 * name/params still generic placeholders - not independently understood
 * yet, see kero_sweep_file_graduation memory). */
void fn_8012C524(s32 *poolFirstField, s32 wordArrayPtr);

#endif
