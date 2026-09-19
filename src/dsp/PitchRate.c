#include <dolphin/types.h>
#include "dsp/PitchRate.h"

extern f32 lbl_8025B388[128]; /* 2^(n/12), n semitones up */
extern f32 lbl_8025B588[128]; /* 2^(-n/12), n semitones down */
extern struct {
    u32 outputRate;
    u8 unk4[0x210];
} lbl_8027DBB0;

f64 ForwardToFn800FC7E8(f64 x, f64 y);

/**
 * @note Address: 0x801135E8
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * Scales a value up by one semitone.
 */
s32 ScaleBySemitone(u16 value) {
    return (s32) (1.0594631f * (f32) value);
}

/**
 * @note Address: 0x80113624
 * @note Size: 0xE4
 * @note Match: 0% (fuzzy)
 *
 * `sample` packs the sample's root key (top byte) and native rate (low 24
 * bits); 0xFFFFFFFF means root key 0x40 at 22050 Hz. Returns the 20.12
 * fixed-point step for playing `key` at the output rate.
 *
 * Logic matches retail, but retail gives each u32-to-float conversion its
 * own stack slot (frame 0x20) and loads outputRate with a direct lwz.
 */
u32 KeyToPitchStep(u8 key, u32 sample) {
    u8 rootKey;
    f32 rate;

    if (sample == 0xFFFFFFFF) {
        sample = 0x40005622;
    }
    rootKey = sample >> 24;
    if (key != rootKey) {
        f32 native = (f32) (sample & 0xFFFFFF);
        f32 ratio;
        if (rootKey < key) {
            ratio = lbl_8025B388[key - rootKey];
        } else {
            ratio = lbl_8025B588[rootKey - key];
        }
        rate = native * ratio;
    } else {
        rate = (f32) (sample & 0xFFFFFF);
    }
    return 4096.0f * rate / (f32) lbl_8027DBB0.outputRate;
}

/**
 * @note Address: 0x80113708
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Converts a 16.16 fixed-point cents offset to a frequency ratio times
 * 1000.
 */
u32 CentsToMilliRatio(s32 cents) {
    return 1000.0f * (f32) ForwardToFn800FC7E8(2.0, (1.0f / (1200.0f * 65536.0f)) * (f32) cents);
}
