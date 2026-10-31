#ifndef GAME_MUSICSTREAMSTATE_H
#define GAME_MUSICSTREAMSTATE_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>

/* MusicStreamState.phase: the DVD music stream's state machine. */
typedef enum MusicStreamPhase {
    MUSIC_STREAM_PHASE_PENDING = 0,   /* a DVD command is outstanding; its callback sets the next phase */
    MUSIC_STREAM_PHASE_OPEN = 1,      /* waits for a request, then opens the file */
    MUSIC_STREAM_PHASE_PREPARE = 2,   /* prepares the stream (or aborts on a cancel or a new request) */
    MUSIC_STREAM_PHASE_PLAYING = 3,   /* sets the AI stream volume every frame */
    MUSIC_STREAM_PHASE_FADE_OUT = 4,  /* fades out over `pendingRetry` frames */
    MUSIC_STREAM_PHASE_CANCEL = 5,    /* cancels the stream */
    MUSIC_STREAM_PHASE_CLOSE = 6      /* closes the file and returns to OPEN */
} MusicStreamPhase;

/**
 * Persistent state of the per-frame music-stream (background audio) state
 * machine (g_musicStreamState, defined in game/DolphinRuntimeState.c).
 * Driven every frame by UpdateMusicStreamState's jump table over `phase`.
 *
 *  - phase: dispatch-case byte (0-6, see UpdateMusicStreamState's
 *    own top comment for the full state machine). Reset to 0 by
 *    InitMusicStreamState, then immediately kicked to 1.
 *  - rateFlagLow: bit 0 of the `flags` argument to
 *    RequestMusicStreamStart; read back by OnMusicStreamPrepared
 *    (the DVDPrepareStreamAsync callback) to decide whether to
 *    request an automatic end-of-stream stop.
 *  - rateSelect: bit 1 of that same `flags` argument, stored UNSHIFTED
 *    (0 or 2, not normalized to 0/1) - every consumer only ever tests
 *    `!= 0`. Selects between
 *    `g_songBankState[8]`/`[9]` (2 alternate per-rate-mode volume-scale
 *    constants) in UpdateMusicStreamState's cases 3/4.
 *  - requestFlag: set to 1 by RequestMusicStreamStart; cleared once
 *    the state machine's case 1 successfully calls DVDOpen. Also gates
 *    case 2/3's own "abort" branch (`requestFlag != 0` there means a NEW
 *    request has arrived mid-stream).
 *  - cancelFlag: set to 1 by CancelMusicStream (which writes only this
 *    field); cleared and consumed by cases 2/3's own abort branch, same as
 *    `requestFlag`.
 *  - filename: raw pointer, set by RequestMusicStreamStart; passed
 *    to DVDOpen by case 1.
 *  - pendingRetry: u16 retry/frame counter, set to 0x20 once DVDOpen
 *    succeeds (case 1); decremented every call while case 4 is active
 *    (a "fade out over N frames while cancel is pending" counter), and
 *    also used directly as a weighting multiplier in case 4's own volume
 *    computation.
 *  - current/target/step: a u16 "ramp toward target" triplet (same idiom
 *    as UpdateVsArenaState's own tab-highlight fields),
 *    ticked unconditionally once per UpdateMusicStreamState call
 *    before the dispatch switch. Q8 fixed-point (0-0x7F00 range).
 *    `current` also feeds cases 3/4's own
 *    per-frame volume computation directly. Set by
 *    RequestMusicStreamStart (current=target=0x7F00, full volume,
 *    no ramp-in) and SetMusicStreamVolumeRamp (an actor-event-opcode-
 *    driven volume fade, see its doc comment).
 *  - fileInfo: a `DVDFileInfo` (cBlock/startAddr/length/callback,
 *    0x3C bytes), addressed directly by every DVDOpen/DVDPrepareStreamAsync/
 *    DVDCancelStreamAsync/DVDClose call in UpdateMusicStreamState.
 *  - pad50: trailing bytes (+0x50-+0x6F) that nothing reads or writes.
 */
typedef struct MusicStreamState {
    u8 phase;           /* +0x00: a MusicStreamPhase */
    u8 rateFlagLow;      /* +0x01 */
    u8 rateSelect;       /* +0x02 - unshifted bit 1, only ever tested != 0 */
    u8 requestFlag;      /* +0x03 */
    u8 cancelFlag;       /* +0x04 */
    void *filename;      /* +0x08 */
    u16 pendingRetry;    /* +0x0C */
    u16 current;         /* +0x0E - Q8 volume ramp */
    u16 target;          /* +0x10 */
    u16 step;            /* +0x12 */
    DVDFileInfo fileInfo; /* +0x14..+0x50 */
    u8 pad50[0x20];      /* +0x50 - unused */
} MusicStreamState; /* 0x70 bytes */


#endif
