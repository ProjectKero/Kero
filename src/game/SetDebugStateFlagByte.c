#include <dolphin/types.h>
#include <dolphin/os.h>

extern u8 lbl_80269A00[0x480];
extern void fn_8010A30C(s32); /* still undecompiled */

/**
 * @note Address: 0x800CDE34
 * @note Size: 0x48
 *
 * Setter counterpart to game/GetDebugStateFlagByte.c's
 * MaybeGetDebugStateFlagByte (retail-contiguous, right before it in the
 * .text this file's own splits.txt entry ends where GetDebugStateFlagByte.c
 * begins). Sets lbl_80269A00's own +0xC9 byte field, then keeps
 * OSSetSoundMode's mono/stereo bit and a still-undecompiled fn_8010A30C
 * call in sync with it (`arg0 ^ 1` / `arg0 == 0` respectively - the
 * `arg0 == 0` test compiles to retail's real `__cntlzw(arg0) >> 5` bit
 * trick, not a compare+branch). Real caller(s) not yet identified.
 */
void MaybeSetDebugStateFlagByte(s32 arg0) {
    lbl_80269A00[0xC9] = (u8) arg0;
    OSSetSoundMode(arg0 ^ 1);
    fn_8010A30C((u32) __cntlzw((u32) arg0) >> 5);
}
