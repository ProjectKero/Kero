#ifndef _GAME_DRAWITEMLISTSETUP
#define _GAME_DRAWITEMLISTSETUP

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

/* Opaque forward declaration - real definition is game/DrawItemListSetup.c's
 * own local DrawItemList (only a pointer to it is needed here). */
typedef struct DrawItemList DrawItemList;
struct DrawItemRecord;

void fn_80130930(RenderState *rs, DrawItemList *list);
s32 fn_8013148C(RenderState *rs, s32 itemIndex, struct DrawItemRecord *item, s16 texGenId, DrawItemList *list);

#endif
