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
u8 dram_image[0x2000];
u8 dsp_task[0x60];
u8 aramStreamBuffers[0x408]; /* real 0x10-byte-stride table (64 entries = 0x400 of this 0x408 total, trailing 8 bytes unconfirmed) indexed by (u8)index - see game/aramGetStreamBufferAddress.c's own top comment */
u8 aramQueueHi[0x284];
u8 aramQueueLo[0x284];
u8 fx_lastNote[0x40];
u8 midi_lastNote[8][0x10]; /* real 8-channel x 0x10-byte-stride table, same shape as lbl_802927F0 but a separate, unrelated table - see game/inpSetMidiLastNote.c's own top comment */
u8 lbl_802949F0[0x40];
u8 fx_ctrl[0x2180];
u8 lbl_802927F0[8][0x10]; /* real 8-channel x 0x10-byte-stride table - see dsp/inpResetChannelDefaults.c's own top comment */
u8 midi_ctrl[0x4300];
u32 inpGlobalMIDIDirtyFlags[0x80];  /* real 2D bitmask table, flat-indexed as [note*16 + bank] (8 notes x 16 banks) - see game/inpSetGlobalMIDIDirtyFlag.c's own top comment */
u8 startListNum[0x700];
u8 runList[0x300];
u8 startGroup[0x400];
u8 lbl_8028D4A0[0x50];
u8 lbl_8028D3A0[0x100];
u8 dspStudio[0x5E0];
u8 gs[0x600];
u8 vs[0x950];
u8 synth_last_started[0x80];
u8 synth_last_fxstarted[0x40];
u8 lbl_8028AEB0[0xF00];
u8 lbl_8028AE90[0x20];
u8 lbl_8028AE84[0xC];
u8 lbl_8028AE78[0xC];
u8 lbl_8028AE58[0x20];
u8 dataMacSubTabmem[0x4000];
u8 dataMacMainTab[0x800];
u8 dataFXGroups[0x400];
u8 dataSmpSDirs[0x600];
u8 dataCurveTab[0x4000];
u8 dataLayerTab[0xC00];
u8 dataKeymapTab[0x800];
u8 streamInfo[0x1900];
u8 inpAuxB[0x484];
u8 lbl_8027E654[0x480];
u8 synthGlobalVariable[0x40];
u8 synthITDDefault[0x10];
u8 synthAuxBCallback[0x20];
u8 synthAuxBUser[0x20];
u8 synthAuxACallback[0x20];
u8 synthAuxAUser[0x20];
u8 synthJobTable[0x180];
u8 synthTrackVolume[0x40];
u8 synthMasterFader[0x600];
u8 synthInfo[0x214];
u8 lbl_8027D970[0x240];
u8 seqMIDIPriority[0x100];
u8 seqInstance[0xC340];
u8 seqNote[0x1400];
