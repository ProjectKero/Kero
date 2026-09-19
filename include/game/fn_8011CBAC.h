#ifndef GAME_FN_8011CBAC
#define GAME_FN_8011CBAC

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed 2-arg via game/
 * macHandleActive.c's own disasm audit (r3=ctx, r4=0, neither touched between
 * function entry and the `bl`). */
void fn_8011CBAC(void *ctx, s32 arg1);

#endif
