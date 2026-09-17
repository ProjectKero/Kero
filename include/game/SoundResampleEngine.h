#ifndef GAME_SOUNDRESAMPLEENGINE_H
#define GAME_SOUNDRESAMPLEENGINE_H

#include <dolphin/types.h>

/* Per-channel 4-tap resample scratch state, confirmed via ground-truth
 * disasm of MaybeResampleChannelSingleAdvance/MaybeResampleChannelDoubleAdvance (game/SoundResample.c). A 128-entry
 * table of 4-float interpolation coefficient sets (lbl_8025E3D0, real
 * declared size 0x800 = 128*0x10) is indexed by the top bits of `phase`;
 * each output sample is a weighted sum of the last 4 raw source samples
 * (converted s32->f32 via the standard PPC magic-bias-double trick), and
 * `phase` overflowing (wrapping past 0xFFFFFFFF) signals "advance to the
 * next source sample" (a classic DDS/phase-accumulator resampler). */
typedef struct ResampleChannelState {
    s32 *outCursor;    /* +0x00 - running output write cursor; advances by
                         * 1 sample (4 bytes) per interpolated output. */
    s32 *srcSamples;    /* +0x04 - base of this channel's 480-sample
                          * circular raw source buffer. */
    s32 *history;        /* +0x08 - pointer to the 3 saved raw taps
                           * (oldest 3 of the 4-sample window), carried
                           * over between calls. */
    u32 phase;             /* +0x0C - fractional phase accumulator; a
                             * carry out of the top bit means "advance". */
    s32 sampleIndex;        /* +0x10 - current read index into
                              * srcSamples. */
    u32 phaseStep;            /* +0x14 - per-output-sample phase
                                * increment for this frame. */
    s32 modeSelector;          /* +0x18 - (stepRatio>>16)+1, set by the
                                 * caller to pick MaybeResampleChannelSingleAdvance vs
                                 * MaybeResampleChannelDoubleAdvance; not read by either
                                 * resampler itself. */
    s32 sampleLimit;             /* +0x1C - wraparound limit for
                                   * sampleIndex (480). */
    s32 wrapIndex;                 /* +0x20 - value sampleIndex resets to
                                     * on wraparound (0). */
} ResampleChannelState;

/* The real per-frame mixer/engine state driving 3 parallel
 * ResampleChannelState channels - confirmed via ground-truth disasm of
 * InitSoundResampleEngine (init) and UpdateSoundResampleEngine (per-frame update), both
 * game/SoundResample.c. Field roles beyond the resample-critical ones are
 * still only partially confirmed (see that file's own comments). */
typedef struct SoundResampleEngine {
    void *chanBuf[3][3];   /* +0x00 - 3 channels x 3 rotating 0x280-byte
                             * segments of one 0x780-byte circular sample
                             * buffer per channel; chanBuf[n][0] is always
                             * each channel's buffer base (used as
                             * ResampleChannelState.srcSamples - the
                             * 480-sample circular buffer spans all 3
                             * segments). */
    u8 activeSegment;        /* +0x24 - rotates 0,1,2: which segment index
                               * receives this frame's freshly-copied-in
                               * samples. */
    u8 pad25[3];
    s32 history[3][4];         /* +0x28 - per-channel ResampleChannelState
                                 * history (only the first 3 words of each
                                 * 4-word group are used/written back; the
                                 * 4th is never touched by this cluster). */
    s32 sharedPhase;              /* +0x58 - frame-shared phase-accumulator
                                    * seed, copied into ch.phase at the top
                                    * of each channel's turn. */
    s32 sharedSampleIndex;          /* +0x5C - frame-shared sample-index
                                      * seed (kept mod 480), copied into
                                      * ch.sampleIndex at the top of each
                                      * channel's turn. */
    s32 stepRatio;                    /* +0x60 - Q16.16 fixed-point
                                        * pitch/rate ratio for this frame;
                                        * periodically negated for drift
                                        * correction. */
    s32 driftCounter;                   /* +0x64 - counts down; on
                                          * reaching 0, reloads from
                                          * driftPeriod and flips
                                          * stepRatio's sign. */
    u32 driftPeriod;                      /* +0x68 - reload value for
                                            * driftCounter. */
    ResampleChannelState ch;                /* +0x6C - scratch per-channel
                                              * resample state, reused in
                                              * turn for each of the 3
                                              * channels. */
    u32 unk90;                                /* +0x90 - caller-supplied
                                                * config, read-only here. */
    u32 unk94;                                  /* +0x94 - caller-supplied
                                                  * config, read-only
                                                  * here. */
    u32 unk98;                                    /* +0x98 -
                                                     * caller-supplied
                                                     * config, read-only
                                                     * here. */
} SoundResampleEngine;

/* The 3-channel batch of pending 20-record (0x20-byte stride) "next
 * chunk" source data bulk-copied into a SoundResampleEngine's chanBuf
 * each frame - confirmed via UpdateSoundResampleEngine's ground-truth disasm. */
typedef struct SoundResamplePendingChunks {
    void *chan[3]; /* +0x00/+0x04/+0x08 - pointer to 20 32-byte records
                    * (480 bytes = one chanBuf segment) of pending raw
                    * sample data for each of the 3 channels. */
} SoundResamplePendingChunks;

extern const f32 lbl_8025E3D0[128][4];

#endif
