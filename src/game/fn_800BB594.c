#include <dolphin/types.h>
#include "game/fn_800BB594.h"
#include "game/GameHeap.h"
#include "game/GameState.h"

/* The shared resource-load-record manager blob - see
 * game/ResetResourceRecordManager.c's own extern comment for the
 * allocation-time layout (a `u8 count` header at +0, an active-record
 * bitset byte at +1, a cached resource-slot pointer at +4, `count`
 * fixed-stride 0xD0-byte records nominally starting at +0x10). This
 * function (like game/ResetResourceRecordManager.c's own release loop and
 * game/FreeAllWidgetRecords.c, both confirmed via the same ground-truth disasm
 * cross-check) instead walks records starting at the manager pointer
 * itself with 0-based stride 0xD0 - i.e. its own `record + 0xNN` field
 * offsets read 0x10 lower than ResetResourceRecordManager.c's own
 * `record + 0x10 + 0xNN` framing for what is numerically the same byte.
 */
extern u8 *lbl_8029C188;

extern const f32 lbl_8029EDA0; /* 1.0f - real value confirmed via direct DOL float read; the "phase reached the end" threshold, also used to snap the phase back to a fixed reset value */
extern const f32 lbl_8029EDC8; /* 2.0f - real value confirmed via direct DOL float read; per-frame phase-accumulation rate multiplier - a different, unrelated pooled use of this same literal than game/ToggleRecordFlagAndTeardown.c's own "tone" field */

/* Per-record "apply flags/dt" step, called on the record's own +0x10
 * sub-struct - see game/AdvanceMessageTypewriter.c's own doc comment for
 * the full writeup (a message/text-box "reveal one more character"
 * typewriter step). */
extern void AdvanceMessageTypewriter(void *arg0, s32 flags, f32 dt);

/**
 * @note Address: 0x800BB594
 * @note Size: 0x1F4
 * @note Match: 84.2% fuzzy
 *
 * Per-frame driver for every currently-active record reachable via the
 * shared resource-load-record manager blob lbl_8029C188 (see
 * game/ResetResourceRecordManager.c's own top comment for the manager
 * layout). Does nothing if the manager hasn't been allocated yet.
 *
 * Otherwise, for each bit set in the manager's own active-record bitmask
 * byte (+1), for that record:
 *   - if the record's own +0x7C flags word has bit 0x8 set, calls a
 *     per-record function pointer at +0x84 with (record+0x10, 2, the
 *     caller's own `dt` reinterpreted as a raw u32 bit pattern rather than
 *     passed as a real float - confirmed via ground-truth disasm, the
 *     callback's own real 3rd-parameter type is an integer, not f32); if
 *     that call returns non-zero, this record is done for this pass;
 *   - otherwise, if the record has no +0x34 buffer allocated yet, this
 *     record is also done for this pass;
 *   - otherwise, if the record's own +0x30 flags word has either of bits
 *     0x1000/0x2000 set: advances a 0..1 "phase" float at +0x70 by
 *     `2.0f * (record's own +0x74 rate) * dt` per call (snapping straight
 *     to 1.0f instead whenever the current game state is 0x11); once
 *     phase reaches >= 1.0f:
 *       - if +0x30 bit 0x1000 is also set, retires the record entirely -
 *         clears its bit (indexed by its own +0x25 byte) out of the
 *         manager's own bitmask and frees its +0x34/+0x80 heap buffers
 *         (+0x80 only when its own +0x7C bit 0 is set) - the exact same
 *         teardown idiom as game/ResetResourceRecordManager.c's own
 *         release loop;
 *       - otherwise just clears +0x30 bits 0x1000/0x2000;
 *       - either way (except the retire case, which skips straight to the
 *         next record), resets a +0x32 countdown counter back to 0;
 *   - otherwise (neither 0x1000 nor 0x2000 set in +0x30): counts the same
 *     +0x32 countdown counter down by 1 per call (clamped at 0, signed
 *     16-bit) while it's still positive; once it reaches 0, and only once
 *     +0x40 or +0x44 is non-NULL: sets +0x30 bit 0x2 (only when +0x30 bit
 *     0x4000 is clear AND the caller's own `flags & 0x240` is non-zero),
 *     then unconditionally calls AdvanceMessageTypewriter(record+0x10, flags, dt).
 *
 * Struct/field semantics unconfirmed beyond what
 * game/ResetResourceRecordManager.c already established (+0x25 slot
 * index, +0x34/+0x80 heap buffers, +0x7C flags) - left as raw offset
 * casts, same as that file and game/FreeRecordHeapBuffers.c/
 * game/ToggleRecordFlagAndTeardown.c.
 *
 * NonMatching (496/500 bytes; every branch target/callee/relocation
 * confirmed correct via ground-truth disasm and raw_bytes_match, register
 * allocation matches retail's exactly): the only remaining diff is the
 * `+0x32` countdown counter's own initial zero-check - retail emits a
 * plain `lha`+`cmpwi` pair there, this compiles to `lha`+`extsh.`
 * instead (semantically identical - both just test the same freshly
 * loaded signed 16-bit value against 0), one instruction (4 bytes)
 * short. Tried both branch directions (`== 0`/`!= 0`), a named local vs.
 * a direct pointer-dereference comparison, and re-deriving the
 * decremented value via a fresh load instead of reusing the same local -
 * MWCC picks `extsh.` every time for this exact shape. A genetic
 * decomp-permuter run (500+ evaluated candidates) also plateaued without
 * closing it - a real MWCC instruction-selection tie-break, not chased
 * further.
 */
void fn_800BB594(s32 flags, f32 dt) {
    u8 *record = lbl_8029C188;

    if (record != NULL) {
        s32 localMask = record[1];
        s32 i;
        s32 flagsGate = flags & 0x240;

        for (i = 0; localMask != 0; record += 0xD0, i++) {
            s32 bit = 1 << i;
            f32 localDt;
            u16 recordFlags;

            if (!(localMask & bit)) {
                continue;
            }
            localMask &= ~bit;
            localDt = dt;

            if (*(u32 *) (record + 0x7c) & 0x8) {
                s32 (*tickFn)(void *, s32, u32) = *(void **) (record + 0x84);
                if (tickFn(record + 0x10, 2, *(u32 *) &localDt) != 0) {
                    continue;
                }
            }

            if (*(void **) (record + 0x34) == NULL) {
                continue;
            }

            recordFlags = *(u16 *) (record + 0x30);

            if (recordFlags & 0x3000) {
                f32 rate = *(f32 *) (record + 0x74);
                f32 rateDt = rate * localDt;
                f32 phase = *(f32 *) (record + 0x70);

                phase = lbl_8029EDC8 * rateDt + phase;
                *(f32 *) (record + 0x70) = phase;

                if (g_gameStateIndex == 0x11) {
                    *(f32 *) (record + 0x70) = lbl_8029EDA0;
                }

                if (*(f32 *) (record + 0x70) >= lbl_8029EDA0) {
                    if (recordFlags & 0x1000) {
                        u8 slotIndex = *(record + 0x25);

                        lbl_8029C188[1] &= ~(1 << slotIndex);

                        if (*(void **) (record + 0x34) != NULL) {
                            GameHeapFree(*(void **) (record + 0x34));
                            *(void **) (record + 0x34) = NULL;
                        }
                        if (*(void **) (record + 0x80) != NULL) {
                            if (*(s32 *) (record + 0x7c) & 1) {
                                GameHeapFree(*(void **) (record + 0x80));
                            }
                            *(void **) (record + 0x80) = NULL;
                        }
                        continue;
                    }
                    *(u16 *) (record + 0x30) = recordFlags & ~0x3000;
                }
                *(u16 *) (record + 0x32) = 0;
            } else {
                if (*(s16 *) (record + 0x32) == 0) {
                    if (*(void **) (record + 0x40) != NULL || *(void **) (record + 0x44) != NULL) {
                        if (!(recordFlags & 0x4000) && flagsGate != 0) {
                            *(u16 *) (record + 0x30) |= 0x2;
                        }
                        AdvanceMessageTypewriter(record + 0x10, flags, localDt);
                    }
                } else {
                    s16 counter = *(s16 *) (record + 0x32) - 1;

                    *(s16 *) (record + 0x32) = counter;
                    if (counter < 0) {
                        *(s16 *) (record + 0x32) = 0;
                    }
                }
            }
        }
    }
}
