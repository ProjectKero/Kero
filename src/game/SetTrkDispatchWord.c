#include <dolphin/types.h>
#include "game/SetTrkDispatchWord.h"

extern s32 MaybeIsTRKConnected;

/**
 * @note Address: 0x800F4690
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Trivial setter storing `value` into MaybeIsTRKConnected, a .bss word
 * right after TRK_MINNOW_DOLPHIN/Portable/dispatch.c's own claimed .bss
 * range (0x8026D268-0x8026D270) - identified by that file's own comment
 * on MaybeTRKDoConnect/MaybeTRKDoDisconnect (0x8026D270 written to 1/0
 * respectively, matching pikmin2's real `IsTRKConnected` global exactly).
 * 2 direct bl callers found, neither yet identified - presumably those
 * same 2 command handlers.
 */
void MaybeSetTrkDispatchWord(s32 value) {
    MaybeIsTRKConnected = value;
}

/**
 * @note Address: 0x800F469C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Trivial getter for MaybeIsTRKConnected, the same .bss word set by
 * MaybeSetTrkDispatchWord (game/SetTrkDispatchWord.c), sitting
 * immediately after it in retail. No direct bl callers found, likely
 * function-pointer-table referenced.
 */
s32 MaybeGetTrkDispatchWord(void) {
    return MaybeIsTRKConnected;
}
