#include <dolphin/types.h>
#include "game/SoundModeByte.h"
#include "game/StereoMonoModeThunk.h"

/**
 * @note Address: 0x800CC608
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * 1-arg thunk, not 0-arg - confirmed via ground-truth disasm
 * (0x800CC608-0x800CC627): a plain stwu/mflr/stw 0x10-frame around a
 * single `bl 0x800CDE34` (SetSoundModeByte), with r3 never touched in
 * between, so this function's own argument passes straight through to
 * the callee (the classic hidden-register-forward idiom, same class as
 * ArcSinPoly's float case). Every real caller already passes a value -
 * game/OptionsMenu.c's Stereo/Mono options row, game/PicwickMenuGrid.c,
 * game/SaveSlotSelectState.c, game/HolePreviewStateCluster.c - each via
 * its own local 1-arg extern.
 */
void ForwardOneArgToSetSoundModeByte(s32 arg0) {
    SetSoundModeByte(arg0);
}
