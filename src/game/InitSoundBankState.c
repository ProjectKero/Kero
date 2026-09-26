#include <dolphin/types.h>
#include <dolphin/ar.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <string.h>
#include "game/SoundResampleEngine.h"
#include "game/SoundBankState.h"
#include "game/fn_8010A30C.h"
#include "game/MaybeStartDoubleVoiceFadeSafe.h"
#include "game/InitSoundResampleEngine.h"
#include "game/MaybeCacheTwoWordsFromCtx.h"
#include "dolphin/ai/MaybeInitAudioDmaQueue.h"
#include "game/MaybeStartVoiceFadeSafe.h"
#include "game/sweep/fn_8011F248.h"

extern const f32 lbl_8029F154;
extern const f32 lbl_8029F158;
extern const f32 lbl_8029F15C;
extern const f32 lbl_8029F160;
extern const f32 lbl_8029F164;
extern const f32 lbl_8029F168;

extern void sndAuxCallbackChorus(u8 op, void *chunks, SoundResampleEngine *engine);


/* sndAuxCallbackPrepareReverbSTD is still fully unclaimed - real
 * signature inferred from this call site's own register setup only.
 * sndInit/sndSetAuxProcessingCallbacks's real canonical signatures are
 * musyx/musyx.h's own (not included directly here - it also redeclares
 * sndSetHooks incompatibly with this file's own local extern). */
extern s32 sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize); /* real header (musyx/musyx.h) not #include-able here - redeclares sndSetHooks incompatibly with this file's own local extern, see comment above */
extern void sndAuxCallbackReverbSTD(void);
typedef u32 SndSeqIdLocal; /* == musyx/musyx.h's SND_SEQID - not #include-able here, see above */
typedef void (*SndAuxCallbackLocal)(u8 reason, void *info, void *user); /* == musyx/musyx.h's SND_AUX_CALLBACK */
extern void sndSetAuxProcessingCallbacks(u8 studio, SndAuxCallbackLocal auxA, void *userA, u8 midiA, SndSeqIdLocal seqIDA, SndAuxCallbackLocal auxB, void *userB, u8 midiB, SndSeqIdLocal seqIDB);

/**
 * @note Address: 0x800CDEB8
 * @note Size: 0x238
 * @note Match: 84.87% (fuzzy)
 *
 * Real sound-engine init, called once from game/InitSoundBankAndAmbientChannels.c with
 * (GameHeapAlloc, GameHeapFree) - straight-line, no branches. Zeroes
 * g_songBankState's own leading 0x468 bytes, stores the alloc/free
 * callbacks at both allocFn/freeFn and allocFn2/freeFn2 (2 separate
 * purposes, unconfirmed which), inits AR (ARInit against
 * arStackIndices, 8 entries) and the AI DMA queue, resets AIInit,
 * caches 2 words from &allocFn2 via fn_800CDDA4/fn_800CDDE4's own
 * sndSetHooks, calls the still-unclaimed sndInit
 * with 6 literal setup args, toggles the current OSSoundMode and
 * records it at soundMode, starts 2 ambient-style double-voice fades
 * (bgmVolume/seVolume), writes a block of default fade/volume float
 * constants (0.1/0.5/0.8/3.0/70.0/80.0) into the fieldB4..fieldC4/
 * field294..field2A4 range, sets the SoundResampleEngine's own
 * unk90/94/98 fields to 15/0/500 (real confirmed values, meaning
 * still unknown), calls the still-unclaimed sndAuxCallbackPrepareReverbSTD(region154),
 * inits the sound resample engine (game/SoundResample.c), registers
 * it (together with the still-unclaimed sndAuxCallbackReverbSTD/region154) via
 * the still-unclaimed sndSetAuxProcessingCallbacks (a 9-arg call shaped like a generic
 * per-frame task/callback-pair registration), then starts 2 more
 * voice fades and clears the busy flag set at entry.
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
    g_songBankState.allocFn2 = alloc;
    g_songBankState.freeFn2 = free;

    ARInit(g_songBankState.arStackIndices, 8);
    ARQInit();
    AIInit(0);
    sndSetHooks(&g_songBankState.allocFn2);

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
    g_songBankState.field290 = 0;
    g_songBankState.field29C = lbl_8029F154;
    g_songBankState.field2A4 = lbl_8029F158;
    g_songBankState.field2A0 = lbl_8029F15C;
    g_songBankState.field294 = lbl_8029F15C;
    g_songBankState.field298 = lbl_8029F160;

    g_songBankState.engine.unk90 = 15;
    g_songBankState.engine.unk94 = 0;
    g_songBankState.engine.unk98 = 500;

    g_songBankState.fieldA4 = 0;
    g_songBankState.fieldB4 = lbl_8029F164;
    g_songBankState.fieldB8 = lbl_8029F168;
    g_songBankState.fieldBC = lbl_8029F154;
    g_songBankState.fieldC4 = lbl_8029F15C;

    sndAuxCallbackPrepareReverbSTD(g_songBankState.region154);

    sndAuxCallbackPrepareChorus(&g_songBankState.engine);

    sndSetAuxProcessingCallbacks(0, (SndAuxCallbackLocal) sndAuxCallbackReverbSTD, g_songBankState.region154, 0xFF, 0,
                (SndAuxCallbackLocal) sndAuxCallbackChorus, &g_songBankState.engine, 0xFF, 0);

    sndVolume(0x7F, 0x64, 0xFF);
    g_songBankState.bgmVolume = 0x7F;
    sndMasterVolume(0x7F, 0x1F4, 1, 0);
    g_songBankState.seVolume = 0x7F;
    sndMasterVolume(0x7F, 0x1F4, 0, 1);

    g_songBankState.flagA = 0x7F;
    g_songBankState.busy = 0;
}
