#ifndef _GAME_CONFIGSTATE
#define _GAME_CONFIGSTATE

#include <dolphin/types.h>

/* Real 0x18-byte config-state blob (`g_configState`), confirmed field-by-
 * field via disasm across game/CompareConfigStateWords.c/
 * GetConfigStateWord0x4.c/SetConfigStateWord.c/DrawLevelTickQuad.c/
 * ResetConfigState.c. `threshold`/`baseline` are compared `>=` by
 * CompareConfigStateWords when `active` is nonzero; `flags`' own bits
 * 3-4 select a 2-bit preset in DrawLevelTickQuad.c; `word10` is a plain
 * get/set value with no other confirmed consumer yet. Real struct/
 * field names otherwise unconfirmed; +0x14-+0x17 unconfirmed padding
 * (declared size 0x18, last confirmed field ends at +0x14). */
typedef struct ConfigState {
    u8 active;     /* +0x0 */
    u8 pad1[3];    /* +0x1 - unconfirmed */
    s32 threshold; /* +0x4 */
    s32 baseline;  /* +0x8 */
    u32 flags;     /* +0xC - bits 3-4 (mask 0x18) are a 2-bit preset code, see DrawLevelTickQuad.c */
    s32 word10;    /* +0x10 */
    u8 pad14[0x18 - 0x14]; /* +0x14 - unconfirmed */
} ConfigState; /* 0x18 bytes */

/* The index the actor states pass, as the ignored argument, to the config word functions. */
extern u8 g_configStateIndex;

#endif
