#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/mtx.h>
#include "game/GameSystem.h"
#include "game/GameHeap.h"


/* TRK storage at 0x8026D808-0x8026FA31 (.bss continues with MSL's
 * abort_exit/alloc and EXIBios storage, owned by those units).
 *
 * lbl_8026D808/lbl_8026E924 (0x111C+0x110C bytes): real ac-decomp globals
 * gWritePos/gReadPos/gReadCount/gReadBuf/gWriteBuf (dolphin_trk_glue.c),
 * used only by TRK_MINNOW_DOLPHIN/Portable/dolphin_trk_glue_2.c's
 * TRKReadUARTPoll/WriteUART1/WriteUARTFlush - see that file for the full
 * confirmed-via-disasm byte layout. Kept as raw untyped blobs HERE (rather
 * than moving the real typed globals into dolphin_trk_glue_2.c itself)
 * because retail's real compiled code computes ONE shared base address for
 * gWritePos/gReadPos/gReadCount and adds constant offsets (confirmed via
 * disasm - a single lis/addi pair reused across all 3 fields); reproducing
 * that needs a SINGLE blob symbol accessed via raw-offset casts from the far
 * side (same convention as gTRKCPUState elsewhere in this cluster), not 5
 * separate cross-TU extern globals (which forces a separate relocation per
 * field) - and moving the blob itself would split THIS file's own
 * contiguous .bss claim into 2 pieces sandwiching dolphin_trk_glue_2.c's own
 * claim, a genuine cyclic link-order dependency (confirmed via a real `dtk
 * dol split` failure attempting exactly that - same architectural class as
 * dolphin_trk_impl.c's own documented lc_base gap), not just extra
 * ceremony. */

u8 g_useSerialIO;
u8 lbl_8026E924[0x110C];
u8 lbl_8026D808[0x111C];
