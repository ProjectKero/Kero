#include <dolphin/types.h>
#include <dolphin/ar.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <string.h>
#include "game/SoundResampleEngine.h"

extern u8 g_songBankState[0x480];

extern const f32 lbl_8029F154;
extern const f32 lbl_8029F158;
extern const f32 lbl_8029F15C;
extern const f32 lbl_8029F160;
extern const f32 lbl_8029F164;
extern const f32 lbl_8029F168;

extern BOOL InitSoundResampleEngine(SoundResampleEngine *engine);
extern void UpdateSoundResampleEngine(u8 op, void *chunks, SoundResampleEngine *engine);

extern void MaybeInitAudioDmaQueue(void);
extern void MaybeCacheTwoWordsFromCtx(void *ctx);
extern void MaybeStartVoiceFadeSafe(s32 arg0, s32 arg1, s32 arg2);
extern void MaybeStartDoubleVoiceFadeSafe(s32 arg0, s32 arg1, u8 arg2, u8 arg3);

/* fn_8011AFD4/fn_8010A30C/fn_8011F248/fn_8010A3F8/fn_8011F1EC are still
 * fully unclaimed - real signatures inferred from this call site's own
 * register setup only. */
extern void fn_8011AFD4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 fn_8010A30C(s32 a);
extern void fn_8011F248(void *ctx);
extern void fn_8011F1EC(void);
extern void fn_8010A3F8(s32 a, void *fn1, void *ctx1, s32 b, s32 c, void *fn2, void *ctx2, s32 d, s32 e);

/**
 * @note Address: 0x800CDEB8
 * @note Size: 0x238
 * @note Match: 84.1%
 *
 * Real sound-engine init, called once from game/InitSoundBankAndAmbientChannels.c with
 * (GameHeapAlloc, GameHeapFree) - straight-line, no branches. Zeroes
 * g_songBankState's own leading 0x468 bytes, stores the alloc/free
 * callbacks at both +0x0/+0x4 and +0xC/+0x10 (2 separate purposes,
 * unconfirmed which), inits AR (ARInit against +0x404, 8 stack-index
 * entries) and the AI DMA queue, resets AIInit, caches 2 words from
 * +0xC via fn_800CDDA4/fn_800CDDE4's own MaybeCacheTwoWordsFromCtx,
 * calls the still-unclaimed fn_8011AFD4 with 6 literal setup args,
 * toggles the current OSSoundMode and records it at +0xC9, starts 2
 * ambient-style double-voice fades (+0x8/+0x9 flag bytes), writes a
 * block of default fade/volume float constants (0.1/0.5/0.8/3.0/70.0/
 * 80.0) into +0x94..+0xc4 and +0x290..+0x2a4, sets the not-yet-typed
 * SoundResampleEngine at +0x2a8's own unk90/94/98 fields to 15/0/500
 * (real confirmed values, meaning still unknown), calls the still-
 * unclaimed fn_8011F248(+0x154), inits the sound resample engine
 * (game/SoundResample.c), registers it (together with the still-
 * unclaimed fn_8011F1EC/+0x154) via the still-unclaimed fn_8010A3F8 (a
 * 9-arg call shaped like a generic per-frame task/callback-pair
 * registration), then starts 2 more voice fades and clears the +0xCA
 * "busy" flag set at entry.
 *
 * NonMatching (135/142 words). Every call site's real callee/argument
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
 * down to the final +0xCA write, while a second `lis/addi` right after
 * `memset` materializes the SAME address again into a short-lived scratch
 * register (r5) for the +0xCA=1/alloc-free-store/ARInit-arg block, and two
 * more independent materializations (r29, r30) cover the +0x9 and +0xA/
 * float-block regions. Tried, both zero-effect (byte-identical output):
 * (1) caching g_songBankState's base into a local before vs. after the
 * memset call - MWCC recomputes the address fresh post-call regardless;
 * (2) rewriting the whole function to reference `g_songBankState + N`
 * directly everywhere with NO persistent `base`/`engine` locals at all
 * (matching retail's own apparent no-single-local shape) - produced
 * byte-for-byte identical codegen to the cached-local version, confirming
 * MWCC's -O4 CSE unifies same-expression pointer arithmetic regardless of
 * C-level naming; not caching the SoundResampleEngine sub-pointer
 * separately (regressed, 135->138, in the pre-rewrite base-having
 * version). Two decomp-permuter sessions (~2300 and ~2200 iterations,
 * -j18, both genetic/population mode) each stalled without finding a
 * single strictly-better candidate - only same-score ties (declaration-
 * order/temp-insertion/statement-reordering mutations that reproduce
 * identical bytes). This is a genuine whole-function register-allocation
 * tie-break, not a source-level logic or missing-statement gap; closing it
 * would need either reproducing retail's exact per-region materialization
 * boundaries (unclear what real C source shape forces MWCC to split them
 * the way retail does) or a permuter run several times longer than what's
 * been tried so far.
 */
void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *)) {
    SoundResampleEngine *engine;
    u8 soundMode;

    memset(g_songBankState, 0, 0x468);
    g_songBankState[0xCA] = 1;

    *(void *(**)(u32)) (g_songBankState + 0x0) = alloc;
    *(void (**)(void *)) (g_songBankState + 0x4) = free;
    *(void *(**)(u32)) (g_songBankState + 0xC) = alloc;
    *(void (**)(void *)) (g_songBankState + 0x10) = free;

    ARInit((u32 *) (g_songBankState + 0x404), 8);
    MaybeInitAudioDmaQueue();
    AIInit(0);
    MaybeCacheTwoWordsFromCtx(g_songBankState + 0xC);

    fn_8011AFD4(0x3C, 0x28, 0x14, 1, 0, 0xC00000);

    soundMode = (u8) (OSGetSoundMode() ^ 1);
    g_songBankState[0xC9] = soundMode;
    g_songBankState[0xC9] = soundMode;
    OSSetSoundMode(soundMode ^ 1);
    fn_8010A30C(!soundMode);

    g_songBankState[0x8] = 0;
    MaybeStartDoubleVoiceFadeSafe(0, 0, 1, 0);

    g_songBankState[0x9] = 0;
    MaybeStartDoubleVoiceFadeSafe(0, 0, 0, 1);

    g_songBankState[0xA] = 0;
    g_songBankState[0x290] = 0;
    *(f32 *) (g_songBankState + 0x29C) = lbl_8029F154;
    *(f32 *) (g_songBankState + 0x2A4) = lbl_8029F158;
    *(f32 *) (g_songBankState + 0x2A0) = lbl_8029F15C;
    *(f32 *) (g_songBankState + 0x294) = lbl_8029F15C;
    *(f32 *) (g_songBankState + 0x298) = lbl_8029F160;

    engine = (SoundResampleEngine *) (g_songBankState + 0x2A8);
    engine->unk90 = 15;
    engine->unk94 = 0;
    engine->unk98 = 500;

    *(s32 *) (g_songBankState + 0xA4) = 0;
    *(f32 *) (g_songBankState + 0xB4) = lbl_8029F164;
    *(f32 *) (g_songBankState + 0xB8) = lbl_8029F168;
    *(f32 *) (g_songBankState + 0xBC) = lbl_8029F154;
    *(f32 *) (g_songBankState + 0xC4) = lbl_8029F15C;

    fn_8011F248(g_songBankState + 0x154);

    InitSoundResampleEngine(engine);

    fn_8010A3F8(0, (void *) fn_8011F1EC, g_songBankState + 0x154, 0xFF, 0,
                (void *) UpdateSoundResampleEngine, engine, 0xFF, 0);

    MaybeStartVoiceFadeSafe(0x7F, 0x64, 0xFF);
    g_songBankState[0x8] = 0x7F;
    MaybeStartDoubleVoiceFadeSafe(0x7F, 0x1F4, 1, 0);
    g_songBankState[0x9] = 0x7F;
    MaybeStartDoubleVoiceFadeSafe(0x7F, 0x1F4, 0, 1);

    g_songBankState[0xA] = 0x7F;
    g_songBankState[0xCA] = 0;
}
