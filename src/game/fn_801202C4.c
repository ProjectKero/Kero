#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include <dolphin/os/OSCache.h>
#include "game/SoundCmdInterp.h"
#include "dolphin/sweep/fn_80120508.h"

extern s32 fn_801207A4(void); /* not yet decompiled, size 0x3BC */

/* First-time decompile of the previously fully-unclaimed
 * 0x801202C4-0x80120508 gap (the function immediately following
 * game/SoundResample.c's own gap). A command-byte-stream opcode
 * interpreter, adjacent to and sharing state with the real
 * SoundResampleEngine/DSP-mixing subsystem (its opcode 0xDA handler's
 * "done" path drives MaybeRunSoundCommandStream, which itself dispatches
 * into the already-landed per-voice paired-single mixing kernels
 * fn_80121400/fn_80122E88/fn_80124914 - see game/fn_80121400.c's own doc
 * comment for that cluster). Real subsystem purpose not fully confirmed;
 * "Maybe"-prefixed pending stronger evidence.
 *
 * `cmdStream` is the byte program to interpret; `outArg0/outArg1/outArg2`
 * are opaque non-NULL values forwarded verbatim into the parse state
 * (`SoundCmdParseState::outArg0/1/2`) for the later mixing pass to use;
 * `arenaBase` is a caller-owned scratch memory address this call
 * bump-allocates its whole `SoundCmdParseState` (0x6BC bytes, 32-byte
 * aligned) out of.
 *
 * After validating all 5 arguments and 2 gating conditions (HID2 bit
 * 0x10000000 set; `g_soundCmdInterpEnabled`), the interpreter loop
 * requires every command to be preceded by at least one 0xFF sync/filler
 * byte, then dispatches the first non-0xFF byte as an opcode:
 *   0xC4 - MaybeBuildSoundCommandBlockTable (build a block-decode-table
 *          record)
 *   0xC0 - MaybeParseSoundStreamHeader (read format/sample-count fields)
 *   0xDD - MaybeParseSoundStreamTrailer
 *   0xDB - fn_801207A4 (still undecompiled; float-heavy table-scaling
 *          routine, no further undecompiled callees of its own)
 *   0xDA - MaybeParseSoundChannelRouting; on success, ends the loop
 *   0xD8 - no-op
 *   0xE0-0xEF, 0xFE - skip a length-prefixed block: the 2 bytes right
 *          after the opcode are a big-endian u16 whose value, added to
 *          the ADDRESS of those 2 length bytes themselves, becomes the
 *          new cursor position
 *   anything else - unknown-opcode error (0xB)
 * Once the loop ends (opcode 0xDA seen), it calls fn_80120508 (already
 * landed, dolphin/sweep/sweep_80120508.c - recomputes a 6-entry bucket
 * table from the arena cursor) and MaybeRunSoundCommandStream, then
 * returns 0.
 *
 * NonMatching: the opcode-dispatch switch itself reproduces retail's real
 * range-check chain closely, but the final arg-forwarding block (passing
 * outArg0/1/2 into MaybeRunSoundCommandStream) uses `mr` where retail
 * uses `addi rN,rA,0` for the same register-to-register move - a pure
 * encoding tie-break, not chased further this pass.
 *
 * @note Address: 0x801202C4
 * @note Size: 0x244
 * @note Match: 40% (fuzzy)
 */
s32 MaybeParseSoundCommandStream(u8 *cmdStream, u32 outArg0, u32 outArg1,
                                  u32 outArg2, u32 arenaBase) {
    u32 base;
    u8 *p;
    u8 opcode;
    s32 result;
    BOOL done;

    if (cmdStream == NULL) {
        return 0x19;
    }
    if (outArg0 == 0 || outArg1 == 0 || outArg2 == 0) {
        return 0x1B;
    }
    if (arenaBase == 0) {
        return 0x1A;
    }
    if (!(PPCMfhid2() & 0x10000000)) {
        return 0x1C;
    }
    if (!g_soundCmdInterpEnabled) {
        return 0x1D;
    }

    g_soundCmdArenaCursor = arenaBase;
    base = (g_soundCmdArenaCursor + 0x1F) & ~0x1F;
    g_soundCmdParseState = (SoundCmdParseState *) base;
    g_soundCmdArenaCursor = base + sizeof(SoundCmdParseState);

    DCZeroRange(g_soundCmdParseState, sizeof(SoundCmdParseState));
    g_soundCmdParseState->lazyInitValue = 0x21;
    g_soundCmdParseState->startPos = 0;
    g_soundCmdParseState->cursor = cmdStream;

    done = FALSE;
    for (;;) {
        p = g_soundCmdParseState->cursor++;
        if (*p != 0xFF) {
            return 3;
        }
        for (;;) {
            p = g_soundCmdParseState->cursor;
            if (*p != 0xFF) {
                g_soundCmdParseState->cursor++;
                break;
            }
            g_soundCmdParseState->cursor++;
        }
        opcode = *p;

        switch (opcode) {
        case 0xC4:
            result = MaybeBuildSoundCommandBlockTable();
            if (result != 0) {
                return result;
            }
            break;
        case 0xC0:
            result = MaybeParseSoundStreamHeader();
            if (result != 0) {
                return result;
            }
            break;
        case 0xDD:
            MaybeParseSoundStreamTrailer();
            break;
        case 0xDB:
            result = fn_801207A4();
            if (result != 0) {
                return result;
            }
            break;
        case 0xDA:
            result = MaybeParseSoundChannelRouting();
            if (result != 0) {
                return result;
            }
            done = TRUE;
            break;
        case 0xD8:
            break;
        case 0xE0:
        case 0xE1:
        case 0xE2:
        case 0xE3:
        case 0xE4:
        case 0xE5:
        case 0xE6:
        case 0xE7:
        case 0xE8:
        case 0xE9:
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xFE: {
            u8 *lenPos = g_soundCmdParseState->cursor;
            u16 len = ((u16) lenPos[0] << 8) | lenPos[1];
            g_soundCmdParseState->cursor = lenPos + len;
            break;
        }
        default:
            return 0xB;
        }

        if (done) {
            fn_80120508();
            MaybeRunSoundCommandStream(outArg0, outArg1, outArg2);
            return 0;
        }
    }
}
