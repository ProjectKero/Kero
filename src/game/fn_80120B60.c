#include <dolphin/types.h>
#include "game/SoundCmdInterp.h"

extern void fn_80120D40(u8 *data, SoundCmdParseState *state1,
                         SoundCmdParseState *state2); /* not yet decompiled, size 0xF0 */
extern void fn_80120E30(void);                        /* not yet decompiled, size 0x68 */
extern void fn_80120E98(u8 slot);                      /* not yet decompiled, size 0x1BC */

extern u8 *g_soundBlockCountBytes;      /* lbl_8029C7E4 - the 16
                                          * just-read per-block count/
                                          * run-length bytes, consumed by
                                          * fn_80120D40/fn_80120E30 */
extern u32 g_soundBlockByteTableBase;   /* lbl_8029C7E8 - scratch output
                                          * base for fn_80120D40, a copy
                                          * of the arena cursor at call
                                          * time */
extern u32 g_soundBlockHalfwordTableBase; /* lbl_8029C7EC - a second
                                            * scratch output base
                                            * (byteTableBase+0x101), used
                                            * by fn_80120E30 */

/* First-time decompile of a previously fully-unclaimed gap - the opcode
 * 0xC4 handler driven by game/fn_801202C4.c's MaybeParseSoundCommandStream.
 * Sets up 2 scratch-output bases (byteTableBase/halfwordTableBase) from
 * the arena bump cursor, then repeatedly builds one "block" record: reads
 * a block-size field, a block-slot-index byte (`(b&0xF)*2 + (b>>4)`), 16
 * per-block count/run-length bytes (summed into a payload length),
 * records the payload's start address into the parse state's block table
 * (+0x340 + slot*0xE0), skips the payload, and hands the count bytes off
 * to the still-undecompiled fn_80120D40/fn_80120E30/fn_80120E98 helper
 * cluster (RLE/table-expansion routines - not further reverse engineered
 * this pass) before marking the slot built in `builtBlockMask`. Repeats
 * until the running byte budget (read from a 16-bit header field at
 * entry) is exhausted. Always returns 0.
 *
 * NonMatching: real size confirmed correct (both sides 0x1E0 bytes,
 * including the inner 16-byte count-sum loop written as 2 passes of 8
 * manually-unrolled reads to match retail's own unroll shape), but the
 * prologue's register-save set differs (a downstream consequence of this
 * function's higher register pressure than the source structure needed),
 * cascading into scattered register-number tie-breaks throughout - not
 * chased further this pass.
 *
 * @note Address: 0x80120B60
 * @note Size: 0x1E0
 * @note Match: 1.23% (fuzzy)
 */
s32 MaybeBuildSoundCommandBlockTable(void) {
    u8 *p;
    u16 remaining;
    u8 b;
    u8 slot;
    s32 sum;
    u8 j;
    u8 *payload;

    g_soundBlockByteTableBase = g_soundCmdArenaCursor;
    g_soundBlockHalfwordTableBase = g_soundCmdArenaCursor + 0x101;

    p = g_soundCmdParseState->cursor;
    g_soundCmdParseState->cursor += 2;
    remaining = (u16) (((u16) p[0] << 8) | p[1]) - 2;

    do {
        p = g_soundCmdParseState->cursor++;
        b = *p;
        slot = (b & 0xF) * 2 + (b >> 4);
        g_soundBlockCountBytes = g_soundCmdParseState->cursor;

        sum = 0;
        j = 0;
        do {
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            p = g_soundCmdParseState->cursor++;
            sum += *p;
            j += 8;
        } while (j < 16);

        *(u8 **) ((u8 *) g_soundCmdParseState + slot * 0xE0 + 0x340) = g_soundCmdParseState->cursor;
        payload = g_soundCmdParseState->cursor;
        g_soundCmdParseState->cursor = payload + sum;

        fn_80120D40(payload, g_soundCmdParseState, g_soundCmdParseState);
        fn_80120E30();
        fn_80120E98(slot);

        remaining -= sum + 0x11;
        g_soundCmdParseState->builtBlockMask |= (u8) (1 << slot);
    } while (remaining != 0);

    return 0;
}
