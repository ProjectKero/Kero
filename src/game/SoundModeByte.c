#include <dolphin/types.h>
#include <dolphin/os.h>

extern u8 lbl_80269A00[0x480];
extern void fn_8010A30C(s32); /* still undecompiled */

/* lbl_80269A00+0xC9 is the game's own runtime sound-mode mirror byte -
 * separate from the persisted g_gameSettings.soundModeOffset option
 * (see include/game/GameSettings.h), this is what's currently applied
 * to the hardware. Renamed 2026-09-10 from "DebugStateFlagByte"/
 * "MaybeGetDebugStateFlagByte"/"MaybeSetDebugStateFlagByte" - "Debug"
 * was always an unconfirmed guess; the setter's own OSSetSoundMode
 * call plus its sole confirmed caller chain (game/StereoMonoModeThunk.c
 * <- game/OptionsMenu.c's real Options-menu Stereo/Mono row) prove
 * this is a real sound-mode byte (1 = stereo, 0 = mono, matching
 * OptionsMenu.c's own `stereoMono` field polarity), not a debug flag. */

/**
 * @note Address: 0x800CDE24
 * @note Size: 0x10
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Pure getter (no argument used). Sole bl caller at 0x800CD010 (itself
 * a trivial no-arg thunk), not yet identified.
 */
u8 GetSoundModeByte(void) {
    return lbl_80269A00[0xC9];
}

/**
 * @note Address: 0x800CDE34
 * @note Size: 0x48
 *
 * Setter counterpart to GetSoundModeByte above (retail-contiguous,
 * right before it in .text). Sets the mirror byte, then keeps
 * OSSetSoundMode's mono/stereo bit (real SDK polarity is inverted from
 * this byte's own, hence `arg0 ^ 1`) and a still-undecompiled
 * fn_8010A30C call in sync with it (`arg0 == 0` - compiles to retail's
 * real `__cntlzw(arg0) >> 5` bit trick, not a compare+branch). Real
 * caller(s) besides the 0-arg game/StereoMonoModeThunk.c thunk not yet
 * identified.
 */
void SetSoundModeByte(s32 arg0) {
    lbl_80269A00[0xC9] = (u8) arg0;
    OSSetSoundMode(arg0 ^ 1);
    fn_8010A30C((u32) __cntlzw((u32) arg0) >> 5);
}
