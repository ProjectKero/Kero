#ifndef _GAME_FN_8011CEA0
#define _GAME_FN_8011CEA0

#include <dolphin/types.h>

/* Still unclaimed (0x8011CEA0) - large jump-table dispatcher confirmed
 * via direct disasm to take a real (ctx, index) pair (ctx is read via
 * ctx+0x1C4/0x1D0/0x121/0x122 etc in several of its own case bodies). */
u16 inpGetExCtrl(void *ctx, s32 index);

/* Real 0x40-byte .bss array (already defined as u8[0x40] in
 * game/PersistentGameState.c, indexed here as raw bytes by
 * varGet). */
extern u8 synthGlobalVariable[0x40];

#endif
