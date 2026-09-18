#include <dolphin/types.h>
#include <game/PlayUISound.h>

/* Real retail .sdata2 float constants (still-unclaimed globals) - referenced
 * here by name instead of as C float literals so MWCC emits the SAME
 * existing @sda2-relative loads retail uses, rather than allocating brand
 * new literal-pool constants (which would grow .sdata2 and shift every
 * address after it). */
extern f32 lbl_8029EDE0; /* 1.0f - "openness" grow-clamp ceiling */
extern f32 lbl_8029EDE4; /* 0.0f - "openness" shrink-clamp floor */
extern f32 lbl_8029EDFC; /* 2.0f - grow/shrink rate multiplier */

/* "Is this record still valid" callback signature - see the +0x30 field
 * comment below. */
typedef s32 (*RecordValidateFn)(void *record, s32 op, s32 flags);

/**
 * @note Address: 0x800BC168
 * @note Size: 0x2E8
 * @note Match: 91.18% (fuzzy)
 *
 * Per-record update step for the "pad-trigger"/popup-handle record array
 * reachable via the shared manager blob at lbl_8029C190 (see
 * game/OSInternalStateGap1a.c) - called once per active record by
 * game/UpdateActivePadTriggerPopupRecords.c, and shares `record`'s own offset layout with
 * game/ReleasePadTriggerPopupRecord.c's `handle` parameter (both read/write the exact same
 * +0x28/+0x2A/+0x30 fields at the same offsets, confirmed via disasm
 * cross-check). Real struct/field count not fully confirmed - left as raw
 * offset casts. Record size is fixed at 0x104 bytes (see ReleasePadTriggerPopupRecord.c's
 * own magic-number divide by that constant, and UpdateActivePadTriggerPopupRecords.c's own
 * `+= 0x104` array stride).
 *
 * Drives a growing/shrinking 0..1 "openness" value at +0x20 (rate at
 * +0x24, applied at 2x/frame either direction) based on flag bits 0x1/0x4
 * (grow) or 0x2/0x8 (shrink) in the +0x28 flags word; once fully open
 * (+0x20 clamps to 1.0f) clears the grow bits, and once fully closed
 * (+0x20 clamps to 0.0f) clears the shrink bits and sets flag bit 0x10 -
 * UpdateActivePadTriggerPopupRecords.c reads that bit right after this call to retire/deactivate
 * the record's own slot in the shared active-mask.
 *
 * Runs an optional "is this record still valid" callback at +0x30 (called
 * as `(*cb)(record, 2, flags)`) gated on flag bit 0x8 of the +0x2A word,
 * returning early if the callback reports failure (nonzero).
 *
 * The remainder only runs once +0x20 has reached 1.0f (fully open) and
 * flag bits 0x9000 are both clear: it scans a short array of up to
 * `*(u8*)(record+0xC)` 0xC-byte entries at +0x44 (each with a flags byte
 * at +4) for the first entry whose +4 bit 0x8 is clear - a "cursor"
 * position. `flags & 0x220004` moves that cursor forward and
 * `flags & 0x110008` moves it backward, in each case skipping any entries
 * whose own +4 bits 0x1/0x4 are set, clearing bit 0x8 on the old cursor
 * entry and setting it on the new one (UI sound 0x177). `flags & 0x200`
 * resets +0x38 to -1 (UI sound 0x17B, only if flags bit 0x2000 was set);
 * `flags & 0x100` instead sets +0x38 from the cursor entry's own +6 u16
 * field (UI sound 0x178). Finally, if the +0x28 word's top 2 bits
 * (0xC000) are both set, forces bit 0x2 on too.
 */
void fn_800BC168(void *record, s32 flags, f32 dt) {
    u8 *rec = (u8 *)record;
    s32 sound;
    u16 flags28;
    u8 count;
    u8 *entry;
    s32 index;
    s32 i;

    sound = -1;
    flags28 = *(u16 *)(rec + 0x28);
    if (flags28 & 5) {
        *(f32 *)(rec + 0x20) = (lbl_8029EDFC * (*(f32 *)(rec + 0x24) * dt)) + *(f32 *)(rec + 0x20);
        if (*(f32 *)(rec + 0x20) >= lbl_8029EDE0) {
            *(u16 *)(rec + 0x28) &= ~5;
            *(f32 *)(rec + 0x20) = lbl_8029EDE0;
        }
    } else if (flags28 & 0xA) {
        *(f32 *)(rec + 0x20) = *(f32 *)(rec + 0x20) - (lbl_8029EDFC * (*(f32 *)(rec + 0x24) * dt));
        if (*(f32 *)(rec + 0x20) < lbl_8029EDE4) {
            *(u16 *)(rec + 0x28) &= ~0xA;
            *(u16 *)(rec + 0x28) |= 0x10;
            *(f32 *)(rec + 0x20) = lbl_8029EDE4;
        }
    }

    *(f32 *)(rec + 0x3C) += dt;

    if (*(u16 *)(rec + 0x2A) & 8) {
        RecordValidateFn cb = *(RecordValidateFn *)(rec + 0x30);
        if ((*cb)(record, 2, flags) != 0) {
            return;
        }
    }

    {
        count = *(u8 *)(rec + 0xC);
        entry = rec + 0x44;
        index = 0;
        for (i = count; i > 0; i--) {
            if (*(entry + 4) & 8) {
                break;
            }
            entry += 0xC;
            index++;
        }

        if (index < *(u8 *)(rec + 0xC) && !(*(f32 *)(rec + 0x20) < lbl_8029EDE0)) {
            if (*(u16 *)(rec + 0x28) & 0x9000) {
                return;
            }

            if (flags & 0x220004) {
                s32 next = index + 1;
                u8 *nextEntry = rec + next * 0xC;
                while (next < *(u8 *)(rec + 0xC) && (*(nextEntry + 0x48) & 5)) {
                    nextEntry += 0xC;
                    next++;
                }
                if (next < *(u8 *)(rec + 0xC)) {
                    sound = 0x177;
                    *(entry + 4) &= ~8;
                    *(nextEntry + 0x48) |= 8;
                }
            } else if (flags & 0x110008) {
                s32 prev = index - 1;
                u8 *prevEntry = rec + prev * 0xC;
                while (prev >= 0 && (*(prevEntry + 0x48) & 5)) {
                    prevEntry -= 0xC;
                    prev--;
                }
                if (prev >= 0) {
                    sound = 0x177;
                    *(entry + 4) &= ~8;
                    *(prevEntry + 0x48) |= 8;
                }
            }

            if (flags & 0x200) {
                if (*(u16 *)(rec + 0x28) & 0x2000) {
                    sound = 0x17B;
                    *(u16 *)(rec + 0x38) = -1;
                    *(u16 *)(rec + 0x28) |= 0x8000;
                }
            } else if (flags & 0x100) {
                u8 c2 = *(u8 *)(rec + 0xC);
                u8 *e2 = rec + 0x44;
                for (i = c2; i > 0; i--) {
                    if (*(e2 + 4) & 8) {
                        break;
                    }
                    e2 += 0xC;
                }
                sound = 0x178;
                *(u16 *)(rec + 0x38) = *(u16 *)(e2 + 6);
                *(u16 *)(rec + 0x28) |= 0x8000;
            }

            if ((*(u16 *)(rec + 0x28) & 0xC000) == 0xC000) {
                *(u16 *)(rec + 0x28) |= 2;
            }

            if (sound >= 0) {
                MaybePlayUISound(sound);
            }
        }
    }
}
