#ifndef GAME_FN_8011BFB0
#define GAME_FN_8011BFB0

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed 2-arg (u8 bank, u8
 * note), returns a pointer to a per-voice table game/macHandleActive.c's own
 * init block reads its first byte from - disasm shows r3/r4 loaded fresh
 * immediately before the `bl`. */
u8 *inpGetChannelDefaults(u8 bank, u8 note);

#endif
