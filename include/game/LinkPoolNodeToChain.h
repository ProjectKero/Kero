#ifndef _GAME_LINKPOOLNODETOCHAIN
#define _GAME_LINKPOOLNODETOCHAIN

#include <dolphin/types.h>

struct ShapeTable;

struct ShapeRecord *LinkPoolNodeToChain(struct ShapeTable *base, s32 idx1, s32 idx2);

#endif
