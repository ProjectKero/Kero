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
 * later instruction even though every operation/operand matches. Tried:
 * caching g_songBankState's base into a local before vs. after the
 * memset call (no change either way - MWCC recomputes the address fresh
 * post-call regardless), and not pre-caching the SoundResampleEngine
 * sub-pointer into a named local (regressed, 135->138). Not resolved
 * this pass - needs either a decomp-permuter run or identifying what
 * extra local retail's real source has that pushes it to exactly 4
 * live callee-saved registers instead of 6.
 */
void InitSoundBankState(void *(*alloc)(u32), void (*free)(void *)) {
    u8 *base;
    SoundResampleEngine *engine;
    u8 soundMode;

    memset(g_songBankState, 0, 0x468);
    base = g_songBankState;
    base[0xCA] = 1;

    *(void *(**)(u32)) (base + 0x0) = alloc;
    *(void (**)(void *)) (base + 0x4) = free;
    *(void *(**)(u32)) (base + 0xC) = alloc;
    *(void (**)(void *)) (base + 0x10) = free;

    ARInit((u32 *) (base + 0x404), 8);
    MaybeInitAudioDmaQueue();
    AIInit(0);
    MaybeCacheTwoWordsFromCtx(base + 0xC);

    fn_8011AFD4(0x3C, 0x28, 0x14, 1, 0, 0xC00000);

    soundMode = (u8) (OSGetSoundMode() ^ 1);
    base[0xC9] = soundMode;
    base[0xC9] = soundMode;
    OSSetSoundMode(soundMode ^ 1);
    fn_8010A30C(!soundMode);

    base[0x8] = 0;
    MaybeStartDoubleVoiceFadeSafe(0, 0, 1, 0);

    base[0x9] = 0;
    MaybeStartDoubleVoiceFadeSafe(0, 0, 0, 1);

    base[0xA] = 0;
    base[0x290] = 0;
    *(f32 *) (base + 0x29C) = lbl_8029F154;
    *(f32 *) (base + 0x2A4) = lbl_8029F158;
    *(f32 *) (base + 0x2A0) = lbl_8029F15C;
    *(f32 *) (base + 0x294) = lbl_8029F15C;
    *(f32 *) (base + 0x298) = lbl_8029F160;

    engine = (SoundResampleEngine *) (base + 0x2A8);
    engine->unk90 = 15;
    engine->unk94 = 0;
    engine->unk98 = 500;

    *(s32 *) (base + 0xA4) = 0;
    *(f32 *) (base + 0xB4) = lbl_8029F164;
    *(f32 *) (base + 0xB8) = lbl_8029F168;
    *(f32 *) (base + 0xBC) = lbl_8029F154;
    *(f32 *) (base + 0xC4) = lbl_8029F15C;

    fn_8011F248(base + 0x154);

    InitSoundResampleEngine(engine);

    fn_8010A3F8(0, (void *) fn_8011F1EC, base + 0x154, 0xFF, 0,
                (void *) UpdateSoundResampleEngine, engine, 0xFF, 0);

    MaybeStartVoiceFadeSafe(0x7F, 0x64, 0xFF);
    base[0x8] = 0x7F;
    MaybeStartDoubleVoiceFadeSafe(0x7F, 0x1F4, 1, 0);
    base[0x9] = 0x7F;
    MaybeStartDoubleVoiceFadeSafe(0x7F, 0x1F4, 0, 1);

    base[0xA] = 0x7F;
    base[0xCA] = 0;
}
