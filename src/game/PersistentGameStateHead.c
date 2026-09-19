#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/mtx.h>
#include "game/GameSystem.h"
#include "game/GameHeap.h"

/* Real backing storage for a 0x272C-byte .bss region (0x8026D804-
 * 0x8026FF30), the leading slice of what used to be one contiguous
 * game/PersistentGameState.c auto-blob claim. Physically split out of that
 * file (rather than just adding a 2nd splits.txt entry to the same file) so
 * dolphin/si/SIBios.c's own real Packet/Alarm/Type/TypeTime/XferTime/
 * TypeCallback/RDSTHandler/InputBufferValid/InputBuffer/InputBufferVcount
 * statics (immediately following this file's own claim, at 0x8026FF30) could
 * be reassigned to their real owning file - a splits.txt claim for one
 * source file must be one contiguous address range, so carving a range out
 * of the MIDDLE of an existing claim needs a genuine file split at both cut
 * points, not just a new entry (see kero_data_graduation_link_order_
 * constraint memory). Ecb_8026FE70 already carries an SDK-suggestive name
 * ("Event Control Block") from an earlier dtk analysis pass, kept as-is but
 * not further investigated here - it is a different subsystem than the
 * dolphin/si/SIBios.c cluster this split was made for. Every byte here is
 * zero-initialized (.bss has no initializer content to get wrong), so only
 * the SIZES need to be correct, not any guessed field layout - most objects
 * keep their raw lbl_XXXXXXXX placeholder names and plain u8[] byte-array
 * types since their real structure isn't independently confirmed.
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

u8 Ecb_8026FE70[0xC0];
u8 lbl_8026FD70[0x100];
u8 lbl_8026FC70[0x100];
u8 lbl_8026FB70[0x100];
u8 lbl_8026FB38[0x38];
void (*__atexit_funcs[64])(void);
u8 lbl_8026FA31[0x7];
/* Real name confirmed: TRK_MINNOW_DOLPHIN/Portable/GetUseSerialIO.c's
 * own extern of this exact address is the single confirmed byte in this
 * former 8-byte catch-all; the remaining 7 bytes stay an unclaimed
 * placeholder. */
u8 g_useSerialIO;
u8 lbl_8026E924[0x110C];
u8 lbl_8026D808[0x111C];
static u8 pad_06_8026D804_bss[0x4];
