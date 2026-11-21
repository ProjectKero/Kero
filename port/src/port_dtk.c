/* The disc's streamed music (DTK): 32-byte frames of ADPCM, each a header
 * byte per channel and 28 bytes of left/right nibbles, which the GameCube's
 * AI decodes at 48kHz. */
#include <dolphin/types.h>

#include "port.h"

/* One DTK sample: `bits` is the 4-bit code, `header` the channel's
 * filter (high nibble) and shift (low nibble). The history is kept with
 * six fraction bits. */
static s16 DecodeSample(s32 bits, u8 header, s32 *hist) {
    s32 predicted;
    s32 sample;

    switch (header >> 4) {
    case 1:
        predicted = hist[0] * 0x3C;
        break;
    case 2:
        predicted = hist[0] * 0x73 - hist[1] * 0x34;
        break;
    case 3:
        predicted = hist[0] * 0x62 - hist[1] * 0x37;
        break;
    default:
        predicted = 0;
        break;
    }
    predicted = (predicted + 0x20) >> 6;
    if (predicted > 0x1FFFFF) {
        predicted = 0x1FFFFF;
    } else if (predicted < -0x200000) {
        predicted = -0x200000;
    }
    sample = ((((s16) (bits << 12)) >> (header & 0xF)) << 6) + predicted;
    hist[1] = hist[0];
    hist[0] = sample;
    sample >>= 6;
    if (sample > 0x7FFF) {
        sample = 0x7FFF;
    } else if (sample < -0x8000) {
        sample = -0x8000;
    }
    return (s16) sample;
}

void PortDecodeDtkFrame(const u8 *frame, s32 hist[2][2], s16 out[28][2]) {
    s32 i;

    for (i = 0; i < 28; i++) {
        out[i][0] = DecodeSample(frame[4 + i] & 0xF, frame[0], hist[0]);
        out[i][1] = DecodeSample(frame[4 + i] >> 4, frame[1], hist[1]);
    }
}
