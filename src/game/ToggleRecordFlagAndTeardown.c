#include <dolphin/types.h>
#include <game/GameHeap.h>
#include "game/WidgetRecord.h"
#include "game/SharedConstants.h"
#include "game/AllocWidgetRecord.h"
/* MaybePlayUISound (0x800CC5E0) is a param-discarding thunk - it always
 * calls ForwardToSndFXStartEx(0x7f, 0x40) regardless of its own incoming arguments,
 * so different call sites pass whatever they independently computed
 * (see game/MainMenuState.c's own 1-arg extern for a different caller).
 * This call site's own 2-arg (soundId, volume) shape is this same
 * historical mismatch - real signature is 1-arg (game/PlayUISound.h) -
 * kept local rather than switching to the shared header. */
extern void MaybePlayUISound(s32 soundId, f32 volume);

/**
 * @note Address: 0x800BAFC4
 * @note Size: 0xB0
 * @note Match: 100.00% (fuzzy)
 *
 * Toggles a record's 0x20 flags-bit-0x20 state. If already set: clears a
 * bit in the shared g_widgetRecordManager bitfield (index from the record's own
 * +0x15 byte) and frees the record's +0x24/+0x70 heap buffers if set.
 * If not yet set: sets flags bit 0x1000, stores default +0x60/+0x64 f32
 * fields from 2 shared constants, and fires a UI sound. Real logic
 * confirmed via ground-truth disasm; struct/field semantics unconfirmed.
 *
 * NonMatching: raw_bytes_match confirms an honest 1-instruction-position
 * gap (2 relocation-order diffs, down from the original 4 - closed half
 * by block-scoping `volume`/`soundId`/`tone` together right after the
 * `newFlags` store, matching retail's real per-value evaluation order) -
 * retail's `li r3,0x183` (soundId) still schedules ahead of the
 * `lbl_8029EDBC` FPU load where this compile keeps them in source order;
 * a pure MWCC instruction-scheduling tie-break between independent
 * GPR/FPU ops, not reachable via further reordering.
 */
void ToggleRecordFlagAndTeardown(WidgetRecord *arg0) {
    u16 flags = *(u16 *)((u8 *)arg0 + 0x20);

    if (flags & 0x20) {
        g_widgetRecordManager[1] &= ~(1 << *((u8 *)arg0 + 0x15));
        if (*(u32 *)((u8 *)arg0 + 0x24) != 0) {
            GameHeapFree(*(void **)((u8 *)arg0 + 0x24));
            *(u32 *)((u8 *)arg0 + 0x24) = 0;
        }
        if (*(u32 *)((u8 *)arg0 + 0x70) != 0) {
            if (*(s32 *)((u8 *)arg0 + 0x6C) & 1) {
                GameHeapFree(*(void **)((u8 *)arg0 + 0x70));
            }
            *(u32 *)((u8 *)arg0 + 0x70) = 0;
        }
    } else {
        u16 newFlags = flags | 0x1000;
        s32 soundId;
        f32 tone;

        *(u16 *)((u8 *)arg0 + 0x20) = newFlags;
        {
            f32 volume = lbl_8029EDBC;
            soundId = 0x183;
            tone = lbl_8029EDC8;
            *(f32 *)((u8 *)arg0 + 0x60) = volume;
            *(f32 *)((u8 *)arg0 + 0x64) = tone;
            MaybePlayUISound(soundId, volume);
        }
    }
}
