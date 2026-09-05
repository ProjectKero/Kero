#include <dolphin/types.h>

/* g_useAsyncDvdRead (0x8029C054, was misnamed g_useSyncDvdRead - the old
 * name had the polarity backwards; RESOLVED 2026-09-05) selects between
 * ServiceStreamBuffer's/fn_8012E88C's sync vs async DVD read path (see
 * game/StreamBuffer.c) - nonzero selects the async DVDReadAsyncPrio +
 * status-polling-loop path, zero selects the plain synchronous DVDReadPrio
 * path, confirmed via direct disasm of all 3 real read call sites (true
 * 100%/raw_bytes_match IDENTICAL on both files there). This file's own 2
 * setters are pure passthrough stores (also true 100%), independently
 * re-verified byte-for-byte against ground truth here: SetSyncDvdRead
 * (formerly SetAsyncDvdRead - renamed to match its real confirmed effect,
 * `stw r0, g_useAsyncDvdRead` with r0=0) forces the flag to 0, i.e. it
 * switches ON the plain-synchronous path (no async polling) - the OPPOSITE
 * of what its old name claimed. SetDvdReadMode's parameter is a raw
 * passthrough (`stw r3, g_useAsyncDvdRead`); every real caller found so far
 * (game/GameBoot.c, game/HubTransitionEntry.c, game/LevelState.c,
 * game/PicwickState.c, game/ShopState.c - all 5 confirmed via direct DOL
 * bytes to pass literal `li r3, 1` immediately before the `bl`) passes 1,
 * i.e. requests the ASYNC+polling path for the duration of that state's own
 * DVD asset-loading phase, then calls SetSyncDvdRead() afterward to restore
 * the plain-sync default. The real reason a big asset load wants the
 * async+polling path rather than a plain blocking read: the polling loop
 * (see game/StreamBuffer.c/game/fn_8012E88C.c) services
 * g_dvdStreamStatusCallback on every iteration while waiting - the same
 * hook game/DiscErrorMessage.c's SetDvdStreamStatusCallback registers a
 * disc-error/reset-message poll onto - so a lengthy loading-screen read can
 * detect and report a disc error (tray opened, read failure) while it
 * waits, which a single blocking DVDReadPrio call could not do.
 * game/MainLoop.c's own one-time `g_useAsyncDvdRead = 0;` at boot (right
 * before it calls game/GameBoot.c's MaybeRunBootSequence, which itself
 * flips the flag to 1 partway through its own multi-stage loading sequence
 * and back to 0 once its progress bar completes) establishes this same
 * "0 = default plain-sync" baseline, consistent with everything above.
 * Dropping the "Maybe" prefix here (unlike most other descriptively-named
 * functions in this project, where the prefix stays even at true 100%
 * because the semantic role is still somewhat inferred - see
 * MaybeSetChannelParams/SetRenderOption) since both bodies are a single
 * trivial store, self-evident from the code alone. Graduated out of
 * game/sweep/sweep_8012E548.c per this project's sweep-file-graduation
 * convention. */
extern s32 g_useAsyncDvdRead;

void SetSyncDvdRead(void) {
    g_useAsyncDvdRead = 0;
}

void SetDvdReadMode(s32 useAsync) {
    g_useAsyncDvdRead = useAsync;
}
