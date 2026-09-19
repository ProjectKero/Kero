#ifndef GAME_FN_8011DA80
#define GAME_FN_8011DA80

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Real signature ground-truth-confirmed via game/macHandleActive.c's own disasm audit of this, its sole confirmed call site. */
void hwSetSRCType(u8 slot, u8 arg1);

#endif
