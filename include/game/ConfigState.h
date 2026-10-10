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
extern s8 g_configStateIndex;

void ResetConfigThreshold(s32 value);

/* Real body (src/game/SetConfigStateWord.c) never reads its argument, but
 * the real caller (game/KeroNatives_8002AD5C.c's
 * OpGetConfigStateWord, part of the batch-mined
 * ForwardValueToDestField0x10_N cluster's own documented "1-arg
 * getter" shape) is disasm-confirmed to set up a real r3 argument before
 * the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte just below. */
s32 GetConfigStateWord(s32 arg);

/* Real body (src/game/SetConfigStateWord.c) never reads its argument -
 * confirmed via disasm ("No argument used"). Declared with a real s32
 * parameter anyway, not void(void): both real callers (game/
 * KeroNatives_8002AD5C.c, game/
 * ResetStepTracker.c) are disasm-confirmed to set up a
 * real r3 argument before the `bl` - the same "dead-but-real parameter"
 * pattern as ApplyActorInitValue35/ReleasePoolNode/ProjectActorDecal elsewhere in
 * this project. A trivial callee body gives zero evidence about its own
 * real arg count - only the caller's confirmed register setup does. */
void ResetConfigStateByte(s32 value);

void SetConfigStateWord(s32 unused, s32 value);

/* The body never reads its argument, but the callers (TickSnake and
 * the Blizzard Monster's swirl state) set up r3 with the config word index
 * before the call: a dead-but-real parameter, as in SetConfigStateWord. */
s32 CompareConfigStateWords(s32 arg);

/* Real body (src/game/GetConfigStateWord0x4.c) never reads its argument,
 * but both real callers (game/KeroNatives_8002AD5C.c, part of
 * the batch-mined ForwardValueToDestField0x10_N cluster's own
 * documented "1-arg getter" shape) are disasm-confirmed to set up a real
 * r3 argument before the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte (game/SetConfigStateWord.h) and
 * ApplyActorInitValue35 elsewhere in this project. */
s32 GetConfigStateWord0x4(s32 arg);

void ResetConfigState(s32 a, s32 b);

/* Clears the first 0x14 bytes of g_configState. It reads no argument: the
 * stroke play and attract mode inits still pass `ctx + 0x10000`, the champion
 * init passes nothing, so the parameter list is left unspecified. */
void ClearConfigStateHead(void);

extern ConfigState g_configState;

#endif
