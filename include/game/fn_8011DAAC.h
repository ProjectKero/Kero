#ifndef GAME_FN_8011DAAC
#define GAME_FN_8011DAAC

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Real signature ground-truth-confirmed via game/macHandleActive.c's own disasm audit of this, its sole confirmed call site. */
void hwSetPolyPhaseFilter(u8 slot, u8 arg1);

#endif
