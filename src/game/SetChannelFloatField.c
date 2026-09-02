#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* This whole file is one recurring shape batch-mined from
 * g_actorInitValueHandlers: `dest` (K&R dead first param) is never
 * touched. `list[-3]`'s own `+0x68`/`+0x6C` fields are a "channel"
 * pointer pair, and its `+8`-byte neighbor holds a second such pair at
 * the same relative offsets (so 4 channel pointers total: `+0x68`,
 * `+0x6C`, `+0x70`, `+0x74`). `list[-2]` selects which channel to
 * touch: `-1` broadcasts the write to all 4 (each individually
 * NULL-checked, unrolled rather than looped in retail - the indexed
 * `else` branch below matches retail exactly, confirmed via
 * raw_bytes_match), any other value indexes a single channel via
 * `base[index*4 + 0x68]` (also NULL-checked). Real struct/field names
 * unconfirmed - "channel" is a working label, not a confirmed concept.
 * Each function below differs only in which field of the target
 * channel it writes, named with an 0xNN suffix for the target field
 * offset per this project's sibling-family convention. More siblings
 * of this same family live in game/SetChannelBitField0x18.c,
 * game/SetChannelShortField0xC.c,
 * game/SetChannelFloatField0x50Conditional.c, and
 * game/SetChannelBitField0x102.c (non-contiguous, so split into
 * separate files/Objects). One further sibling at 0x80027BE4 (between
 * this file and game/SetChannelBitField0x18.c) is NOT landed here: it
 * additionally writes a hardcoded float constant whose home .sdata2
 * address (0x8029D2B8) falls in a genuinely unclaimed data gap -
 * left for a future pass rather than guessing at a new global's
 * placement here.
 *
 * NOT byte-matched on the `-1` broadcast path (every variant here is
 * short by exactly one instruction): retail computes the 2nd pair's
 * base via a real runtime `addi r3, r3, 8` off the 1st pair's own base
 * register, then reuses that incremented register for both of the 2nd
 * pair's field loads. Every C-level phrasing tried here - a mutated
 * `base += 8` pointer, a manually-duplicated block, a real `for (i =
 * 0; i < 2; i++)` loop, struct-array indexing (`ChannelPair
 * pairs[2]`), and two independently-named pointers each freshly
 * re-derived from `list[-3]` (this file's current shape) - gets
 * constant-folded by MWCC into 4 flat immediate offsets (`+0x68/
 * +0x6C/+0x70/+0x74`) off one register instead, one instruction (4
 * bytes) shorter than retail every time. The indexed `else` branch
 * (not affected by this) matches retail exactly. A permuter run is
 * the natural next step if picked back up.
 */
typedef struct {
    void *primary;
    void *secondary;
} ChannelPair;

/**
 * @note Address: 0x8002788C
 * @note Size: 0x78
 *
 * Writes `list[-1]` (as f32, loaded once and reused) into each
 * selected channel's own `+0x58` field.
 */
void MaybeSetChannelFloatField0x58(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    f32 value = *(f32 *) &list[-1];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x58) = value;
        }
    }
}

/**
 * @note Address: 0x80027904
 * @note Size: 0x78
 *
 * Sibling of MaybeSetChannelFloatField0x58 (same shape): writes
 * `list[-1]` into each selected channel's `+0x40` field.
 */
void MaybeSetChannelFloatField0x40(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    f32 value = *(f32 *) &list[-1];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x40) = value;
        }
    }
}

/**
 * @note Address: 0x8002797C
 * @note Size: 0x78
 *
 * Sibling of MaybeSetChannelFloatField0x58 (same shape): writes
 * `list[-1]` into each selected channel's `+0x6C` field.
 */
void MaybeSetChannelFloatField0x6C(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    f32 value = *(f32 *) &list[-1];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x6C) = value;
        }
    }
}

/**
 * @note Address: 0x800279F4
 * @note Size: 0x100
 *
 * Same family, but the channel-array base is `list[-6]` (one more
 * argSlot back than the single-float siblings) and it writes 4
 * consecutive f32 fields (`+0xF0/+0xF4/+0xF8/+0xFC`, likely a Vec4 or
 * RGBA-shaped field) from `list[-4]/list[-3]/list[-2]/list[-1]`
 * (each loaded once and reused); `list[-5]` is the channel-select
 * index (-1 = broadcast).
 */
void MaybeSetChannelFourFloatField0xF0(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-6];
    s32 index = list[-5];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-6] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = *(f32 *) &list[-4];
            *(f32 *) ((u8 *) target + 0xF4) = *(f32 *) &list[-3];
            *(f32 *) ((u8 *) target + 0xF8) = *(f32 *) &list[-2];
            *(f32 *) ((u8 *) target + 0xFC) = *(f32 *) &list[-1];
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = *(f32 *) &list[-4];
            *(f32 *) ((u8 *) target + 0xF4) = *(f32 *) &list[-3];
            *(f32 *) ((u8 *) target + 0xF8) = *(f32 *) &list[-2];
            *(f32 *) ((u8 *) target + 0xFC) = *(f32 *) &list[-1];
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = *(f32 *) &list[-4];
            *(f32 *) ((u8 *) target + 0xF4) = *(f32 *) &list[-3];
            *(f32 *) ((u8 *) target + 0xF8) = *(f32 *) &list[-2];
            *(f32 *) ((u8 *) target + 0xFC) = *(f32 *) &list[-1];
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = *(f32 *) &list[-4];
            *(f32 *) ((u8 *) target + 0xF4) = *(f32 *) &list[-3];
            *(f32 *) ((u8 *) target + 0xF8) = *(f32 *) &list[-2];
            *(f32 *) ((u8 *) target + 0xFC) = *(f32 *) &list[-1];
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0xF0) = *(f32 *) &list[-4];
            *(f32 *) ((u8 *) target + 0xF4) = *(f32 *) &list[-3];
            *(f32 *) ((u8 *) target + 0xF8) = *(f32 *) &list[-2];
            *(f32 *) ((u8 *) target + 0xFC) = *(f32 *) &list[-1];
        }
    }
}

/**
 * @note Address: 0x80027AF4
 * @note Size: 0x78
 *
 * Sibling of MaybeSetChannelFloatField0x58 (same shape): writes
 * `list[-1]` into each selected channel's `+0x60` field.
 */
void MaybeSetChannelFloatField0x60(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    f32 value = *(f32 *) &list[-1];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x60) = value;
        }
    }
}

/**
 * @note Address: 0x80027B6C
 * @note Size: 0x78
 *
 * Sibling of MaybeSetChannelFloatField0x58 (same shape): writes
 * `list[-1]` into each selected channel's `+0x4C` field.
 */
void MaybeSetChannelFloatField0x4C(ActorEventRecord *dest, s32 *list) {
    u8 *base = (u8 *) list[-3];
    s32 index = list[-2];
    f32 value = *(f32 *) &list[-1];
    void *target;

    if (index == -1) {
        ChannelPair *pair0 = (ChannelPair *) (base + 0x68);
        ChannelPair *pair1 = (ChannelPair *) ((u8 *) list[-3] + 8 + 0x68);

        target = pair0->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
        target = pair0->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
        target = pair1->primary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
        target = pair1->secondary;
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
    } else {
        void **channels = (void **) (base + 0x68);
        target = channels[index];
        if (target != NULL) {
            *(f32 *) ((u8 *) target + 0x4C) = value;
        }
    }
}
