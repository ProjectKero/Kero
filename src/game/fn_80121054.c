#include <dolphin/types.h>
#include "game/SoundCmdInterp.h"

/**
 * @note Address: 0x80121054
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * The opcode 0xDD handler driven by game/fn_801202C4.c's
 * MaybeParseSoundCommandStream. Sets a flag, skips 2 unexamined stream
 * bytes, reads a big-endian 16-bit field, and stores it into both
 * unk6AA and unk6AC. Unlike the other opcode handlers in this cluster,
 * always succeeds (void return, no validation).
 */
void MaybeParseSoundStreamTrailer(void) {
    g_soundCmdParseState->unk6A9 = 1;
    g_soundCmdParseState->cursor += 2;
    g_soundCmdParseState->unk6AA = ((u16) g_soundCmdParseState->cursor[0] << 8) |
                                    g_soundCmdParseState->cursor[1];
    g_soundCmdParseState->cursor += 2;
    g_soundCmdParseState->unk6AC = g_soundCmdParseState->unk6AA;
}
