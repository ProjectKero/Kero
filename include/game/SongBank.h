#ifndef _GAME_SONGBANK
#define _GAME_SONGBANK

#include <dolphin/types.h>

/* Real, previously-unidentified in-game music/song-bank subsystem - the
 * "audio sample-bank loader" this project's asset-loading investigation
 * was looking for. See src/game/SongBankTable.c/LoadSongBank.c for
 * the full disasm-confirmed writeup (both cross-checked against m2c's
 * own independent read of the same bytes).
 *
 * `LoadSongBank` (was fn_800CBB88, real caller: game/GameBoot.c's
 * own boot-sequence state machine, case 6 - run once at boot, right after
 * starting the ambient track in case 5) is the real driver: it
 * initializes a 16-entry table, loads `songs.pack` (the last of the 12
 * DVD-asset-descriptor slots at .sdata:0x8029BC50-0x8029BC7C - see
 * game/HubTransitionEntry.c's own comment for the full slot list) via
 * game/LoadDvdAssetEntry.c, and - unlike every other known
 * LoadDvdAssetEntry caller - does NOT free the decompressed buffer
 * afterward (kept alive at `g_songBankBuffer` indefinitely; audio sample data
 * is presumably read/streamed directly out of this buffer by whatever
 * plays each song, unlike the texture .cat loaders which copy their
 * decoded sub-images out to VRAM/a texture cache and can free the source
 * buffer right away). Reads 16 consecutive u32 offsets from the
 * decompressed buffer starting at `buf+4` (buf[1]..buf[16], the same
 * "leading offset table" convention as every other .cat/.pack loader in
 * this project) to get each song's own raw data pointer within the
 * buffer, and pairs each with 2 words from a parallel 16-entry x 8-byte
 * metadata table (`lbl_801678B8`, real per-entry meaning not yet
 * confirmed - the destination fields are 16-bit but the source table is
 * read as 2 full 32-bit words, so either the upper halves are unused
 * padding or there's a real, not-yet-understood truncation happening on
 * import from wherever this table was authored).
 */
typedef struct SongBankEntry {
    /* 0x00 */ void *data;    /* pointer into the still-resident songs.pack buffer */
    /* 0x04 */ u16 field0;    /* real meaning unconfirmed - low 16 bits of lbl_801678B8[i].w0; CORRECTED 2026-09-11 from s16 to u16 - game/AcquireSoundChannel.c's own real caller reads this via a bare `lhz` (no sign-extend) straight into a u16 call argument, confirming unsigned */
    /* 0x06 */ u16 field1;    /* real meaning unconfirmed - low 16 bits of lbl_801678B8[i].w1; same u16 correction as field0, same caller */
    /* 0x08 */ u32 handle;    /* -1 = "not (yet) playing/loaded" sentinel, set by MaybeInitSongBankTable - presumably mutated by the still-unfound playback code. CORRECTED 2026-09-11 from s32 to u32 - every real `handle == -1`/`!= -1` check (game/AcquireSoundChannel.c's 3 functions) compiles via the `addis r0,rX,1; cmplwi r0,0xffff` idiom, which is MWCC's real codegen for an UNSIGNED 32-bit comparison against -1 (cmplwi's immediate can't hold 0xFFFFFFFF directly, so the addis pre-biases the value into cmplwi's 16-bit range) - a signed field would compile to a plain `cmpwi rX,-1` instead. */
    /* 0x0c */ u8 pad[0x20];  /* real fields not yet confirmed - likely runtime playback state (position/volume/DSP voice handle); game/AcquireSoundChannel.c's own AcquireSoundChannel writes 3 of these bytes (offsets 0x0/0xE/0x10 relative to pad) as part of an sndSeqPlayEx request block - see that file's own top comment */
} SongBankEntry; /* size 0x2c */

typedef struct SongBankSourceEntry {
    s32 w0;
    s32 w1;
} SongBankSourceEntry;

/* Lazily allocates (via the function pointer at g_songBankState+0x0, called
 * with `count * sizeof(SongBankEntry)` as its own single argument -
 * presumably GameHeapAlloc or an equivalent wrapper, real target not
 * independently confirmed) and zero-initializes a `count`-entry
 * SongBankEntry table if g_songBankState+0x464 (the cached table pointer)
 * isn't already set, then sets every entry's own `handle` field to -1.
 * No-op if the table already exists (a real once-only guard, not a fresh
 * decompile guess - retail never re-allocates or re-zeroes on a 2nd
 * call). Sole known caller: LoadSongBank(16).
 */
void MaybeInitSongBankTable(s32 count);

/* Fills SongBankEntry[index]'s data/field0/field1 (leaving `handle`
 * alone). Sole known caller: LoadSongBank's own per-song loop.
 *
 * CORRECTED 2026-09-10: field0/field1 are `s32`, not `s16` - the callee's
 * own body (`entry->field0 = field0;` onto a real `s16` struct field)
 * compiles identically either way (the truncating `sth` store happens
 * regardless of the parameter's own declared width), so its TRUE 100%
 * status never actually proved the s16 signature. The real caller-side
 * disasm (game/LoadSongBank.c) settles it: retail passes the raw
 * 32-bit `lbl_801678B8[i].w0`/`w1` words with NO `extsh` truncation
 * before the call - confirming the real parameter type is `s32`.
 */
void SetSongBankEntry(s32 index, s32 field0, s32 field1, void *data);

/* The real song-bank boot-time loader - see this header's own top
 * comment for the full writeup. Sole known caller: game/GameBoot.c's
 * boot-sequence switch, case 6.
 */
void LoadSongBank(void);

/* The decompressed songs.pack buffer, loaded by LoadSongBank and never freed. */
extern void *g_songBankBuffer;

#endif
