#ifndef GAME_FLICKERTEXTUREANIMATION_H
#define GAME_FLICKERTEXTUREANIMATION_H

#include <dolphin/types.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

/* The callback motion block (kind 26, AnimationCallback) AttachActorEffect sets
 * up for SpawnScaledActorCopy, stepped by StepFlickerTexture: the copy is
 * drawn with `texture`, which cycles through eight texture bindings while
 * its alpha flickers. */
/* Its animation state. */
typedef struct FlickerAnim {
    u16 textureIds[8];     /* 0x00 */
    u8 cursor;             /* 0x10: the next of textureIds */
    u8 pad11[3];
    f32 countdown;         /* 0x14: seconds to the next texture */
    f32 brightness;        /* 0x18: 0-1, drains and restarts at random */
} FlickerAnim;

typedef struct FlickerTextureAnimation {
    DrawItemList texture;  /* 0x00: CopyTexBindingCacheEntry fills it; tevColor0 takes the alpha */
    void *callback;        /* 0x24: AnimationCallback.callback, StepFlickerTexture */
    u8 changed;            /* 0x28: set when the texture changes */
    u8 pad29[3];
    FlickerAnim anim;      /* 0x2C */
} FlickerTextureAnimation; /* size 0x48 */

#endif
