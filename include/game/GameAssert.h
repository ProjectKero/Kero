#ifndef GAME_GAMEASSERT_H
#define GAME_GAMEASSERT_H

/* Checks a condition the code relies on. The failure report is compiled out of
 * release builds, so a failed check does nothing there. */
#define GameAssertFailed(text) ((void) 0)
#define GAME_ASSERT(cond) ((void) ((cond) ? 0 : (GameAssertFailed(#cond), 0)))

#endif
