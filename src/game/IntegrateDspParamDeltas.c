#include <dolphin/types.h>

/* Clamps *field to +-0x7FFFFF (2^23-1) in place. Matches retail's real
 * "store raw value, reload, conditionally overwrite" shape exactly (not
 * simplified to early returns) - the caller always writes the raw,
 * unclamped sum to *field first, then this re-reads and rewrites it. */
static void ClampFieldToS24(s32 *field) {
    s32 value = *field;
    s32 result = 0x7FFFFF;

    if (value <= 0x7FFFFF) {
        result = -0x7FFFFF;
        if (value >= -0x7FFFFF) {
            result = value;
        }
    }
    *field = result;
}

/**
 * @note Address: 0x8011598C
 * @note Size: 0x2DC
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * cosmetic naming/casts). Resets a "done"/flags byte at `voice+0xED` and
 * a counter/flags s16 at `note+0xE` (`note = *(void**)voice`), then
 * integrates up to 9 s16 deltas read from `note`'s +0x52.. +0x62 fields
 * into 9 s32 accumulator fields at `task+4.. task+0x24` (each
 * individually clamped to +-0x7FFFFF = 2^23-1, a 24-bit-magnitude fixed-
 * point range), gated by bits of a flags field at `note+0xC` for all but
 * the first 2 (always-integrated) accumulators. Exactly mirrors this
 * cluster's `task+4.. task+0x24` 9-entry accumulator array that
 * `fn_80115EC0` later feeds one-by-one to `MaybeQuantizeDspAccumulatorStep`
 * (see that file's own comment) - together this looks like "integrate 9
 * per-parameter (pitch/volume/pan/etc-style) modulation deltas for one
 * DSP voice, then quantize each into an integer step for the DSP command
 * buffer". `task`/`note`'s real struct types and field names are not
 * independently confirmed - left as raw offset casts rather than guessed
 * names, per project convention. 3 direct `bl` callers found in
 * fn_80115EC0, none yet independently identified.
 *
 * NonMatching, logic fully confirmed (37/183 instructions differ, all
 * confined to this exact same clamp pattern). `-inline auto` fully
 * inlines `ClampFieldToS24` at every one of the 9 call sites below (no
 * real `bl` anywhere in the output) and the FIRST inlined instance is
 * byte-exact with retail's real 2-branch `ble/bge X; b END` shape, but
 * every LATER instance of the identical pattern gets compiled into a
 * shorter, logically-equivalent single inverted branch (`bgt`/`blt END`)
 * instead - tried both this shared-helper form and 9 literally duplicated
 * copies with independent per-site locals (both regress identically
 * starting at the 2nd occurrence), so this isn't attackable by reshaping
 * the C source further - looks like a real MWCC -O4 branch-shape
 * optimization keyed on "already seen this exact comparison/branch
 * pattern earlier in the function", not a per-statement source choice.
 * Not pursued further without a genuinely different angle (e.g.
 * permuter).
 */
void MaybeIntegrateDspParamDeltas(void *task, void *voice) {
    void *note;

    *(s8 *) ((u8 *) voice + 0xED) = 0;
    *(s16 *) ((u8 *) *(void **) voice + 0xE) = 0;
    note = *(void **) voice;

    *(s32 *) ((u8 *) task + 4) += (s16) *(u16 *) ((u8 *) note + 0x52);
    ClampFieldToS24((s32 *) ((u8 *) task + 4));

    *(s32 *) ((u8 *) task + 8) += (s16) *(u16 *) ((u8 *) note + 0x58);
    ClampFieldToS24((s32 *) ((u8 *) task + 8));

    if (*(u16 *) ((u8 *) note + 0xC) & 4) {
        *(s32 *) ((u8 *) task + 0xC) += (s16) *(u16 *) ((u8 *) note + 0x5E);
        ClampFieldToS24((s32 *) ((u8 *) task + 0xC));
    }

    if (*(u16 *) ((u8 *) note + 0xC) & 1) {
        *(s32 *) ((u8 *) task + 0x10) += (s16) *(u16 *) ((u8 *) note + 0x54);
        ClampFieldToS24((s32 *) ((u8 *) task + 0x10));

        *(s32 *) ((u8 *) task + 0x14) += (s16) *(u16 *) ((u8 *) note + 0x5A);
        ClampFieldToS24((s32 *) ((u8 *) task + 0x14));

        if (*(u16 *) ((u8 *) note + 0xC) & 0x14) {
            *(s32 *) ((u8 *) task + 0x18) += (s16) *(u16 *) ((u8 *) note + 0x60);
            ClampFieldToS24((s32 *) ((u8 *) task + 0x18));
        }
    }

    if (*(u16 *) ((u8 *) note + 0xC) & 0x12) {
        *(s32 *) ((u8 *) task + 0x1C) += (s16) *(u16 *) ((u8 *) note + 0x56);
        ClampFieldToS24((s32 *) ((u8 *) task + 0x1C));

        *(s32 *) ((u8 *) task + 0x20) += (s16) *(u16 *) ((u8 *) note + 0x5C);
        ClampFieldToS24((s32 *) ((u8 *) task + 0x20));

        if (*(u16 *) ((u8 *) note + 0xC) & 4) {
            *(s32 *) ((u8 *) task + 0x24) += (s16) *(u16 *) ((u8 *) note + 0x62);
            ClampFieldToS24((s32 *) ((u8 *) task + 0x24));
        }
    }
}
