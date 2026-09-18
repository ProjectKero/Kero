#ifndef GAME_MAYBEBINDTEXTUREFROMNESTEDACTOREXTRADATAFIELD0X32_2
#define GAME_MAYBEBINDTEXTUREFROMNESTEDACTOREXTRADATAFIELD0X32_2

#include <dolphin/types.h>

/* Kept `void *`, not `Actor *`: this function is assigned as a generic
 * callback into an Actor's own +0x78 callback slot (game/fn_8004F478.c),
 * a uniform `s32 (*)(void *)` interface shared across many different
 * assigned functions - a real structural reason for void*, not an
 * unconverted leftover. */
s32 MaybeBindTextureFromNestedActorExtraDataField0x32_2(void *actor);

#endif
