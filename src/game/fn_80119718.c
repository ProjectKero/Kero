#include <dolphin/types.h>
#include "game/fn_80119718.h"
#include "game/DebugMarkerRecord.h"
#include "game/SoundCriticalSection.h"

extern u8 fn_80108F00(void);

extern DebugMarkerRecord lbl_8028D4A0; /* .bss, 0x50 bytes - shared default record used by every one-shot (a0==0) caller */
extern DebugMarkerRecord *lbl_8029C6D8; /* list head - see game/ResetDebugMarkerEventState.c's own scalar-typed reset of this same address to 0 */

extern f32 lbl_8029FC50; /* max-range threshold compared against the computed distance */
extern f32 lbl_8029FC70;
extern f32 lbl_8029FC74;
extern f32 lbl_8029FC84;
extern f32 lbl_8029FC88;
extern f32 lbl_8029FC8C;

/* Real signature/param roles unconfirmed beyond the call shape here - always
 * called with the same 6 args (rec, &distance, &pitch, &panA, &unused,
 * &panB), still-undecompiled. */
extern void fn_801190AC(DebugMarkerRecord *rec, f32 *distance, f32 *pitch, f32 *panA, f32 *unused, f32 *panB);

extern s32 fn_80108F34(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 fn_80108FFC(s32 arg0, s32 arg1, s32 arg2);
extern s32 fn_801090E0(s32 arg0, s32 arg1, s32 arg2);

/**
 * @note Address: 0x80119718
 * @note Size: 0x3F8
 * @note Match: 65% (fuzzy)
 *
 * The real "marker record" builder beneath InvokeDebugMarkerWrapper/
 * fn_80119B68/game/fn_800CD290.c. Fills in the common fields of either a
 * caller-supplied record (`a0` nonzero - e.g. ActorType13ExtraData's own
 * marker+4 region) or the single shared default instance `lbl_8028D4A0`
 * (`a0` zero), then branches on which kind it is:
 *
 * - `a0 == 0` (every currently-known MaybeInvokeMarker-style caller):
 *   allocates a sound channel (fn_80108F34) sized from `flags16`/a fixed
 *   priority/an "always full volume" literal, bails out (-1) if the
 *   allocation fails or the computed distance (fn_801190AC's first output)
 *   exceeds `lbl_8029FC50`, then derives volume/pan/pitch from the
 *   remaining fn_801190AC outputs and sets them via fn_80108FFC/
 *   fn_801090E0, plus any extra per-entry commands in `commandList`.
 *   Returns the channel handle.
 * - `a0 != 0` (game/fn_800CD290.c's own SpawnActorMarker path): just links
 *   the record onto the shared doubly-linked list (`lbl_8029C6D8` head),
 *   stashes `commandList` for later, and returns -1 immediately - no sound
 *   is played synchronously; whatever later drives this list (still
 *   unfound) presumably consumes it. CONFIRMED live via RAM watch: with
 *   g_debugMarkerEnabled forced to 1 via Gecko code, lbl_8029C6D8 visibly
 *   changes from 0 to a real pointer during gameplay (observed right as
 *   the frog is about to jump), matching this exact insert-at-head path.
 *
 * Entirely gated by g_debugMarkerEnabled at both existing call sites
 * (InvokeDebugMarkerWrapper/fn_80119B68) - dead in retail's shipped data.
 *
 * NonMatching first pass (65% fuzzy): retail's real body has a genuinely
 * different top-level branch layout for the `a0 != 0` insert-into-list
 * case (interleaved earlier alongside the a0==0 field-fill code rather
 * than as one late sequential block) that this pass didn't fully
 * reproduce - control flow and every field offset/global cross-checked
 * against ground-truth disasm, register-level scheduling not chased.
 */
s32 fn_80119718(s32 a0, void *pos, void *copy, s32 a3, u16 flags16, u32 taggedFlags16, u8 flags8, s32 a7, s32 a8, s32 a9, s32 a10, f32 extraFloat, f32 a11, void *commandList, u8 unk46) {
    DebugMarkerRecord *rec;
    f32 distance;
    f32 pitch;
    f32 panA;
    f32 unused;
    f32 panB;
    s32 channel;
    u16 pitchWord;

    EnterSoundCriticalSection();

    rec = (a0 == 0) ? &lbl_8028D4A0 : (DebugMarkerRecord *) a0;

    rec->flags = a3;
    rec->posX = ((s32 *) pos)[0];
    rec->posY = ((s32 *) pos)[1];
    rec->posZ = ((s32 *) pos)[2];
    rec->copy0 = ((s32 *) copy)[0];
    rec->copy1 = ((s32 *) copy)[1];
    rec->copy2 = ((s32 *) copy)[2];
    rec->extraFloat = extraFloat;
    rec->flags16 = flags16;
    rec->volumeParam = lbl_8029FC8C * (f32) flags8;
    rec->volumeParam2 = lbl_8029FC8C * (f32) (u8) a7;
    rec->unk38 = a11;
    rec->taggedFlags16 = taggedFlags16;
    rec->someRef = (void *) a10;
    rec->unk46 = unk46;

    if (a0 == 0) {
        if (rec->someRef != NULL && *((u8 *) rec->someRef + 0x1c) == 0xFF) {
            ExitSoundCriticalSection();
            return -1;
        }

        fn_801190AC(rec, &distance, &pitch, &panA, &unused, &panB);

        if (lbl_8029FC50 == distance) {
            ExitSoundCriticalSection();
            return -1;
        }

        channel = fn_80108F34(rec->flags16, 0x7F, 0x40,
                               (rec->someRef != NULL) ? *((u8 *) rec->someRef + 0x1c) : rec->unk46,
                               (rec->flags >> 4) & 1);
        rec->channelHandle = channel;
        if ((u32) (channel + 0x10000) == 0xFFFFFFFFU) {
            ExitSoundCriticalSection();
            return -1;
        }

        if (rec->flags & 0x100000) {
            s32 vol = (s32) (lbl_8029FC70 * (rec->volumeScale * distance));
            fn_80108FFC(channel, 7, ((u8) vol <= 0x7F) ? vol : 0x7F);
        } else {
            s32 vol = (s32) (lbl_8029FC70 * distance);
            fn_80108FFC(channel, 7, ((u8) vol <= 0x7F) ? vol : 0x7F);
        }

        {
            s32 vol = (s32) (lbl_8029FC84 * (lbl_8029FC74 + panA));
            fn_80108FFC(channel, 0xA, ((u8) vol <= 0x7F) ? vol : 0x7F);
        }

        {
            s32 vol = (s32) (lbl_8029FC84 * (lbl_8029FC74 - panB));
            fn_80108FFC(channel, 0x83, ((u8) vol <= 0x7F) ? vol : 0x7F);
        }

        pitchWord = (u16) (lbl_8029FC88 * pitch);
        fn_801090E0(channel, 0x84, (pitchWord <= 0x3FFF) ? pitchWord : 0x3FFF);

        if (rec->commandList != NULL) {
            u8 *entry = (u8 *) rec->commandList + 4;
            u8 count = *(u8 *) rec->commandList;
            u8 i;
            for (i = 0; i < count; i++) {
                u8 kind = entry[0];
                u16 value = *(u16 *) (entry + 2);
                if (kind < 0x40 || kind == 0x80 || kind == 0x84) {
                    fn_801090E0(channel, kind, value);
                } else {
                    fn_80108FFC(channel, kind, value);
                }
                entry += 4;
            }
        }

        ExitSoundCriticalSection();
        return rec->channelHandle;
    }

    rec->next = lbl_8029C6D8;
    if (lbl_8029C6D8 != NULL) {
        lbl_8029C6D8->prev = rec;
    }
    rec->prev = NULL;
    lbl_8029C6D8 = rec;
    rec->commandList = commandList;
    rec->channelHandle = -1;
    rec->unk48 = 0;
    rec->flags |= 0x30000;
    rec->unk47 = fn_80108F00();
    ExitSoundCriticalSection();
    return -1;
}
