#ifndef GAME_MUSICSTREAMSTATE_H
#define GAME_MUSICSTREAMSTATE_H

#include <dolphin/types.h>
#include <dolphin/dvd.h>

/**
 * Real per-frame music-stream (background audio) state machine's
 * persistent state blob (real backing storage: game/DolphinRuntimeState.c,
 * .bss, 0x70 bytes; was an opaque `u8 g_musicStreamState[0x70]` byte
 * array). Driven every frame by game/MaybeUpdateMusicStreamState.c's own
 * jump table over `phase`.
 *
 * Every field below is confirmed via a project-wide audit of every file
 * that reads/writes a `g_musicStreamState` byte offset directly:
 *  - phase: dispatch-case byte (0-6, see MaybeUpdateMusicStreamState.c's
 *    own top comment for the full state machine). Reset to 0 by
 *    InitMusicStreamState (TRUE 100%), then immediately kicked to 1.
 *  - rateFlagLow: bit 0 of the `flags` argument to
 *    MaybeRequestMusicStreamStart (TRUE 100%); read back by fn_800CDD30
 *    (the DVDPrepareStreamAsync callback, TRUE 100%) to decide whether to
 *    request an automatic end-of-stream stop.
 *  - rateSelect: bit 1 of that same `flags` argument, stored UNSHIFTED
 *    (0 or 2, not normalized to 0/1) - every consumer only ever tests
 *    `!= 0`, so the unshifted value never mattered. Selects between
 *    `g_songBankState[8]`/`[9]` (2 alternate per-rate-mode volume-scale
 *    constants) in MaybeUpdateMusicStreamState's cases 3/4.
 *  - requestFlag: set to 1 by MaybeRequestMusicStreamStart; cleared once
 *    the state machine's case 1 successfully calls DVDOpen. Also gates
 *    case 2/3's own "abort" branch (`requestFlag != 0` there means a NEW
 *    request has arrived mid-stream).
 *  - cancelFlag: set to 1 by MaybeSetDebugFlagByte0x4.c (`MaybeSetDebug
 *    FlagByte0x4`, name unconfirmed - only ever writes this one field);
 *    cleared and consumed by cases 2/3's own abort branch, same as
 *    `requestFlag`.
 *  - filename: raw pointer, set by MaybeRequestMusicStreamStart; passed
 *    to DVDOpen by case 1.
 *  - pendingRetry: u16 retry/frame counter, set to 0x20 once DVDOpen
 *    succeeds (case 1); decremented every call while case 4 is active
 *    (a "fade out over N frames while cancel is pending" counter), and
 *    also used directly as a weighting multiplier in case 4's own volume
 *    computation.
 *  - current/target/step: a u16 "ramp toward target" triplet (same idiom
 *    as game/MaybeUpdateVsArenaState.c's own tab-highlight fields),
 *    ticked unconditionally once per MaybeUpdateMusicStreamState call
 *    before the dispatch switch. Q8 fixed-point (0-0x7F00 range seen at
 *    every confirmed writer). `current` also feeds cases 3/4's own
 *    per-frame volume computation directly. Set by
 *    MaybeRequestMusicStreamStart (current=target=0x7F00, full volume,
 *    no ramp-in) and MaybeSetMusicStreamVolumeRamp (an actor-event-opcode-
 *    driven volume fade, see that file's own doc comment).
 *  - fileInfo: a real `DVDFileInfo` (cBlock/startAddr/length/callback,
 *    0x3C bytes), addressed directly by every DVDOpen/DVDPrepareStreamAsync/
 *    DVDCancelStreamAsync/DVDClose call in MaybeUpdateMusicStreamState.c.
 *  - pad50: genuinely unconfirmed trailing byte range (+0x50-+0x6F) - no
 *    consuming file anywhere in the project accesses any offset inside
 *    it - kept as plain byte padding per this project's own standing
 *    rule (kero_data_structure_not_just_bytes): don't guess a name/type
 *    for bytes with no confirmed access site.
 */
typedef struct MusicStreamState {
    u8 phase;           /* +0x00 */
    u8 rateFlagLow;      /* +0x01 */
    u8 rateSelect;       /* +0x02 - unshifted bit 1, only ever tested != 0 */
    u8 requestFlag;      /* +0x03 */
    u8 cancelFlag;       /* +0x04 */
    u8 pad5[3];          /* +0x05 - unconfirmed */
    void *filename;      /* +0x08 */
    u16 pendingRetry;    /* +0x0C */
    u16 current;         /* +0x0E - Q8 volume ramp */
    u16 target;          /* +0x10 */
    u16 step;            /* +0x12 */
    DVDFileInfo fileInfo; /* +0x14..+0x50 */
    u8 pad50[0x20];      /* +0x50 - unconfirmed */
} MusicStreamState; /* 0x70 bytes */

extern MusicStreamState g_musicStreamState;

#endif
