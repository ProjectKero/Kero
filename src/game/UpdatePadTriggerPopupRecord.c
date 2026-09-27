#include <dolphin/types.h>
#include <game/PlayUISound.h>
#include "game/PadTriggerPopupManager.h"

/* Real retail .sdata2 float constants (still-unclaimed globals) - referenced
 * here by name instead of as C float literals so MWCC emits the SAME
 * existing @sda2-relative loads retail uses, rather than allocating brand
 * new literal-pool constants (which would grow .sdata2 and shift every
 * address after it). */
extern const f32 lbl_8029EDE0; /* 1.0f - "openness" grow-clamp ceiling */
extern const f32 lbl_8029EDE4; /* 0.0f - "openness" shrink-clamp floor */
extern const f32 lbl_8029EDFC; /* 2.0f - grow/shrink rate multiplier */

/**
 * @note Address: 0x800BC168
 * @note Size: 0x2E8
 *
 * One frame of a popup: opens or closes it (clearing the opening bits once
 * fully open, and setting flags bit 0x10 once fully closed), then, once it
 * is fully open and unanswered, moves the highlight to the next or
 * previous enabled item and handles cancel (0x200, if cancellable) and
 * confirm (0x100), playing the matching UI sound.
 *
 * NonMatching: retail reaches the input handling through `beq; b` where
 * this build emits a single inverted branch, 4 bytes shorter.
 */
void UpdatePadTriggerPopupRecord(PadTriggerPopupRecord *record, s32 buttons, f32 dt) {
    s32 sound;
    u16 flags;
    u8 count;
    PadTriggerPopupItem *entry;
    s32 index;
    s32 i;

    sound = -1;
    flags = record->flags;
    if (flags & 5) {
        record->openness = (lbl_8029EDFC * (record->openRate * dt)) + record->openness;
        if (record->openness >= lbl_8029EDE0) {
            record->flags &= ~5;
            record->openness = lbl_8029EDE0;
        }
    } else if (flags & 0xA) {
        record->openness = record->openness - (lbl_8029EDFC * (record->openRate * dt));
        if (record->openness < lbl_8029EDE4) {
            record->flags &= ~0xA;
            record->flags |= 0x10;
            record->openness = lbl_8029EDE4;
        }
    }

    record->elapsed += dt;

    if (record->flags2 & 8) {
        if (record->callback(record, 2, buttons) != 0) {
            return;
        }
    }

    {
        count = record->itemCount;
        entry = record->items;
        index = 0;
        for (i = count; i > 0; i--) {
            if (entry->flags & 8) {
                break;
            }
            entry++;
            index++;
        }

        if (index < record->itemCount && !(record->openness < lbl_8029EDE0)
            && !(record->flags & 0x9000)) {
            if (buttons & 0x220004) {
                s32 next = index + 1;

                while (next < record->itemCount && (record->items[next].flags & 5)) {
                    next++;
                }
                if (next < record->itemCount) {
                    sound = 0x177;
                    entry->flags &= ~8;
                    record->items[next].flags |= 8;
                }
            } else if (buttons & 0x110008) {
                s32 prev = index - 1;

                while (prev >= 0 && (record->items[prev].flags & 5)) {
                    prev--;
                }
                if (prev >= 0) {
                    sound = 0x177;
                    entry->flags &= ~8;
                    record->items[prev].flags |= 8;
                }
            }

            if (buttons & 0x200) {
                if (record->flags & 0x2000) {
                    sound = 0x17B;
                    record->result = -1;
                    record->flags |= 0x8000;
                }
            } else if (buttons & 0x100) {
                u8 c2 = record->itemCount;
                PadTriggerPopupItem *e2 = record->items;

                for (i = c2; i > 0; i--) {
                    if (e2->flags & 8) {
                        break;
                    }
                    e2++;
                }
                sound = 0x178;
                record->result = e2->id;
                record->flags |= 0x8000;
            }

            if ((record->flags & 0xC000) == 0xC000) {
                record->flags |= 2;
            }

            if (sound >= 0) {
                PlayUISound(sound);
            }
        }
    }
}
