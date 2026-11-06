#ifndef GAME_KEROASSERT_H
#define GAME_KEROASSERT_H

/* Checks a condition the code relies on. Release builds evaluate the condition
 * and discard it. */
#define KERO_ASSERT(cond) ((void) (cond))

#endif
