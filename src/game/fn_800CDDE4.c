#include <dolphin/types.h>

extern u8 g_songBankState[0x480]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 g_songBankState[0x480]` - see game/MaybeUpdateMusicStreamState.c's own top comment for the confirmed field map; this function is the confirmed writer of its own `+8` BGM-volume byte (sibling game/fn_800CDDA4.c writes `+9`, the SE-volume byte). */
extern void MaybeStartDoubleVoiceFadeSafe(s32 arg0, s32 arg1, u8 arg2, u8 arg3);

/**
 * @note Address: 0x800CDDE4
 * @note Size: 0x40
 *
 * Confirmed via ground-truth disasm. Sole caller game/MaybeSetBgmVolume.c's
 * own doc comment already establishes `a`/`b`'s real types as `s32` (not
 * `s8`) at its own call site. Stores `a` into g_songBankState's own `+8`
 * BGM-volume byte, then starts only the BGM-side fade (effect 0x15,
 * `arg2=1`) via MaybeStartDoubleVoiceFadeSafe, leaving the SE-side fade
 * (effect 0x16, `arg3=0`) untouched.
 */
void fn_800CDDE4(s32 a, s32 b) {
    g_songBankState[8] = a;
    MaybeStartDoubleVoiceFadeSafe((u8) a, (u16) b, 1, 0);
}
