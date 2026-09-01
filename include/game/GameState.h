#ifndef _GAME_GAMESTATE
#define _GAME_GAMESTATE

#include <dolphin/types.h>

/* Real Dolphin/Kero game-state dispatch table (0x80164600, size 0x114 = 23
 * entries * 0xC bytes), confirmed via disasm of MainLoop/fn_800059C0: each
 * entry is 3 function pointers (init/update/exit) for one top-level game
 * state (title, menus, gameplay, etc). Entry 22 (the last) is a sentinel
 * whose init/update/exit all point at the same address (0x80006238, itself
 * an unclaimed function right after this table's neighbor) - not a real
 * state. Call signatures are NOT confirmed to be uniform across states
 * (MainLoop calls the same update slot with 2 different argument shapes
 * depending on a still-unnamed flag, lbl_8029C06C), so these stay
 * untyped/opaque function pointers cast at each real call site rather than
 * a single typed signature - same convention as GXInit.h's other opaque
 * dispatch tables. */
typedef struct GameStateEntry {
    void* init;
    void* update;
    void* exit;
} GameStateEntry;

extern GameStateEntry g_gameStates[23];

#endif
