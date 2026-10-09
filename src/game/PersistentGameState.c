#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/mtx.h>
#include "game/AnimSkeleton.h"
#include "game/PersistentGameState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "doom/z_zone.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"
#include "game/StreamBuffer.h"
#include "game/CloseStreamBufferSlot.h"
#include "game/OpenDvdAudioStream.h"
#include "game/SeekStreamBufferSlot.h"

/* Game .bss 0x80297590-0x8029BC30, defined in reverse address order
 * (MWCC emits .bss in reverse declaration order). */

RenderState g_renderState;
PadSlot PadSlotTable[4];
StreamBuffer g_streamBuffers[4];
Mtx44 g_boneMatrices[64]; /* CONFIRMED via game/BlendVertexSkinningWeights.c's own boneIndex*0x40 stride (0x40 = sizeof(Mtx44)) - 64 bone matrices, same TransformPoints-style 8-psq_l/16-float row layout. 0x1000/0x40 = 64 entries exactly. */
u8 g_boneMatricesPad[0xC]; /* unreferenced: pads g_boneMatrices out to 32-byte alignment */
Vec g_animChannelOrigin;
OSMutex zoneMutex;
