#ifndef _GAME_CONFIGSTATE
#define _GAME_CONFIGSTATE

#include <dolphin/types.h>

/* The 0x18-byte config-state blob (`g_configState`), used by CompareConfigStateWords,
 * GetConfigThreshold, SetConfigStateWord, DrawLevelTickQuad and ResetConfigState.
 * `threshold`/`baseline` are compared `>=` by CompareConfigStateWords when `active` is
 * nonzero; `flags`' bits 3-4 select a 2-bit preset in DrawLevelTickQuad; `word10` is a
 * plain get/set value with no other known consumer. +0x14-+0x17 is padding (declared
 * size 0x18, the last known field ends at +0x14). */
typedef struct ConfigState {
    u8 active;     /* +0x0 */
    u8 pad1;       /* +0x1 - unconfirmed */
    s8 lastCStickX; /* +0x2 - the C-stick position last frame, for the */
    s8 lastCStickY; /* +0x3   movement AccumulateLevelTickAndCStickDelta adds to threshold */
    s32 threshold; /* +0x4 */
    s32 baseline;  /* +0x8 */
    u32 flags;     /* +0xC - bits 3-4 (mask 0x18) are a 2-bit preset code, see DrawLevelTickQuad.c */
    s32 word10;    /* +0x10 */
    u8 pad14[0x18 - 0x14]; /* +0x14 - unconfirmed */
} ConfigState; /* 0x18 bytes */

/* The index the actor states pass, as the ignored argument, to the config word functions. */
extern s8 g_configStateIndex;

void ResetConfigThreshold(s32 value);

/* Real body (SetConfigStateWord) never reads its argument, but
 * the real caller (KeroNatives_8002AD5C's
 * OpGetConfigStateWord, part of the batch-mined
 * ForwardValueToDestField0x10_N cluster's own documented "1-arg
 * getter" shape) is disasm-confirmed to set up a real r3 argument before
 * the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte just below. */
s32 GetConfigStateWord(s32 arg);

/* Real body (SetConfigStateWord) never reads its argument -
 * confirmed via disasm ("No argument used"). Declared with a real s32
 * parameter anyway, not void(void): both real callers (game/
 * KeroNatives_8002AD5C.c, game/
 * ResetStepTracker) are disasm-confirmed to set up a
 * real r3 argument before the `bl` - the same "dead-but-real parameter"
 * pattern as ApplyActorInitValue35/ReleasePoolNode/ProjectActorDecal elsewhere.
 * A trivial callee body gives zero evidence about its own
 * real arg count - only the caller's confirmed register setup does. */
void ResetConfigStateByte(s32 value);

void SetConfigStateWord(s32 unused, s32 value);

/* The body never reads its argument, but the callers (TickSnake and
 * the Blizzard Monster's swirl state) set up r3 with the config word index
 * before the call: a dead-but-real parameter, as in SetConfigStateWord. */
s32 CompareConfigStateWords(s32 arg);

/* Real body (GetConfigThreshold) never reads its argument,
 * but both real callers (KeroNatives_8002AD5C, part of
 * the ForwardValueToDestField0x10_N cluster's own
 * documented "1-arg getter" shape) are disasm-confirmed to set up a real
 * r3 argument before the `bl` - same "dead-but-real parameter" pattern as
 * ResetConfigStateByte (SetConfigStateWord) and
 * ApplyActorInitValue35 elsewhere. */
s32 GetConfigThreshold(s32 arg);

void ResetConfigState(s32 a, s32 b);

/* Clears the first 0x14 bytes of g_configState. It reads no argument: the
 * stroke play and attract mode inits still pass `ctx + 0x10000`, the champion
 * init passes nothing, so the parameter list is left unspecified. */
void ClearConfigStateHead(void);

extern ConfigState g_configState;

#endif
