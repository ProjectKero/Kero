#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeAcquireSoundChannel.h"
#include "game/MaybeReleaseSoundChannel.h"
#include "game/MaybeSetSoundChannelVolume.h"
#include "game/MaybeSetSoundObjectVolumeSafe.h"
#include "game/SongBank.h"

extern u8 lbl_80269A00[0x480];

extern s32 MaybeFindAndAllocateSoundObject(u16 arg0, u16 arg1, s32 arg2, void *arg3, u8 arg4);
extern void MaybeReleaseSoundObjectSafe(s32 arg0);

/* RESOLVED 2026-09-11: despite the "SoundChannel" name, `channel` here is
 * really an index into the SAME SongBankEntry table (lbl_80269A00+0x464,
 * 0x2C-byte stride) game/SongBankTable.c already confirmed - the
 * `entry->handle == -1` sentinel check matches SongBankEntry.handle
 * exactly. These 3 functions are the song bank's own lazy sound-object
 * acquire/release/volume-set trio, each indexing the table fresh from the
 * cached lbl_80269A00+0x464 pointer (same "reload every time, never cache
 * across a call" convention SongBankTable.c's own functions use) and
 * driving a per-song sound-object handle through
 * MaybeFindAndAllocateSoundObject / MaybeReleaseSoundObjectSafe /
 * MaybeSetSoundObjectVolumeSafe.
 *
 * MaybeAcquireSoundChannel writes 3 fields into entry->pad (offsets 0xC/
 * 0x1A/0x1C relative to the entry, i.e. the first 3 bytes of an
 * MaybeFindAndAllocateSoundObject request block passed as its own arg3
 * out-param) before allocating - NOT the same fully-typed
 * SoundEventExtraParams struct src/dsp/MaybeDispatchSoundObjectEvent.c
 * already declares for a different caller (that struct's own 4 fields end
 * 2 bytes short of this call's 0xE offset), so left as raw M2C_FIELD
 * offsets here rather than guessing at a merged/extended struct shape.
 * SongBankEntry.pad's remaining bytes (past 0x1C) are still unconfirmed.
 */

/**
 * @note Address: 0x800CD71C
 * @note Size: 0x7C
 *
 * Lazily allocates a sound object for SongBankEntry[channel] if it isn't
 * already allocated (entry->handle == -1), then returns the entry's
 * current handle either way - the freshly acquired one, or the
 * already-allocated one if this call was a no-op.
 */
s32 MaybeAcquireSoundChannel(s32 channel) {
    SongBankEntry *entry = &((SongBankEntry *) *(void **) (lbl_80269A00 + 0x464))[channel];
    u32 handle = entry->handle;

    if (handle == -1) {
        M2C_FIELD(entry, s32 *, 0xC) = 4;
        M2C_FIELD(entry, u16 *, 0x1A) = 0;
        M2C_FIELD(entry, u8 *, 0x1C) = 0x7F;
        handle = MaybeFindAndAllocateSoundObject(entry->field0, entry->field1, (s32) entry->data, &entry->pad[0], 0);
        entry->handle = handle;
    }
    return handle;
}

/**
 * @note Address: 0x800CD798
 * @note Size: 0x54
 *
 * Releases SongBankEntry[channel]'s sound object (if currently allocated)
 * and resets its handle back to the "not allocated" sentinel.
 */
void MaybeReleaseSoundChannel(s32 channel) {
    SongBankEntry *entry = &((SongBankEntry *) *(void **) (lbl_80269A00 + 0x464))[channel];

    if (entry->handle != -1) {
        MaybeReleaseSoundObjectSafe(entry->handle);
        entry->handle = -1;
    }
}

/**
 * @note Address: 0x800CD7EC
 * @note Size: 0x74
 *
 * Sets SongBankEntry[channel]'s sound object volume/pan if currently
 * allocated. Real return type confirmed s32 by this file's own
 * MaybeSetSoundChannelVolume.h header comment (a caller elsewhere
 * meaningfully forwards the result); when the entry isn't allocated
 * (handle == -1) the function falls off the end with no explicit return,
 * matching retail's own real codegen for this path.
 *
 * NonMatching: 20/29 words differ, but every instruction, operand
 * immediate, and control-flow edge matches retail one-for-one - this is a
 * pure register-allocation tie-break. Retail evacuates `pan` (r4) into r8
 * before computing the table entry address, freeing r4/r3 for that
 * computation; this compile keeps `pan` in r4 throughout and computes the
 * address into r6/r7 instead, cascading into a few extra `mr` shuffles
 * before the final call. Tried and rejected: caching `table[channel].handle`
 * into a named local (matches MaybeAcquireSoundChannel's own fix, no
 * effect here), pre-copying `pan` into a local first (no effect), and
 * computing the entry pointer via explicit byte-offset arithmetic instead
 * of array indexing (regressed to a 4th-word length mismatch, an `lwzx`
 * fused-index load instead of retail's separate add+lwz). Not chased
 * further with a permuter given this file's scope.
 */
s32 MaybeSetSoundChannelVolume(s32 channel, s32 pan, s32 volume) {
    SongBankEntry *table = *(void **) (lbl_80269A00 + 0x464);

    if (table[channel].handle != -1) {
        u8 pab = (pan * 0x7F) >> 8;
        u8 mode = (pan != 0) ? 0 : 2;
        MaybeSetSoundObjectVolumeSafe(pab, (u16) volume, table[channel].handle, mode);
    }
}
