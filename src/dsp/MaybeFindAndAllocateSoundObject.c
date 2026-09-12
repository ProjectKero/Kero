#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeFindAndAllocateSoundObject.h"
#include "game/SoundCriticalSection.h"

/* lbl_8028C7C0 is a real, up-to-128-entry (0x600 / 0xC) table of registered
 * "sound bank" descriptors - confirmed via this function's own disasm, not
 * previously understood (game/ResetDebugMarkerEventState.c's own comment
 * documents a SEPARATE, debug-marker-only caller of the sibling
 * fn_8011467C that zeroes lbl_8029C678, this table's own entry count -
 * unrelated to this function's real sound-bank-lookup role). Each 0xC-byte
 * entry is {0x0: descriptor pointer, 0x4: unknown/unread here, 0x8: record
 * base pointer}; the descriptor itself has a u16 "bank name id" at +0x4
 * (compared against `arg0`), a u16 flag at +0x6 (must be 0), and 3 s32
 * byte-offsets at +0x1C/+0x20/+0x24 - added to the entry's own record-base
 * pointer to get, respectively, the bank's 2 "note name" tables (the same
 * arg0/arg1 dsp/MaybeAllocateSoundObject.c's own header comment already
 * documents) and its 0x54-stride "note" records array (0xFFFF-id
 * terminated, each record's own u16 id at +0x0 compared against `arg1`).
 *
 * RESOLVED 2026-09-11: `arg3` is forwarded to MaybeAllocateSoundObject
 * completely unchanged (no offset added) as that function's own already-
 * documented `arg4` parameter - confirming game/MaybeAcquireSoundChannel.c's
 * "allocation request block" (its own entry->pad, i.e. SongBankEntry
 * offsets 0xC/0x1A/0x1C = pad offsets 0x0/0xE/0x10) really is THIS SAME
 * arg4 struct (flags word at +0x0, with per-bit fields at +0x4/+0x8/+0xC/
 * +0xE/+0x10/+0x12/+0x14/+0x18/+0x1C read by MaybeAllocateSoundObject) -
 * NOT the unrelated SoundEventExtraParams struct
 * dsp/MaybeDispatchSoundObjectEvent.c declares for its own, different
 * caller. MaybeAcquireSoundChannel's own writes (flags=4, i.e. bit 0x4 set
 * - enabling MaybeAllocateSoundObject's own `flags & 4` branch - plus 2 of
 * the very offsets that branch reads, +0xE and +0x10) land exactly inside
 * that branch's own field range, confirming the connection structurally;
 * MaybeAllocateSoundObject.c's own field WIDTHS at +0xE/+0x10 are a
 * pre-existing, separately-landed NonMatching function's own guess and not
 * independently re-verified here.
 *
 * MaybeAllocateSoundObject's own already-landed signature declares its
 * last param `s16 arg6`, but that file's own body only ever stores it
 * straight into a u16 field (M2C_FIELD(obj, u16*, 0xA) = arg6) - never
 * sign-sensitive - so declaring it `u16` in THIS file's own extern (kept
 * local, not touching that file's own definition) is at least as
 * plausible and avoids a real regression: declaring it (or this
 * function's own `arg0`) any differently-signed than its source forces
 * MWCC to insert a defensive extsh/extsb at the call boundary that
 * retail's own disasm never has - caught the hard way when an earlier
 * `s16 arg0`/`s8 arg4` signature attempt here silently changed
 * game/MaybeAcquireSoundChannel.c's own OUTER caller from raw_bytes_match
 * IDENTICAL to a real 10-diff/4-byte-size regression (an extsh appearing
 * at ITS call site) - reverted, re-verified IDENTICAL again after landing
 * on the current u16/u16/s8 combination, which keeps every boundary
 * (caller -> this function -> MaybeAllocateSoundObject) type-consistent
 * with zero extend instructions anywhere, matching retail on all 3 sides.
 */
extern s16 lbl_8029C678;
extern u8 lbl_8028C7C0[0x600];

extern u32 MaybeAllocateSoundObject(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, s8 arg5, u16 arg6);

/**
 * @note Address: 0x801150B8
 * @note Size: 0x11C
 * @note Match: 75%
 *
 * Searches lbl_8028C7C0 for the registered sound-bank descriptor whose own
 * name id (+0x4) matches `arg0`, then searches that bank's own note-records
 * array for the record whose own id matches `arg1`. On a match, allocates a
 * sound object for it via MaybeAllocateSoundObject (run under the sound
 * critical section), forwarding: the bank's 2 note-name tables, the
 * matched note record itself, `arg2` (the bank descriptor pointer
 * MaybeAllocateSoundObject's own arg3), `arg3` (the caller's allocation-
 * request block, forwarded byte-identical as MaybeAllocateSoundObject's
 * own arg4 - see this file's own top comment), `arg4`, and the original
 * (unmasked) `arg0`. Returns -1 if no bank matches `arg0`, if the matched
 * bank's own flag (+0x6) is nonzero, or if no record within the matched
 * bank matches `arg1`.
 *
 * NonMatching, 75.4% instruction match (objdiff-cli, both sides exactly
 * 0x11C bytes / 78 instructions - confirmed same instruction COUNT, not
 * just same byte count). Every remaining flagged instruction is either a
 * DIFF_ARG_MISMATCH on an otherwise-identical mnemonic/relocation (a pure
 * register-number tie-break - same field offsets 0x4/0x6/0x8/0x1C/0x20/
 * 0x24, same constants 0xC/0x54/0xFFFF/-1, same lbl_8028C7C0 relocation on
 * both sides) or an independent-instruction reordering that nets to zero
 * (every DIFF_INSERT/DIFF_DELETE pairs with an equivalent instruction
 * shifted to a different position on the other side, not a real
 * addition/removal) - confirmed by hand-reading every flagged line on both
 * sides per this project's own verification standard, not assumed from the
 * raw percentage. The one non-register difference is a single branch
 * polarity flip (retail: `bne` to a shared 2-instruction "-1" stub;
 * ours: `beq` skipping an inlined one) on the bank-descriptor flag check -
 * tried both a direct `if (flag != 0) return -1;` and the current
 * goto-to-a-single-shared-epilogue form (matching this cluster's own
 * dsp/MaybeDeactivateSoundObject.c/MaybeReleaseSoundObject.c convention,
 * which DID fix the analogous ExitSoundCriticalSection-tail duplication
 * seen in an earlier pass) - reduced real diffs from 57 to 35 but didn't
 * flip this one branch's polarity; same class of -O4 block-layout choice
 * documented project-wide, not chased further given the function's already
 * having gone through 3 real restructuring passes (43.9% -> 66.5% -> 74.2%
 * -> 75.4%).
 */
s32 MaybeFindAndAllocateSoundObject(u16 arg0, u16 arg1, s32 arg2, void *arg3, s8 arg4) {
    s32 i;
    s32 result;

    for (i = 0; i < lbl_8029C678; i++) {
        void *desc = M2C_FIELD(lbl_8028C7C0 + i * 0xC, void **, 0x0);

        if ((u16) arg0 == M2C_FIELD(desc, u16 *, 0x4)) {
            void *desc2 = M2C_FIELD(lbl_8028C7C0 + i * 0xC, void **, 0x0);

            if (M2C_FIELD(desc2, u16 *, 0x6) != 0) {
                result = -1;
                goto done;
            }
            {
                void *entry = lbl_8028C7C0 + i * 0xC;
                u8 *recordBase = M2C_FIELD(entry, u8 **, 0x8);
                u8 *slot = recordBase + M2C_FIELD(desc2, s32 *, 0x24);
                void *recordsB = recordBase + M2C_FIELD(desc2, s32 *, 0x20);
                void *recordsA = recordBase + M2C_FIELD(desc2, s32 *, 0x1C);

                for (;;) {
                    u16 id = M2C_FIELD(slot, u16 *, 0x0);

                    if (id == 0xFFFF) {
                        result = -1;
                        goto done;
                    }
                    if (id == arg1) {
                        EnterSoundCriticalSection();
                        result = (s32) MaybeAllocateSoundObject(recordsA, recordsB, slot, (void *) arg2, arg3, arg4, arg0);
                        ExitSoundCriticalSection();
                        goto done;
                    }
                    slot += 0x54;
                }
            }
        }
    }
    result = -1;

done:
    return result;
}
