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

/* MainLoop's own state-transition bookkeeping: g_gameStateFlags' 0x1000
 * bit means "a transition to g_nextGameStateIndex is pending" (set by every
 * MaybeRequestXxxTransition function); MainLoop then calls the old state's
 * `exit`, advances g_gameStateIndex to g_nextGameStateIndex (saving the old
 * value into g_prevGameStateIndex first), and calls the new state's
 * `init`. */
extern s16 g_gameStateIndex;
extern s32 g_gameStateFlags;
extern s16 g_nextGameStateIndex;
extern s16 g_prevGameStateIndex;

/* Level/gameplay session data (state 2's own state, MaybeInitLevelState /
 * MaybeUpdateLevelState / MaybeExitLevelState in game/LevelState.c): a
 * GameHeapAlloc'd 0x86B0-byte blob holding per-player records (0xA0 bytes
 * each, up to the count at g_levelData[0xC]) plus camera/render/audio
 * scratch fields - allocated in MaybeInitLevelState, freed in
 * MaybeExitLevelState. Confirmed via MWCC's addressing-mode codegen (a
 * struct-typed array subscript is what makes indexed accesses match
 * retail's plain immediate-offset load/store - see
 * kero_indexed_load_store_plateau memory) that the per-player array
 * starts at g_levelData+0 (index 0's own record occupies the same bytes
 * that also hold the header-looking count/index fields at +0xC/+0xE -
 * exact relationship between the "header" and the array not yet
 * resolved, only the 3 fields below are individually confirmed). Only
 * 3 per-player fields confirmed so far. */
typedef struct PlayerRecord {
    u8 pad_0x00[0x92];
    u8 field0x92;
    u8 pad_0x93[0x94 - 0x92 - 1];
    u8 field0x94;
    u8 pad_0x95[0x9C - 0x94 - 1];
    s32 field0x9C;
    u8 pad_0xA0[0xA0 - 0x9C - 4];
} PlayerRecord;

extern void* g_levelData;

/* Small persistent struct carrying stage-select input into
 * MaybeInitLevelState (bytes 0/1) and receiving each player's final
 * position/rotation/customization + placement once MaybeExitLevelState
 * tears the level down - a level-transition parameter/results block shared
 * across state transitions, not itself part of g_levelData's blob. */
extern u8 g_levelTransitionParams[0xAC];

#endif
