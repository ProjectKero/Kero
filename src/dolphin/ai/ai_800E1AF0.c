/* Custom audio-DMA request queue layered on top of ARRegisterDMACallback
 * (dolphin/ar/ar.c - was fn_800DFF78, real identity now confirmed AR's own
 * function, see that file's own comment) - not raw Dolphin SDK source
 * itself (no equivalent found in pikmin2's identical SDK build), but
 * genuinely understood: two singly-linked FIFO queues of pending DMA
 * request nodes (struct layout: +0x00 next, +0x04/+0x08 opaque fields
 * copied straight from the enqueue call's own arguments, +0x08 doubles as
 * a "which argument order" flag, +0x10/+0x14/+0x18 the 3 real payload
 * words handed to ARStartDMA (dolphin/ar/ar.c - was fn_800DFFBC, real
 * 4-arg signature confirmed here: flag/type, then the 2 payload words in
 * flag-dependent order, then the +0x18 length word), +0x1C completion
 * callback, defaulting to the real Nop_800E1AEC stub when the caller
 * passes none). ARStartDMA dispatches the actual DMA/mixer work; this file
 * only manages the request queue and the "is anything in flight"
 * bookkeeping (lbl_8029C470/lbl_8029C474/lbl_8029C478/lbl_8029C47C).
 * Struct/field names unconfirmed - all 3 function addresses/sizes here are
 * confirmed via tools/m2c_sweep.py plus direct disasm cross-check, not
 * guessed. */
#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/ar.h>
#include <dolphin/os.h>
#include "game/Nop_800E1AEC.h"
#include "dolphin/ai/fn_800E19EC.h"
#include "dolphin/ai/MaybeInitAudioDmaQueue.h"

/* Queue "1" (head/tail): lbl_8029C460/lbl_8029C464. */
extern void *lbl_8029C460;
extern void **lbl_8029C464;
/* Queue "0" (head/tail): lbl_8029C468/lbl_8029C46C. */
extern void *lbl_8029C468;
extern void **lbl_8029C46C;
/* In-flight bookkeeping: the node currently being serviced (NULL if idle),
 * plus its completion callback pair (one of lbl_8029C478/lbl_8029C47C is
 * set depending on which queue the in-flight node came from). */
extern void *lbl_8029C470;
extern s32 lbl_8029C474;
extern s32 (*lbl_8029C478)(void *);
extern s32 (*lbl_8029C47C)(s32);


/**
 * @note Address: 0x800E1AF0
 * @note Size: 0xCC
 * @note Match: 98.82% (fuzzy)
 *
 * Runs as ARRegisterDMACallback's registered callback (see
 * MaybeInitAudioDmaQueue below): fires the completion callback for
 * whichever node just finished, dequeues+dispatches the next pending node
 * (if any) via ARStartDMA, and kicks fn_800E19EC if the queue is now
 * empty (real name/purpose not yet identified).
 *
 * NonMatching, 1/0xCC bytes differ (cmpwi vs cmplwi for the zero-equality
 * test on the node's own +8 flag field) - a genuine -O4 signed/unsigned
 * compare-instruction-selection tie, confirmed not source-fixable this
 * pass (tried: local-variable caching of the flag before the compare,
 * declaring it u32 instead of s32, an explicit (u32)==0U cast at the
 * compare, and `!flag` - every variant either reproduced the same single
 * wrong instruction or regressed the whole function's register allocation
 * instead). Not chased further.
 */
void MaybeProcessAudioDmaQueue(void) {
    s32 flag;

    if (lbl_8029C478 != NULL) {
        lbl_8029C478(lbl_8029C470);
        lbl_8029C470 = NULL;
        lbl_8029C478 = NULL;
    } else if (lbl_8029C47C != NULL) {
        lbl_8029C47C(lbl_8029C474);
        lbl_8029C474 = 0;
        lbl_8029C47C = NULL;
    }
    if (lbl_8029C460 != NULL) {
        flag = *(s32 *) ((u8 *) lbl_8029C460 + 8);
        if (flag == 0) {
            ARStartDMA(flag, *(s32 *) ((u8 *) lbl_8029C460 + 0x10), *(s32 *) ((u8 *) lbl_8029C460 + 0x14), *(s32 *) ((u8 *) lbl_8029C460 + 0x18));
        } else {
            ARStartDMA(flag, *(s32 *) ((u8 *) lbl_8029C460 + 0x14), *(s32 *) ((u8 *) lbl_8029C460 + 0x10), *(s32 *) ((u8 *) lbl_8029C460 + 0x18));
        }
        lbl_8029C478 = *(s32 (**)(void *)) ((u8 *) lbl_8029C460 + 0x1C);
        lbl_8029C470 = lbl_8029C460;
        lbl_8029C460 = *(void **) lbl_8029C460;
    }
    if (lbl_8029C470 == NULL) {
        fn_800E19EC();
    }
}

/**
 * @note Address: 0x800E1BBC
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 *
 * One-time init: registers the SDK version string, resets both queues and
 * the in-flight bookkeeping, and installs MaybeProcessAudioDmaQueue as the
 * DMA callback via ARRegisterDMACallback.
 */
void MaybeInitAudioDmaQueue(void) {
    /* Real __ARQVersion string (pikmin2 Dolphin/ar/arq.c: `const char*
     * __ARQVersion = "...";`) - confirmed via raw DOL bytes at 0x802598C8,
     * byte-for-byte identical to pikmin2's own string. ARQ's own real
     * ARQInit/ARQGetChunkSize etc. aren't decompiled anywhere in this
     * project yet (no dolphin/ar/arq.c exists here), so this string's only
     * real reference is this pointer. Kept as a direct string-literal
     * initializer (not a named `const char[]` array) - a named const array
     * placed the literal in .rodata instead of retail's real .data, same
     * MWCC-placement quirk already seen with vi.c's __VIVersion; this
     * direct-literal form (matching pikmin2's own declaration shape) lands
     * it in .data as expected. This static initializer is also what
     * produces this word's own real .sdata claim (0x8029BEB8-0x8029BEC0).
     * See kero_data_gap_sweep_2026_09_12 memory. */
    static const char *lbl_8029BEB8 = "<< Dolphin SDK - ARQ\trelease build: Nov 26 2003 05:19:43 (0x2301) >>";
    extern s32 lbl_8029C480; /* set to a fixed 0x1000, purpose not yet identified */
    extern s32 lbl_8029C484; /* init-done flag */

    if (lbl_8029C484 != 1) {
        OSRegisterVersion(lbl_8029BEB8);
        lbl_8029C468 = NULL;
        lbl_8029C460 = NULL;
        lbl_8029C480 = 0x1000;
        ARRegisterDMACallback(MaybeProcessAudioDmaQueue);
        lbl_8029C470 = NULL;
        lbl_8029C474 = 0;
        lbl_8029C478 = NULL;
        lbl_8029C47C = NULL;
        lbl_8029C484 = 1;
    }
}

/**
 * @note Address: 0x800E1C2C
 * @note Size: 0x15C
 * @note Match: 99.31% (fuzzy)
 *
 * Public enqueue API: builds a request node in caller-supplied storage
 * (arg0) from arg1/arg2/arg4/arg5/arg6, defaults the completion callback
 * (arg7) to the real Nop_800E1AEC stub when none is given, appends it to
 * queue 0 or queue 1 (selected by arg3, 0 or 1 - any other value silently
 * does not enqueue), then - if nothing is currently in flight - kicks off
 * processing immediately using the same dequeue+dispatch logic as
 * MaybeProcessAudioDmaQueue (retail duplicates rather than shares this
 * block - see kero_branch_duplication_pattern memory).
 *
 * NonMatching, 1/0x15C bytes differ - the exact same cmpwi/cmplwi tie as
 * MaybeProcessAudioDmaQueue's own duplicated copy of this block, same
 * root cause, not chased further here either.
 */
void MaybeEnqueueAudioDmaRequest(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void *arg7) {
    s32 enabled;
    s32 flag;

    *(void **) arg0 = NULL;
    *(s32 *) ((u8 *) arg0 + 4) = arg1;
    *(s32 *) ((u8 *) arg0 + 8) = arg2;
    *(s32 *) ((u8 *) arg0 + 0x10) = arg4;
    *(s32 *) ((u8 *) arg0 + 0x14) = arg5;
    *(s32 *) ((u8 *) arg0 + 0x18) = arg6;
    if (arg7 != NULL) {
        *(void **) ((u8 *) arg0 + 0x1C) = arg7;
    } else {
        *(void **) ((u8 *) arg0 + 0x1C) = (void *) Nop_800E1AEC;
    }
    enabled = OSDisableInterrupts();
    switch (arg3) { /* irregular */
    case 0:
        if (lbl_8029C468 != NULL) {
            *lbl_8029C46C = arg0;
        } else {
            lbl_8029C468 = arg0;
        }
        lbl_8029C46C = (void **) arg0;
        break;
    case 1:
        if (lbl_8029C460 != NULL) {
            *lbl_8029C464 = arg0;
        } else {
            lbl_8029C460 = arg0;
        }
        lbl_8029C464 = (void **) arg0;
        break;
    }
    if ((lbl_8029C470 == NULL) && ((u32) lbl_8029C474 == 0U)) {
        if (lbl_8029C460 != NULL) {
            flag = *(s32 *) ((u8 *) lbl_8029C460 + 8);
            if (flag == 0) {
                ARStartDMA(flag, *(s32 *) ((u8 *) lbl_8029C460 + 0x10), *(s32 *) ((u8 *) lbl_8029C460 + 0x14), *(s32 *) ((u8 *) lbl_8029C460 + 0x18));
            } else {
                ARStartDMA(flag, *(s32 *) ((u8 *) lbl_8029C460 + 0x14), *(s32 *) ((u8 *) lbl_8029C460 + 0x10), *(s32 *) ((u8 *) lbl_8029C460 + 0x18));
            }
            lbl_8029C478 = *(s32 (**)(void *)) ((u8 *) lbl_8029C460 + 0x1C);
            lbl_8029C470 = lbl_8029C460;
            lbl_8029C460 = *(void **) lbl_8029C460;
        }
        if (lbl_8029C470 == NULL) {
            fn_800E19EC();
        }
    }
    OSRestoreInterrupts(enabled);
}
