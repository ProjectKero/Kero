#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/mtx.h>
#include "game/GameSystem.h"
#include "game/GameHeap.h"

/* Real backing storage for a 0x2E42C-byte .bss region (0x8026D804-
 * 0x8029BC30), previously an unclaimed auto blob despite several of its
 * own objects already having real names/types confirmed by other files'
 * own extern declarations (PadSlotTable game/GameSystem.h,
 * g_gameHeapMutex game/GameHeap.h, lbl_8029A810 - the shared render/
 * message-channel state blob used throughout game/RenderEngine.c and
 * friends, __atexit_funcs src/MSL/abort_exit.c). Claiming the range here
 * (matching those existing declared types exactly) doesn't change any
 * behavior, just gives dtk a real owner for the storage. Every byte here
 * is zero-initialized (.bss has no initializer content to get wrong), so
 * only the SIZES need to be correct, not any guessed field layout - most
 * objects keep their raw lbl_XXXXXXXX placeholder names and plain u8[]
 * byte-array types since their real structure isn't independently
 * confirmed. Ecb_8026FE70/Packet_8026FF30/TypeTime_80270050 already carry
 * SDK-suggestive names (Event Control Block / network packet / a real
 * OS type) from an earlier pass's dtk analysis, kept as-is but not
 * further investigated here.
 *
 * lbl_8026D808/lbl_8026E924 (0x111C+0x110C bytes): real ac-decomp globals
 * gWritePos/gReadPos/gReadCount/gReadBuf/gWriteBuf (dolphin_trk_glue.c),
 * used only by TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue_2.c's
 * TRKReadUARTPoll/WriteUART1/WriteUARTFlush - see that file for the full
 * confirmed-via-disasm byte layout. Kept as raw untyped blobs HERE
 * (rather than splitting this file's single .bss claim to move the real
 * typed globals into dolphin_trk_glue_2.c itself) because retail's real
 * compiled code computes ONE shared base address for gWritePos/gReadPos/
 * gReadCount and adds constant offsets (confirmed via disasm - a single
 * lis/addi pair reused across all 3 fields); reproducing that needs a
 * SINGLE blob symbol accessed via raw-offset casts from the far side
 * (same convention as gTRKCPUState elsewhere in this cluster), not 5
 * separate cross-TU extern globals (which forces a separate relocation
 * per field) - and moving the blob itself would split this file's one
 * contiguous .bss claim into 2 pieces sandwiching dolphin_trk_glue_2.c's
 * own claim, a genuine cyclic link-order dependency (confirmed via a
 * real `dtk dol split` failure attempting exactly that - same
 * architectural class as dolphin_trk_impl.c's own documented lc_base
 * gap), not just extra ceremony. */

static u8 pad_06_8026D804_bss[0x4];
u8 lbl_8026D808[0x111C];
u8 lbl_8026E924[0x110C];
u8 lbl_8026FA30[0x8];
void (*__atexit_funcs[64])(void);
u8 lbl_8026FB38[0x38];
u8 lbl_8026FB70[0x100];
u8 lbl_8026FC70[0x100];
u8 lbl_8026FD70[0x100];
u8 Ecb_8026FE70[0xC0];
u8 Packet_8026FF30[0x80];
u8 lbl_8026FFB0[0xA0];
u8 TypeTime_80270050[0x20];
u8 lbl_80270070[0x20];
u8 lbl_80270090[0x40];
u8 lbl_802700D0[0x60];
u8 lbl_80270130[0x1400];
u8 lbl_80271530[0xC340];
u8 lbl_8027D870[0x100];
u8 lbl_8027D970[0x240];
u8 lbl_8027DBB0[0x214];
u8 lbl_8027DDC4[0x600];
u8 lbl_8027E3C4[0x40];
u8 lbl_8027E404[0x180];
u8 lbl_8027E584[0x20];
u8 lbl_8027E5A4[0x20];
u8 lbl_8027E5C4[0x20];
u8 lbl_8027E5E4[0x20];
u8 lbl_8027E604[0x10];
u8 lbl_8027E614[0x40];
u8 lbl_8027E654[0x480];
u8 lbl_8027EAD4[0x484];
u8 lbl_8027EF58[0x1900];
u8 lbl_80280858[0x800];
u8 lbl_80281058[0xC00];
u8 lbl_80281C58[0x4000];
u8 lbl_80285C58[0x600];
u8 lbl_80286258[0x400];
u8 lbl_80286658[0x800];
u8 lbl_80286E58[0x4000];
u8 lbl_8028AE58[0x20];
u8 lbl_8028AE78[0xC];
u8 lbl_8028AE84[0xC];
u8 lbl_8028AE90[0x20];
u8 lbl_8028AEB0[0xF00];
u8 lbl_8028BDB0[0x40];
u8 lbl_8028BDF0[0x80];
u8 lbl_8028BE70[0x950];
u8 lbl_8028C7C0[0x600];
u8 lbl_8028CDC0[0x5E0];
u8 lbl_8028D3A0[0x100];
u8 lbl_8028D4A0[0x50];
u8 lbl_8028D4F0[0x400];
u8 lbl_8028D8F0[0x300];
u8 lbl_8028DBF0[0x700];
u8 lbl_8028E2F0[0x200];
u8 lbl_8028E4F0[0x4300];
u8 lbl_802927F0[0x80];
u8 lbl_80292870[0x2180];
u8 lbl_802949F0[0x40];
u8 lbl_80294A30[0x80];
u8 lbl_80294AB0[0x40];
u8 lbl_80294AF0[0x284];
u8 lbl_80294D74[0x284];
u8 lbl_80294FF8[0x408];
u8 lbl_80295400[0x60];
u8 lbl_80295460[0x2000];
u8 lbl_80297460[0x118];
u8 lbl_80297578[0x18];
OSMutex g_gameHeapMutex;
u8 lbl_802975A8[0x18];
Mtx44 lbl_802975C0[64]; /* CONFIRMED via game/fn_8012B604.c's own boneIndex*0x40 stride (0x40 = sizeof(Mtx44)) - 64 bone matrices, same TransformPoints-style 8-psq_l/16-float row layout. 0x1000/0x40 = 64 entries exactly. */
u8 lbl_802985C0[0x2180];
PadSlot PadSlotTable[4];
u8 lbl_8029A810[0x1420];
