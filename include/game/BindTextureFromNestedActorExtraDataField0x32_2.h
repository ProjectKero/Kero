#ifndef GAME_BINDTEXTUREFROMNESTEDACTOREXTRADATAFIELD0X32_2
#define GAME_BINDTEXTUREFROMNESTEDACTOREXTRADATAFIELD0X32_2

#include <dolphin/types.h>
#include "game/Actor.h"

/* Kept `void *`, not `Actor *`: this function is assigned as a generic
 * callback into an Actor's own +0x78 callback slot (game/LinkActorPair.c),
 * a uniform `s32 (*)(void *)` interface shared across many different
 * assigned functions - a real structural reason for void*, not an
 * unconverted leftover. */
BOOL BindTextureFromNestedActorExtraDataField0x32_2(Actor *node, void *item);

#endif
