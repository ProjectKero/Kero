#include <dolphin/types.h>

/**
 * @note Address: 0x8011AF9C
 * @note Size: 0x38
 *
 * Graduated out of game/sweep/sweep_8011AF9C.c. Resets a cluster of 9
 * small adjacent statics (lbl_8029C6C3..lbl_8029C6DC) to fixed defaults -
 * all zero except lbl_8029C6C5=1, lbl_8029C6C4=3, and lbl_8029C6C3 which
 * takes bit 1 of the caller's own `arg0`.
 *
 * Sole bl caller is fn_8011AFD4 (0x8011AFD4, still undecompiled itself,
 * called with this function's arg0 = its own 7th parameter). Full disasm
 * of fn_8011AFD4 gives real, concrete context even though it's not
 * landed as C yet:
 *  - It packs 4 clamped byte params (subtype clamped to a max of 0x40,
 *    2 raw bytes, and a 4th clamped to a max of 8) into a stack buffer
 *    and calls the project's own already-landed
 *    game/DebugMarker.c:MaybeStartDebugMarker(&that buffer) - i.e. this
 *    whole call chain is genuinely part of the debug-marker system, not
 *    the sound engine as an earlier pass's address-proximity guess
 *    suggested.
 *  - Only if MaybeStartDebugMarker returns nonzero (marker armed
 *    successfully) does it go on to: zero lbl_8029C678 (via
 *    game/sweep/sweep_8011467C-style fn_8011467C), call fn_8010CED4,
 *    fn_801069E0, zero a global at -0x7660(r13), call fn_8010994C(
 *    0x7D00, ...), fn_8010A728, fn_80113EC8 (all 5 still undecompiled),
 *    THEN call this function (fn_8011AF9C), and finally mark a "started"
 *    flag at -0x7698(r13).
 *  - fn_8011AFD4's own sole caller is fn_800CDEB8 (0x800CDEB8), which
 *    sits in the sound/music engine region alongside this project's own
 *    landed MaybeAcquireSoundChannel/MaybeUpdateMusicStreamState/
 *    MaybeSetSoundChannelVolume (game/*.c, 0x800CD71C-0x800CDA74).
 *
 * Net picture: this is the "reset per-event playback state to defaults"
 * step of a combined sound-engine-event + debug-marker-arming sequence -
 * i.e. some sound/music engine action both starts a matching debug
 * marker (for engine instrumentation/profiling) and resets this small
 * state cluster as part of kicking off whatever that marked event is.
 * The exact real names/roles of the 9 individual statics are still
 * unconfirmed (no other reference to any of them exists anywhere else in
 * the project). True 100%.
 */
void fn_8011AF9C(u32 arg0) {
    extern s8 lbl_8029C6C3;
    extern s8 lbl_8029C6C4;
    extern s8 lbl_8029C6C5;
    extern s32 lbl_8029C6C8;
    extern s32 lbl_8029C6CC;
    extern s32 lbl_8029C6D0;
    extern s32 lbl_8029C6D4;
    extern s32 lbl_8029C6D8;
    extern s8 lbl_8029C6DC;

    lbl_8029C6D8 = 0;
    lbl_8029C6D4 = 0;
    lbl_8029C6D0 = 0;
    lbl_8029C6CC = 0;
    lbl_8029C6C8 = 0;
    lbl_8029C6C5 = 1;
    lbl_8029C6C4 = 3;
    lbl_8029C6DC = 0;
    lbl_8029C6C3 = (arg0 >> 1U) & 1;
}
