#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/mtx.h>
#include "game/GameSystem.h"
#include "game/GameHeap.h"

/* Real backing storage for a 0x2BB00-byte .bss region (0x80270130-
 * 0x8029BC30), previously an unclaimed auto blob despite several of its
 * own objects already having real names/types confirmed by other files'
 * own extern declarations (PadSlotTable game/GameSystem.h,
 * g_gameHeapMutex game/GameHeap.h, lbl_8029A810 - the shared render/
 * message-channel state blob used throughout game/RenderEngine.c and
 * friends). Claiming the range here (matching those existing declared
 * types exactly) doesn't change any behavior, just gives dtk a real owner
 * for the storage. Every byte here is zero-initialized (.bss has no
 * initializer content to get wrong), so only the SIZES need to be correct,
 * not any guessed field layout - most objects keep their raw lbl_XXXXXXXX
 * placeholder names and plain u8[] byte-array types since their real
 * structure isn't independently confirmed.
 *
 * This file used to also own 0x8026D804-0x80270130 (a leading slice
 * containing __atexit_funcs, the TRK UART glue blobs, and the
 * dolphin/si/SIBios.c Packet/Alarm/Type/TypeTime/XferTime/TypeCallback/
 * RDSTHandler/InputBufferValid/InputBuffer/InputBufferVcount cluster) -
 * physically split out to game/PersistentGameStateHead.c (the
 * __atexit_funcs/TRK-glue/Ecb portion) and dolphin/si/SIBios.c itself (the
 * SI cluster, which already declared these as real typed statics) once
 * both were confirmed via objdiff-cli against real retail addresses. A
 * splits.txt claim must be one contiguous range per file, so carving a
 * claim out of the middle of what was one contiguous blob needs a genuine
 * file split at both cut points (see kero_data_graduation_link_order_
 * constraint memory), not just a 2nd splits.txt entry pointing back at this
 * same file. */

u8 lbl_8029A810[0x1420];
PadSlot PadSlotTable[4];
u8 lbl_802985C0[0x2180];
Mtx44 lbl_802975C0[64]; /* CONFIRMED via game/BlendVertexSkinningWeights.c's own boneIndex*0x40 stride (0x40 = sizeof(Mtx44)) - 64 bone matrices, same TransformPoints-style 8-psq_l/16-float row layout. 0x1000/0x40 = 64 entries exactly. */
u8 lbl_802975A8[0x18];
OSMutex g_gameHeapMutex;
u8 lbl_80297578[0x18];
u8 lbl_80297460[0x118];
