#include <dolphin/types.h>

extern u8 g_songBankState[0x480]; /* real backing storage: game/DolphinRuntimeState.c's own `u8 g_songBankState[0x480]` - see game/MaybeUpdateMusicStreamState.c's own top comment for the confirmed field map; this function is the confirmed writer of its own `+9` SE-volume byte (sibling game/fn_800CDDE4.c writes `+8`, the BGM-volume byte). */
extern void MaybeStartDoubleVoiceFadeSafe(s32 arg0, s32 arg1, u8 arg2, u8 arg3);

/**
 * @note Address: 0x800CDDA4
 * @note Size: 0x40
 *
 * Confirmed via ground-truth disasm. Sole callers game/MaybeSetSeVolume.c/
 * game/MaybeSetBgmVolume.c's own doc comments already establish `a`/`b`'s
 * real types as `s32` (not `s8`) at their own call sites. Stores `a` into
 * g_songBankState's own `+9` SE-volume byte, then starts only the SE-side
 * fade (effect 0x16, `arg3=1`) via MaybeStartDoubleVoiceFadeSafe, leaving
 * the BGM-side fade (effect 0x15, `arg2=0`) untouched.
 */
void fn_800CDDA4(s32 a, s32 b) {
    g_songBankState[9] = a;
    MaybeStartDoubleVoiceFadeSafe((u8) a, (u16) b, 0, 1);
}
