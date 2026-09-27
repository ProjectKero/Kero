#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/SoundBankState.h"
#include "game/fn_800CD660.h"
#include <musyx/musyx.h>

/**
 * @note Address: 0x800CD660
 * @note Size: 0xBC
 *
 * Registers a new active ambient/BGM track entry in g_songBankState's
 * own track-slot array: a real, previously-unconfirmed array living at
 * absolute offset +0x344 (currently modeled as unconfirmed
 * `pad344[0x404-0x344]` in include/game/SoundBankState.h - kept as raw
 * offsets here rather than widening that shared struct on this single
 * function's evidence), 0x18-byte stride, indexed by a running count
 * byte at +0xC8 (also currently unconfirmed padding there).
 *
 * `handle` is really a blob base pointer (despite its `u32` type):
 * reads 4 relative offsets from its own +0x4/+0x8/+0xC/+0x10 fields,
 * adds each to `handle` itself to get 4 absolute pointers, and stores
 * them into the new entry's own +0x8/+0xC/+0x10/+0x14 sub-fields
 * (relative to the entry's own +0x344 base) alongside `trackId` at
 * +0x0. Calls sndPushGroup with those 3 of the 4 pointers (prj_data,
 * samples, sampdir, pool - `trackId` truncated to 16 bits doubles as
 * the group id), ignoring its return value, then reallocates `handle`
 * down to the same size used for the 4th pointer and caches the result
 * into the entry's own +0x4 sub-field. Returns the pre-increment count
 * (the new entry's own index).
 *
 * Confirmed callers: game/AmbientSoundChannel_2.c and
 * game/LoadAndPlayAmbientTrackFromDvd.c (both
 * `fn_800CD660(track->id, handle)`).
 *
 * @note Match: 80.74% (fuzzy) - the whole body from the count/entry
 * computation onward is byte-identical (closed a 26-insn gap via an
 * explicit `entry2 = entry + 0x344` local reused for the 3 accesses
 * that come after `entry`'s own register is clobbered by a reload,
 * plus a declaration-order fix for entry/entry2 themselves). The
 * remaining 10/51 residual is confined to the prologue: retail
 * computes `(u16)trackId` into a scratch register, saves r29-r31,
 * *then* moves the scratch into its final register, while this
 * compile always folds that into one direct move regardless of
 * source ordering tried. Not chased further this pass.
 */
s32 fn_800CD660(s32 trackId, u32 handle) {
    u16 gid = (u16) trackId;
    u8 *base = (u8 *) &g_songBankState;
    u8 *entry2;
    u8 count = base[0xC8];
    u8 *entry = base + count * 0x18;
    u8 *h = (u8 *) handle;
    void *prjData;
    void *samples;

    entry2 = entry + 0x344;

    base[0xC8] = count + 1;
    *(u16 *) (entry + 0x344) = gid;

    *(u8 **) (entry + 0x34C) = h + *(u32 *) (h + 0x4);
    *(u8 **) (entry + 0x350) = h + *(u32 *) (h + 0x8);
    *(u8 **) (entry + 0x354) = h + *(u32 *) (h + 0xC);
    *(u8 **) (entry + 0x358) = h + *(u32 *) (h + 0x10);

    prjData = *(void **) (entry + 0x34C);
    samples = *(void **) (entry + 0x358);
    sndPushGroup(prjData, gid, samples,
                 *(void **) (entry2 + 0xC), *(void **) (entry2 + 0x10));

    *(void **) (entry2 + 0x4) = Z_Realloc((void *) handle, *(u32 *) (h + 0x10));

    return count;
}
