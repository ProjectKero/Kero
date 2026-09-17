#ifndef GAME_FN_80112098
#define GAME_FN_80112098

#include <dolphin/types.h>

/* Still unclaimed (no .c definition yet). Confirmed 2-arg via game/
 * fn_801117B4.c's own disasm (0x80111aac-0x80111ab4): r3=rec, r4=arg12,
 * both freshly set immediately before the `bl`. Return sentinel-checked
 * as a 16-bit -1. */
s32 fn_80112098(void *ctx, u8 arg1);

#endif
