#ifndef GAME_FN_8011C208
#define GAME_FN_8011C208

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed 2-arg (u8 bank, u8
 * note), returns a u8 "slot" id or 0xFF sentinel - game/macHandleActive.c's
 * own disasm audit shows r3/r4 loaded fresh immediately before the `bl`,
 * and the result compared to 0xFF. */
u8 inpGetMidiLastNote(u8 bank, u8 note);

#endif
