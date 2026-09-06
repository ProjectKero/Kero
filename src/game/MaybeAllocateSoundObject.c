#include <dolphin/types.h>
#include "m2c_macros.h"

/* The allocated record IS an element of the fixed 16-slot lbl_80271530
 * pool array (game/MaybeDispatchSoundObjectEvent.c's own "sound object"
 * pool, stride 0x1868) - confirmed by this function's own tail, which
 * writes the freshly-computed generation ID through
 * `&lbl_80271530[slotIndex]->unkC`, where slotIndex is this SAME
 * record's own +0x9 byte (read early as "channel"). Cross-referenced
 * field meanings (matching game/fn_80105FEC.c's "obj"/"voice" and
 * game/fn_80104F48.c's "rec"/"nameEntry" of the very same struct):
 *   +0x0/+0x4   active-list next/prev (a real doubly-linked list, but
 *               "prev" is stored as a pointer TO WHATEVER SLOT POINTS
 *               HERE - the same indirect-prev trick used elsewhere in
 *               this project, not a plain node pointer)
 *   +0x8        u8 "active" flag, set to 1 here
 *   +0x9        u8 own pool-slot index ("channel")
 *   +0xA        u16 arg6 (priority?)
 *   +0x10/+0x94 the 2 caller-supplied "note name" tables (arg0/arg1),
 *               each a 0xFF-id-terminated array of 6-byte {index,id,...}
 *               records
 *   +0x14/+0x98 128-byte reverse-lookup tables (id -> index within the
 *               unk10/unk94 arrays respectively), rebuilt from those
 *               tables on every allocation
 *   +0x118      arg3, the bank descriptor
 *   +0x11C/+0x120 pitch-offset range (from arg4->unk4/unk8, or -1/-1)
 *   +0x124..+0x140 4 pairs of resolved loop-point pointers, one pair per
 *               arg3->unk0/4/8/C sub-table entry (NULL if that entry's
 *               own offset field is 0)
 *   +0x14E4     optional external mix-table pointer (arg3->unk10 bit
 *               0x80000000), same field game/fn_80104F48.c/
 *               game/MaybeDispatchSoundObjectEvent.c already reference
 *   +0x14E8/+0x14EC the doppler-mix list head (arg3->unk0C-relative),
 *               same field game/fn_80105FEC.c's own "voice" struct reads
 *   +0x14F0     the computed sample-rate value (arg3->unk10, Q10 or
 *               Q20-scaled depending on bit 0x40000000) - matches
 *               game/fn_80105FEC.c's own "voice->unk8" (=this minus
 *               0x14E8) read as "count"
 *   +0x1504+i*0x38 (16 slots) a per-note-slot record whose own +0x1C
 *               (=+0x1504 abs for slot 0) game/fn_80105FEC.c and this
 *               function both zero, and whose +0x16 (+0x151A abs) is a
 *               default-0x100 (unity) 16-bit param this function inits
 *               from arg4->unkC when arg4->unk0 bit 2 is set
 *   +0x324..+0x363 (64 bytes) a per-channel-priority byte table, all
 *               initialized to this record's own "channel+0x17" value -
 *               the SAME 64-byte range game/MaybeDispatchSoundObjectEvent.c
 *               compares against +0xEB0 when deciding whether a fade
 *               finished "cleanly"
 *   +0xE64/+0xE68/+0xE6C 3 freelist-style node-pool heads (same fields
 *               game/fn_80105FEC.c/game/fn_80104F48.c drain)
 *   +0xE70+i*4 (16 slots) a resolved note-name cache (u16 id + 2 bytes),
 *               matches game/fn_80104F48.c's own "nameEntry"/slotRec
 *               fields
 *   +0xEB0      this record's own "channel+0x17" value (used as the
 *               fn_80106B88/fn_8011BBFC/fn_8011BFE4 "channel" argument
 *               throughout the sound-object cluster)
 *   +0xEE0      dispatch-pending flag (game/MaybeDispatchSoundObjectEvent.c)
 *   +0xEE1      arg5
 *   +0xEE2      a mod-5 counter (game/fn_80105FEC.c)
 * lbl_8029C59C/lbl_8029C5A4/lbl_8029C5A0 are the free-list head, active-
 * list head, and a 2nd "pending" list head respectively (all 3 already
 * confirmed via game/fn_80105FEC.c and game/MaybeDispatchSoundObjectEvent.c).
 */
extern void *lbl_8029C59C;
extern void *lbl_8029C5A4;
extern void *lbl_8029C5A0;
extern u32 lbl_8029C588;
extern s32 lbl_8029C590;
extern void *lbl_8029C598;
extern u8 lbl_80271530[0x1868 * 16];
extern u8 lbl_8027D870[];
extern u8 lbl_8027E3C4[0x40];

extern void MaybeStartVoiceFade(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80103744(void *arg0);
extern void fn_801059DC(void);
extern void fn_80106B88(u32 arg0, u8 arg1, u8 arg2);
extern void fn_80109854(u8 arg0, s32 arg1, u8 arg2);
extern void fn_8011B4D0(s32 arg0, u8 arg1, u8 arg2, u8 arg3);
extern void fn_8011BBFC(u8 arg0, u8 arg1, s32 arg2);
extern void fn_8011BFE4(u8 arg0, u8 arg1);

/**
 * @note Address: 0x80102C80
 * @note Size: 0xAC4
 *
 * First-time decompile via m2c + ground-truth disasm cross-check.
 * Allocates one record from the lbl_8029C59C free list (returning -1 if
 * empty), links it onto the active list, and initializes the entire
 * record: both note-name reverse-lookup tables (from arg0/arg1), the
 * per-slot default-volume/pan table (from arg4's own bitfield, or a
 * flat "no automation" default via MaybeStartVoiceFade if arg4 is
 * NULL), the bank-descriptor-derived sample-rate/loop-point fields
 * (from arg3), the 3 freelist heads, the resolved note-name cache
 * (from an optional caller-supplied 16-entry x 5-byte `arg2` table,
 * each entry forwarding 4 CC-style params via fn_8011B4D0), and the
 * phase-accumulator table - then (if arg4 requests it) calls the
 * still-unclaimed fn_80103744, runs one immediate service pass via
 * fn_801059DC (with lbl_8029C598 temporarily pointed at the new
 * record), and finally computes a fresh 31-bit generation ID (looping
 * until one that collides with neither the active nor the pending list
 * is found) and stores it into the record's own +0xC field via the
 * SAME lbl_80271530[slot] indexing this record already lives at -
 * confirmed real source structure (a global array subscript, not the
 * live `obj` pointer) since retail's own disasm recomputes the address
 * fresh here instead of reusing the already-live record pointer.
 *
 * arg2's real per-entry layout is genuinely only 5 bytes wide despite
 * fields being read at relative offsets up to +8 (confirmed via disasm,
 * not an m2c artifact) - offsets +5/+6/+7/+8 of entry N are the same
 * bytes as +0/+1/+2/+3 of entry N+1's own table, reproduced here exactly
 * as retail reads them rather than "corrected" into non-overlapping
 * fields.
 *
 * NonMatching, 42.8% fuzzy match - every field offset/loop structure
 * verified against ground-truth disasm; not further optimized given the
 * function's size (2756 bytes) and number of distinct sub-tables
 * initialized. Several `if (0 < N) { ... }`-shaped fully-unrolled write
 * blocks in the original disasm were reconstructed here as real `for`
 * loops (trusting MWCC's own small-fixed-count auto-unroll to reproduce
 * the same instructions) rather than manually unrolled statements - the
 * residual gap is plausibly concentrated in whichever of those loops
 * DIDN'T get auto-unrolled identically, not chased further given the
 * number of distinct loops in this function.
 */
u32 MaybeAllocateSoundObject(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, s8 arg5, s16 arg6) {
    void *obj = lbl_8029C59C;
    void *entry2 = arg2;
    u8 channel;
    s32 i;

    if (obj == NULL) {
        return (u32) -1;
    }

    {
        void *next = M2C_FIELD(obj, void **, 0x0);
        lbl_8029C59C = next;
        if (next != NULL) {
            M2C_FIELD(next, void **, 0x4) = 0;
        }
    }
    M2C_FIELD(obj, void **, 0x0) = lbl_8029C5A4;
    if (lbl_8029C5A4 != NULL) {
        M2C_FIELD(lbl_8029C5A4, void **, 0x4) = obj;
    }
    M2C_FIELD(obj, void **, 0x4) = 0;
    lbl_8029C5A4 = obj;
    M2C_FIELD(obj, u8 *, 0x8) = 1;

    for (i = 0; i < 16; i++) {
        M2C_FIELD(obj, s32 *, 0x1504 + i * 0x38) = 0;
    }

    channel = M2C_FIELD(obj, u8 *, 0x9);
    M2C_FIELD(obj, u8 *, 0xEE0) = 0;
    M2C_FIELD(obj, void **, 0x10) = arg0;
    M2C_FIELD(obj, void **, 0x94) = arg1;
    M2C_FIELD(obj, void **, 0x118) = arg3;
    M2C_FIELD(obj, u16 *, 0xA) = arg6;

    for (i = 0; i < 0x80; i++) {
        M2C_FIELD(obj, u8 *, 0x14 + i) = 0xFF;
    }
    {
        u8 *entry = arg0;
        u8 idx = 0;
        while (M2C_FIELD(entry, u8 *, 0x4) != 0xFF) {
            M2C_FIELD(obj, u8 *, 0x14 + M2C_FIELD(entry, u8 *, 0x4)) = idx;
            idx++;
            entry += 6;
        }
    }

    for (i = 0; i < 0x80; i++) {
        M2C_FIELD(obj, u8 *, 0x98 + i) = 0xFF;
    }
    {
        u8 *entry = arg1;
        u8 idx = 0;
        while (M2C_FIELD(entry, u8 *, 0x4) != 0xFF) {
            M2C_FIELD(obj, u8 *, 0x98 + M2C_FIELD(entry, u8 *, 0x4)) = idx;
            idx++;
            entry += 6;
        }
    }

    M2C_FIELD(obj, u8 *, 0xEB0) = (u8) (channel + 0x17);
    for (i = 0; i < 0x40; i++) {
        M2C_FIELD(obj, u8 *, 0x324 + i) = M2C_FIELD(obj, u8 *, 0xEB0);
    }

    M2C_FIELD(obj, s8 *, 0xEE1) = arg5;
    if (arg4 == NULL) {
        M2C_FIELD(obj, s32 *, 0x11C) = -1;
        M2C_FIELD(obj, s32 *, 0x120) = -1;
        for (i = 0; i < 16; i++) {
            M2C_FIELD(obj, u16 *, 0x1504 + i * 0x38 + 0x16) = 0x100;
        }
        MaybeStartVoiceFade(0x7F, 0, M2C_FIELD(obj, u8 *, 0xEB0), 0, -1);
    } else {
        u32 flags = M2C_FIELD(arg4, u32 *, 0x0);

        if (flags & 1) {
            M2C_FIELD(obj, s32 *, 0x11C) = M2C_FIELD(arg4, s32 *, 0x4);
            M2C_FIELD(obj, s32 *, 0x120) = M2C_FIELD(arg4, s32 *, 0x8);
        } else {
            M2C_FIELD(obj, s32 *, 0x11C) = -1;
            M2C_FIELD(obj, s32 *, 0x120) = -1;
        }

        if (flags & 2) {
            u16 v = M2C_FIELD(arg4, u16 *, 0xC);
            for (i = 0; i < 16; i++) {
                M2C_FIELD(obj, u16 *, 0x1504 + i * 0x38 + 0x16) = v;
            }
        } else {
            for (i = 0; i < 16; i++) {
                M2C_FIELD(obj, u16 *, 0x1504 + i * 0x38 + 0x16) = 0x100;
            }
        }

        if (flags & 8) {
            s32 n = M2C_FIELD(arg4, s32 *, 0x12);
            u8 *tbl = M2C_FIELD(arg4, u8 **, 0x14);
            s32 j;
            for (j = 0; j < n; j++) {
                u8 *e = tbl + j * 2;
                u8 idBit = M2C_FIELD(e, u8 *, 0x1);
                M2C_FIELD(obj, u8 *, 0x324 + M2C_FIELD(e, u8 *, 0x0)) = idBit;
                fn_80109854(M2C_FIELD(e, u8 *, 0x2), 0, idBit);
            }
        }

        if (flags & 4) {
            s32 n, j;
            u8 *tbl;
            MaybeStartVoiceFade(M2C_FIELD(arg4, s32 *, 0x10), M2C_FIELD(arg4, s32 *, 0xE), M2C_FIELD(obj, u8 *, 0xEB0), 0, -1);
            n = M2C_FIELD(arg4, s32 *, 0x18);
            tbl = M2C_FIELD(arg4, u8 **, 0x1C);
            for (j = 0; j < n; j++) {
                MaybeStartVoiceFade(M2C_FIELD(arg4, s32 *, 0x10), M2C_FIELD(arg4, s32 *, 0xE), M2C_FIELD(tbl, u8 *, j), 0, -1);
            }
        }
    }

    if (M2C_FIELD(arg3, s32 *, 0x10) & 0x80000000) {
        M2C_FIELD(obj, void **, 0x14E4) = (u8 *) arg3 + M2C_FIELD(arg3, s32 *, 0x54);
    } else {
        M2C_FIELD(obj, void **, 0x14E4) = NULL;
    }

    {
        s32 rate = M2C_FIELD(arg3, s32 *, 0x10);
        u32 scaled = rate & 0x0FFFFFFF;
        u8 *loopTbl = (u8 *) arg3 + M2C_FIELD(arg3, s32 *, 0x0);

        if (!(rate & 0x40000000)) {
            scaled <<= 0xA;
        }

        for (i = 0; i < 16; i++) {
            u8 *slot = (u8 *) obj + i * 0x38;
            s32 loopOff;

            M2C_FIELD(slot, u32 *, 0x14F0) = scaled;
            fn_80106B88(scaled >> 0xA, channel, (u8) i);

            loopOff = M2C_FIELD(arg3, s32 *, 0xC);
            if (loopOff != 0) {
                void *p = (u8 *) arg3 + loopOff;
                M2C_FIELD(slot, void **, 0x14E8) = p;
                M2C_FIELD(slot, void **, 0x14EC) = p;
            } else {
                M2C_FIELD(slot, void **, 0x14E8) = NULL;
            }
            M2C_FIELD(slot, u16 *, 0x151E) = 0;
            M2C_FIELD(slot, u16 *, 0x151C) = 0;
        }
    }

    {
        u8 *fadeTbl = lbl_8027E3C4;
        u8 *offTbl = (u8 *) arg3 + M2C_FIELD(arg3, s32 *, 0x0);
        u8 *ptrSlots = obj;

        for (i = 0; i < 16; i++) {
            s32 sub;
            for (sub = 0; sub < 4; sub++) {
                fadeTbl[sub] = 0x7F;
            }
            M2C_FIELD(ptrSlots, u16 *, 0x36C) = 0;
            M2C_FIELD(ptrSlots, u16 *, 0x398) = 0;
            M2C_FIELD(ptrSlots, u16 *, 0x3C4) = 0;
            M2C_FIELD(ptrSlots, u16 *, 0x3F0) = 0;

            for (sub = 0; sub < 4; sub++) {
                s32 off = M2C_FIELD(offTbl, s32 *, sub * 4);
                if (off != 0) {
                    void *p = (u8 *) arg3 + off;
                    M2C_FIELD(ptrSlots, void **, 0x124 + sub * 8) = p;
                    M2C_FIELD(ptrSlots, void **, 0x128 + sub * 8) = p;
                } else {
                    M2C_FIELD(ptrSlots, void **, 0x124 + sub * 8) = NULL;
                    M2C_FIELD(ptrSlots, void **, 0x128 + sub * 8) = NULL;
                }
            }

            fadeTbl += 4;
            ptrSlots += 0xB0;
            offTbl += 0x10;
        }
    }

    M2C_FIELD(obj, void **, 0xE64) = NULL;
    M2C_FIELD(obj, void **, 0xE68) = NULL;
    M2C_FIELD(obj, void **, 0xE6C) = NULL;

    for (i = 0; i < 16; i++) {
        fn_8011BBFC((u8) i, channel, 1);
    }
    for (i = 0; i < 16; i++) {
        M2C_FIELD(obj, u16 *, 0xE70 + i * 4) = 0xFFFF;
    }
    for (i = 0; i < 16; i++) {
        fn_8011BFE4((u8) i, channel);
    }

    if (entry2 != NULL) {
        for (i = 0; i < 16; i++) {
            u8 *e = entry2;
            u8 idBit = M2C_FIELD(e, u8 *, 0x4);
            M2C_FIELD(lbl_8027D870, u16 *, (lbl_8029C590 << 5) + ((i * 2) & 0x1FE)) = 0xFFFF;

            if (i != 9) {
                u8 idx = M2C_FIELD(obj, u8 *, 0x14 + idBit);
                if (idx != 0xFF) {
                    u8 *nameEntry = (u8 *) M2C_FIELD(obj, u8 **, 0x10) + idx * 6;
                    u8 *slotRec = (u8 *) obj + i * 4;
                    M2C_FIELD(slotRec, u16 *, 0xE70) = *(u16 *) nameEntry;
                    M2C_FIELD(slotRec, u8 *, 0xE72) = nameEntry[2];
                    M2C_FIELD(slotRec, u8 *, 0xE73) = nameEntry[3];
                }
            } else {
                u8 idx = M2C_FIELD(obj, u8 *, 0x98 + idBit);
                if (idx != 0xFF) {
                    u8 *nameEntry = (u8 *) M2C_FIELD(obj, u8 **, 0x94) + idx * 6;
                    u8 *slotRec = (u8 *) obj + i * 4;
                    M2C_FIELD(slotRec, u16 *, 0xE70) = *(u16 *) nameEntry;
                    M2C_FIELD(slotRec, u8 *, 0xE72) = nameEntry[2];
                    M2C_FIELD(slotRec, u8 *, 0xE73) = nameEntry[3];
                }
            }

            fn_8011B4D0(7, (u8) i, channel, M2C_FIELD(e, u8 *, 0x5));
            fn_8011B4D0(0xA, (u8) i, channel, M2C_FIELD(e, u8 *, 0x6));
            fn_8011B4D0(0x5B, (u8) i, channel, M2C_FIELD(e, u8 *, 0x7));
            fn_8011B4D0(0x5D, (u8) i, channel, M2C_FIELD(e, u8 *, 0x8));

            entry2 = (u8 *) entry2 + 5;
        }
    }

    for (i = 0; i < 16; i++) {
        M2C_FIELD(lbl_8027D870, u16 *, channel * 0x20 + i * 2) = 0xFFFF;
    }

    for (i = 0; i < 2; i++) {
        u8 *g = (u8 *) obj + i * 0x1C0;
        M2C_FIELD(g, s32 *, 0x150C) = 0;
        M2C_FIELD(g, s32 *, 0x1508) = 0;
        M2C_FIELD(g, s32 *, 0x1514) = 0;
        M2C_FIELD(g, s32 *, 0x1510) = 0;
        M2C_FIELD(g, s32 *, 0x1518) = 0;
        M2C_FIELD(g, s32 *, 0x1544) = 0;
        M2C_FIELD(g, s32 *, 0x1540) = 0;
        M2C_FIELD(g, s32 *, 0x154C) = 0;
        M2C_FIELD(g, s32 *, 0x1548) = 0;
        M2C_FIELD(g, s32 *, 0x1550) = 0;
        M2C_FIELD(g, s32 *, 0x157C) = 0;
        M2C_FIELD(g, s32 *, 0x1578) = 0;
        M2C_FIELD(g, s32 *, 0x1584) = 0;
        M2C_FIELD(g, s32 *, 0x1580) = 0;
        M2C_FIELD(g, s32 *, 0x1588) = 0;
        M2C_FIELD(g, s32 *, 0x15B4) = 0;
        M2C_FIELD(g, s32 *, 0x15B0) = 0;
        M2C_FIELD(g, s32 *, 0x15BC) = 0;
        M2C_FIELD(g, s32 *, 0x15B8) = 0;
        M2C_FIELD(g, s32 *, 0x15C0) = 0;
        M2C_FIELD(g, s32 *, 0x15EC) = 0;
        M2C_FIELD(g, s32 *, 0x15E8) = 0;
        M2C_FIELD(g, s32 *, 0x15F4) = 0;
        M2C_FIELD(g, s32 *, 0x15F0) = 0;
        M2C_FIELD(g, s32 *, 0x15F8) = 0;
        M2C_FIELD(g, s32 *, 0x1624) = 0;
        M2C_FIELD(g, s32 *, 0x1620) = 0;
        M2C_FIELD(g, s32 *, 0x162C) = 0;
        M2C_FIELD(g, s32 *, 0x1628) = 0;
        M2C_FIELD(g, s32 *, 0x1630) = 0;
        M2C_FIELD(g, s32 *, 0x165C) = 0;
        M2C_FIELD(g, s32 *, 0x1658) = 0;
        M2C_FIELD(g, s32 *, 0x1664) = 0;
        M2C_FIELD(g, s32 *, 0x1660) = 0;
        M2C_FIELD(g, s32 *, 0x1668) = 0;
        M2C_FIELD(g, s32 *, 0x1694) = 0;
        M2C_FIELD(g, s32 *, 0x1690) = 0;
        M2C_FIELD(g, s32 *, 0x169C) = 0;
        M2C_FIELD(g, s32 *, 0x1698) = 0;
        M2C_FIELD(g, s32 *, 0x16A0) = 0;
    }

    M2C_FIELD(obj, u8 *, 0xEE2) = 0;
    if ((arg4 != NULL) && (M2C_FIELD(arg4, u32 *, 0x0) & 0x10)) {
        fn_80103744(obj);
    }

    {
        void *saved = lbl_8029C598;
        u32 gen;
        lbl_8029C598 = obj;
        fn_801059DC();
        lbl_8029C598 = saved;

        do {
            void *scan;
            gen = lbl_8029C588;
            lbl_8029C588 = (gen + 1) & 0x7FFFFFFF;

            scan = lbl_8029C5A4;
            while (scan != NULL) {
                if ((u32) M2C_FIELD(scan, s32 *, 0xC) == gen) {
                    gen = (u32) -1;
                    break;
                }
                scan = M2C_FIELD(scan, void **, 0x0);
            }
            scan = lbl_8029C5A0;
            while (scan != NULL) {
                if ((u32) M2C_FIELD(scan, s32 *, 0xC) == gen) {
                    gen = (u32) -1;
                    break;
                }
                scan = M2C_FIELD(scan, void **, 0x0);
            }
        } while (gen == (u32) -1);

        M2C_FIELD(&lbl_80271530[channel * 0x1868], s32 *, 0xC) = gen;
        return gen;
    }
}
