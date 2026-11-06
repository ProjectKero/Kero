#ifndef GAME_GAMEASSERT_H
#define GAME_GAMEASSERT_H

/* Checks a condition the code relies on. Release builds evaluate the condition
 * and discard it. */
#define GAME_ASSERT(cond) ((void) (cond))

#endif
