#include <dolphin/types.h>
#include <dolphin/mtx.h>

#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/StreamBuffer.h"
#include "dolphin/os/OSMutex.h"
#include "dolphin/os/OSThread.h"

RenderState g_renderState;
PadSlot PadSlotTable[4];
StreamBuffer g_streamBuffers[4];
Mtx44 g_boneMatrices[64]; /* indexed by bone (game/BlendVertexSkinningWeights.c) */
u8 g_boneMatricesPad[0xC]; /* unreferenced: pads g_boneMatrices out to 32-byte alignment */
Vec g_animChannelOrigin;
OSMutex zoneMutex;
