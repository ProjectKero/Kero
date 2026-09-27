#include <dolphin/types.h>
#include <dolphin/ar.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <string.h>
#include "musyx/musyx.h"
#include "game/InitSoundBankState.h"
#include "game/SoundBankState.h"
#include "dolphin/ai/InitAudioDmaQueue.h"

/**
 * @note Address: 0x800CDEB8
 * @note Size: 0x238
 * @note Match: 85.04% (fuzzy)
 *
 * Starts the sound system, called once at boot with (GameHeapAlloc,
 * GameHeapFree): initializes AR/ARQ/AI and MusyX, applies the console's
 * sound mode, silences then fades up both master volumes, and installs
 * the standard reverb and chorus as studio 0's aux effects.
 *
 * NonMatching (138/142 words). Every call site's real callee/argument
 * confirmed correct (same instructions/operands throughout, verified via
 * elfutil.py diff --full) - the gap is a genuine prologue register-count
 * divergence: retail saves only 4 callee-saved registers (r28-r31, 4
 * separate `stw`s) where this compile allocates 6 (r26-r31, one `stmw`),
 * cascading into a different specific register number at nearly every
 * later instruction even though every operation/operand matches.
 *
 * Ground-truth disasm shows retail materializes g_songBankState's address
 * FRESH (a new `lis/addi` pair) at multiple separate points through the
 * function rather than holding one persistent pointer - e.g. the very
 * first `lis/addi` (before the `memset` call) sits untouched in r31 for
 * the entire rest of the function and is reused, unrecomputed, all the way
 * down to the final busy-flag write, while a second `lis/addi` right after
 * `memset` materializes the SAME address again into a short-lived scratch
 * register (r5) for the busy=1/alloc-free-store/ARInit-arg block, and two
 * more independent materializations (r29, r30) cover the seVolume and
 * flagA/float-block regions. Tried, all zero- or negative-effect: (1)
 * caching g_songBankState's base into a local before vs. after the
 * memset call - MWCC recomputes the address fresh post-call regardless;
 * (2) referencing `g_songBankState + N` directly everywhere with no
 * persistent locals - byte-identical to the cached-local version; (3)
 * a real `SoundBankState` struct type with named fields (replacing every
 * raw offset cast in this file AND 6 sibling files that touch the same
 * global - a real, worthwhile structural improvement in its own right,
 * confirmed zero-regression across all of them via rawdiff) instead of
 * raw casts - still byte-identical shape here, slightly worse actually
 * (135->138) since the struct's distinctly-named fields don't get
 * unified by MWCC's CSE quite as eagerly as literal array-index
 * arithmetic on the same base did. Kept the struct anyway per this
 * project's standing priority (real shape over squeezing a few extra
 * matched bytes via raw casts) - see include/game/SoundBankState.h.
 * Two decomp-permuter sessions (~2300 and ~2200 iterations, -j18, both
 * genetic/population mode, run before the struct conversion) each
 * stalled without finding a single strictly-better candidate. This is a
 * genuine whole-function register-allocation tie-break, not a
 * source-level logic or missing-statement gap.
 */
void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *)) {
    u8 soundMode;

    memset(&g_songBankState, 0, 0x468);
    g_songBankState.busy = 1;

    g_songBankState.allocFn = alloc;
    g_songBankState.freeFn = free;
    g_songBankState.hooks.malloc = alloc;
    g_songBankState.hooks.free = free;

    ARInit(g_songBankState.arStackIndices, 8);
    ARQInit();
    AIInit(0);
    sndSetHooks(&g_songBankState.hooks);

    sndInit(0x3C, 0x28, 0x14, 1, 0, 0xC00000);

    soundMode = (u8) (OSGetSoundMode() ^ 1);
    g_songBankState.soundMode = soundMode;
    g_songBankState.soundMode = soundMode;
    OSSetSoundMode(soundMode ^ 1);
    sndOutputMode(!soundMode);

    g_songBankState.bgmVolume = 0;
    sndMasterVolume(0, 0, 1, 0);

    g_songBankState.seVolume = 0;
    sndMasterVolume(0, 0, 0, 1);

    g_songBankState.flagA = 0;
    g_songBankState.reverb.tempDisableFX = FALSE;
    g_songBankState.reverb.time = 3.0f;
    g_songBankState.reverb.preDelay = 0.1f;
    g_songBankState.reverb.damping = 0.5f;
    g_songBankState.reverb.coloration = 0.5f;
    g_songBankState.reverb.mix = 0.8f;

    g_songBankState.chorus.baseDelay = 15;
    g_songBankState.chorus.variation = 0;
    g_songBankState.chorus.period = 500;

    g_songBankState.listenerActive = 0;
    g_songBankState.fieldB4 = 80.0f;
    g_songBankState.fieldB8 = 70.0f;
    g_songBankState.fieldBC = 3.0f;
    g_songBankState.emitterComp = 0.5f;

    sndAuxCallbackPrepareReverbSTD(&g_songBankState.reverb);

    sndAuxCallbackPrepareChorus(&g_songBankState.chorus);

    sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbSTD, &g_songBankState.reverb, 0xFF, 0,
                                 sndAuxCallbackChorus, &g_songBankState.chorus, 0xFF, 0);

    sndVolume(0x7F, 0x64, 0xFF);
    g_songBankState.bgmVolume = 0x7F;
    sndMasterVolume(0x7F, 0x1F4, 1, 0);
    g_songBankState.seVolume = 0x7F;
    sndMasterVolume(0x7F, 0x1F4, 0, 1);

    g_songBankState.flagA = 0x7F;
    g_songBankState.busy = 0;
}
