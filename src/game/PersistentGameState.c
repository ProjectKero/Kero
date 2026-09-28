#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/mtx.h>
#include "game/AnimSkeleton.h"
#include "game/GameSystem.h"
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"
#include "game/StreamBuffer.h"

/* Game .bss 0x80297590-0x8029BC30, defined in reverse address order
 * (MWCC emits .bss in reverse declaration order). */

RenderState g_renderState;
PadSlot PadSlotTable[4];
StreamBuffer g_streamBuffers[4];
Mtx44 lbl_802975C0[64]; /* CONFIRMED via game/BlendVertexSkinningWeights.c's own boneIndex*0x40 stride (0x40 = sizeof(Mtx44)) - 64 bone matrices, same TransformPoints-style 8-psq_l/16-float row layout. 0x1000/0x40 = 64 entries exactly. */
u8 lbl_802975B4[0xC];
Vec g_animChannelOrigin;
OSMutex g_gameHeapMutex;
