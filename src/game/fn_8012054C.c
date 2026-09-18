#include <dolphin/types.h>
#include "game/SoundCmdInterp.h"

/* First-time decompile of a previously fully-unclaimed gap, one of the
 * opcode handlers driven by game/fn_801202C4.c's
 * MaybeParseSoundCommandStream (opcode 0xC0). Skips 2 unexamined stream
 * bytes, requires the next byte to equal 8 (else error 0xA), reads 2
 * big-endian 16-bit fields into the parse state's endPos/sampleCount,
 * requires a following byte equal to 3 (else error 0xC), then reads 3
 * "channel block" records: each record is 1 skipped byte, 1 tag byte
 * (validated - must be 0x22 for record 0, 0x11 for records 1/2, else
 * error 0x13), then a THIRD byte (immediately after the tag) that gets
 * stored into the parse state at +0x680/+0x686/+0x68C - the tag byte
 * itself is only ever validated, never stored.
 *
 * @note Address: 0x8012054C
 * @note Size: 0x13C
 * @note Match: 91% (fuzzy) (fuzzy_match_percent; not yet byte-exact)
 */
s32 MaybeParseSoundStreamHeader(void) {
    u8 *p;
    u8 tag;
    u8 i;
    s32 offset;

    g_soundCmdParseState->cursor += 2;
    p = g_soundCmdParseState->cursor++;
    if (*p != 8) {
        return 0xA;
    }

    g_soundCmdParseState->endPos = ((u16) g_soundCmdParseState->cursor[0] << 8) |
                                    g_soundCmdParseState->cursor[1];
    g_soundCmdParseState->cursor += 2;

    g_soundCmdParseState->sampleCount = ((u16) g_soundCmdParseState->cursor[0] << 8) |
                                         g_soundCmdParseState->cursor[1];
    g_soundCmdParseState->cursor += 2;

    p = g_soundCmdParseState->cursor++;
    if (*p != 3) {
        return 0xC;
    }

    i = 0;
    offset = 0;
    do {
        g_soundCmdParseState->cursor++;
        p = g_soundCmdParseState->cursor++;
        tag = *p;
        if ((i == 0 && tag != 0x22) || (i != 0 && tag != 0x11)) {
            return 0x13;
        }
        i++;
        *((u8 *) g_soundCmdParseState + offset + 0x680) = *(g_soundCmdParseState->cursor++);
        offset += 6;
    } while (i < 3);
    return 0;
}

/* First-time decompile of a previously fully-unclaimed gap, the opcode
 * 0xDA handler driven by MaybeParseSoundCommandStream - the "finalize
 * channel routing" command that ends the interpreter loop on success.
 * Skips 2 unexamined stream bytes, requires the next byte to equal 3
 * (else error 0xC), then reads 3 channel-routing records (1 skipped byte
 * + 1 byte split into hi/lo nibbles each): each nibble pair is stored
 * into the parse state's chanNHi/chanNLo fields and cross-checked
 * against `builtBlockMask` (bit `hiNibble` and bit `loNibble+1` must
 * both already be set by a prior MaybeBuildSoundCommandBlockTable call,
 * else error 0xF). Finishes by skipping 3 more unexamined bytes,
 * computing `blockCount` from `sampleCount`, and zeroing the 3 read-
 * position counters.
 *
 * @note Address: 0x80120688
 * @note Size: 0x11C
 * @note Match: 85% (fuzzy) (fuzzy_match_percent; not yet byte-exact)
 */
s32 MaybeParseSoundChannelRouting(void) {
    u8 *p;
    u8 i;
    s32 offset;
    u8 b;
    u8 hiNibble;
    u8 loNibble;
    u8 mask;

    g_soundCmdParseState->cursor += 2;
    p = g_soundCmdParseState->cursor++;
    if (*p != 3) {
        return 0xC;
    }

    i = 0;
    offset = 0;
    do {
        g_soundCmdParseState->cursor++;
        p = g_soundCmdParseState->cursor++;
        b = *p;
        hiNibble = b >> 4;
        *((u8 *) g_soundCmdParseState + offset + 0x681) = hiNibble;
        loNibble = b & 0xF;
        *((u8 *) g_soundCmdParseState + offset + 0x682) = loNibble;
        mask = g_soundCmdParseState->builtBlockMask;
        if (!(mask & (1 << hiNibble))) {
            return 0xF;
        }
        if (!(mask & (1 << (loNibble + 1)))) {
            return 0xF;
        }
        offset += 6;
        i++;
    } while (i < 3);

    g_soundCmdParseState->cursor += 3;
    g_soundCmdParseState->blockCount = (u16) ((g_soundCmdParseState->sampleCount + 0xF) / 16);
    g_soundCmdParseState->readPos0 = 0;
    g_soundCmdParseState->readPos1 = 0;
    g_soundCmdParseState->readPos2 = 0;
    return 0;
}
