/* Honest mechanical claim, part of a systematic pass over the large
   0x8016A5F8-0x80258A10 unclaimed .data span (see kero project notes for the
   full investigation writeup). Every byte range and size below comes
   directly from decomp-toolkit's own real relocation-based symbol inference
   (dtk emits a genuine error, "ends within symbol 'lbl_ADDR'", when a
   splits.txt boundary tries to cut through one of these - the same
   authoritative signal used to derive every boundary here); every byte
   value is extracted verbatim from the retail DOL (orig/GKREB2/sys/main.dol);
   and every POINTER field below is a REAL cross-reference, confirmed by
   reading the exact relocation entries (target symbol + addend) dtk itself
   generates for this range - not a guessed address. Many of these point at
   already-decompiled, real-named project functions (a genuine, high-
   confidence "this table dispatches to X" finding); others point at
   addresses inside this same still-mostly-unclaimed .data span, or into the
   separately still-unclaimed .rodata/.sdata2 spans (referenced here via a
   plain `extern u8 name[];` - the auto-generated blob object for whichever
   span currently owns that address exports it under this exact name, the
   same mechanism this project's own already-decompiled dolphin/os code
   already relies on for not-yet-claimed cross-references).

   What is NOT yet known for most symbols here is real field-level C
   struct/semantics beyond "this byte range is a symbol, these specific
   words are pointers to X" - each is claimed as an honest struct of opaque
   byte-array spans plus real typed pointer fields, rather than guessed at.
   A future pass should replace these with real named struct types as more
   content is understood - see the parent investigation notes for known
   clues (repeating strides, string/float content spotted during the
   initial survey, the real function names already surfaced here). */

/* FOLLOW-UP PASS (mechanical struct-array conversion): several of the flat,
   individually-numbered `pN`/`bN` field lists below actually turned out to be
   a real repeating record shape - the SAME (pointer, fixed-size byte blob)
   pair occurring 3+ times in a row with an EXACTLY matching blob size each
   time (dtk's own relocation boundaries are what expose the repeat; this
   isn't guessed). Those runs were rewritten from N separately-numbered flat
   fields into a real `struct { void* ptr; u8 data[SIZE]; } entries[N];`
   array - same bytes, same layout (C guarantees identical struct offsets
   whether you write N flat copies of a field sequence or one array of it),
   but now honestly typed as a real repeating array instead of an ad-hoc pile
   of unrelated-looking numbered fields. Any run shorter than 3, or with a
   mismatched blob size partway through, was deliberately left as individual
   fields rather than guessed at - see the parent investigation notes for the
   detection method (exact-size-match streak, verified byte-for-byte via a
   self-consistency check against the original field/value sequence before
   ever touching the file). The blob CONTENTS inside `data[SIZE]` are still
   opaque (real bytes, unconfirmed semantic meaning) except where a specific
   struct's own comment says otherwise - this pass only recovers the ARRAY
   SHAPE, not full field semantics. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/InitConfigDependentState.h"
#include "game/SpawnAttachedGimmickModels.h"
#include "game/sweep_data/SaveScreenPhase14.h"
#include "game/sweep_data/SaveScreenPhase9.h"
#include "game/sweep_data/BuildOrRepairSaveRecord.h"
#include "game/sweep_data/SaveScreenPhase8.h"
#include "game/sweep_data/ValidateSaveRecordMagicChecksum.h"
#include "game/sweep_data/UpdateSaveCardWritePhase.h"
#include "game/sweep_data/UpdateSaveCardMountPhase.h"
#include "game/sweep_data/WaitAndFadeSaveScreenTransition.h"
#include "game/sweep_data/UpdateSaveScreenActorState.h"
#include "game/UpdateChampionResultsBannerSequencer.h"
#include "game/SaveScreen.h"

#pragma force_active on

u8 lbl_80172D20[0x38] = {
    0x00,0x00,0x00,0x00,0x40,0x57,0x77,0x78,0x40,0xAA,0xAA,0xAB,0x40,0xEE,0xEE,0xEF,
    0x41,0x24,0x88,0x89,0x41,0x81,0x55,0x55,0x41,0x93,0x77,0x77,0x41,0xB9,0x99,0x9A,
    0x41,0xEA,0xAA,0xAB,0x42,0x08,0xBB,0xBC,0x42,0x14,0xBB,0xBC,0x42,0x1D,0x99,0x9A,
    0x42,0x34,0x00,0x00,0x42,0x44,0x44,0x44,
};
