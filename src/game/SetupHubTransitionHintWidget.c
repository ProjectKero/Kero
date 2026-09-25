#include <dolphin/types.h>
#include "game/InitPadTriggerPopupRecord.h"
#include "game/fn_800BF0A8.h"
#include "game/sweep_800BC148.h"
#include "game/AppendWidgetEntry.h"

/* GetLanguage's real signature (s32 unused) - game/GetLanguage.h -
 * takes one parameter it's confirmed (True 100%) to ignore entirely,
 * always returning g_gameSettings.language. This call site's own
 * compiled bytes call it with zero C-visible arguments; kept local. */
#include "game/GetLanguage.h"
#include "game/SaveSlotState.h"

/* Real callees, all shared with the sibling `AllocPadTriggerPopupRecord`-based UI-widget
 * cluster in src/game/sweep/sweep_8009B*.c (same allocator/positioner/line-
 * setter/callback-install call shape, confirmed via those files' own
 * disasm-checked comments). None has its own body reversed yet. */
#include "game/AllocPadTriggerPopupRecord.h"
 /* address-only: passed as a callback function pointer, never called here */

/* Per-language (6 languages) hint-line tables: each entry is itself a
 * pointer to a short array of raw address-valued words (icon/text hint
 * ids into .rodata, NOT null-terminated C strings) - one extra level of
 * indirection versus the flat tables below. */
extern s32 *lbl_80169DC8[6];
extern s32 *lbl_80169DE0[6];
extern s32 *lbl_80169DF8[6];
extern s32 *lbl_80169E10[6];
extern s32 *lbl_80169E28[6];
extern s32 *lbl_80169E40[6];
extern s32 *lbl_80169E58[6];

/* Flat hint-line tables (per-language for F98/FB0, fixed/sound-channel-
 * mask-indexed for the rest): walked directly, one raw address-valued
 * word per slot - no extra pointer indirection, unlike the tables above. */
extern s32 lbl_80169F98[6];
extern s32 lbl_80169FB0[6];
extern s32 lbl_80169D30[4];
extern s32 lbl_80169D40[10];
extern s32 lbl_80169D68[10];
extern s32 lbl_80169D90[6];
extern s32 lbl_80169DA8[8];

/**
 * @note Address: 0x800BFC14
 * @note Size: 0x680
 * @note Match: 77.00% (fuzzy)
 *
 * Allocates a hub-transition hint/message-box widget via AllocPadTriggerPopupRecord (real
 * arg meaning unconfirmed - this function just forwards its own 3 args to
 * it unchanged) and, if that succeeds, configures it per `kind` (0-16):
 * each case picks a screen position (`boxX`/`boxY`), a "box style" byte
 * stored at the widget's own +0xE, a line count, and a per-language (or,
 * for the sound-channel-mask cases 10-13, a fixed) table of hint-line
 * content words fed to AppendWidgetEntry one line at a time. Cases 7/9 gate a
 * `lineStateMask` bit from `g_currentSaveSlot`'s own +0xB8/+0xBC 64-bit
 * field (read as one `(hi:lo)` pair spanning both words - same convention
 * as every other raw-cast struct access in this project, re-read fresh,
 * never cached); cases 10-13 instead loop over consecutive bit positions
 * of that same 64-bit field via 3 differently-offset/sized sub-tables,
 * each populating one hint line per set bit and flagging the FIRST such
 * line found (an inlined variant of the same AppendWidgetEntry-per-line loop,
 * not routed through the shared `lineCount` loop below).
 *
 * Falls through from `kind` 0/5 directly into the shared per-line loop
 * (real retail structure - not a decompiler artifact): for `i` in
 * [0, lineCount), computes a per-line highlight byte (8 if `i` is the
 * caller's `focusIndex`, 1 if `lineStateMask` has bit `i` set - which
 * also advances `focusIndex` past a masked-out line, 0 otherwise), calls
 * AppendWidgetEntry(widget, i, table[i], highlightByte), and - only when
 * `recordCursor` is set (kinds 0-6) - stamps a running line index into a
 * 0xC-byte-strided per-line sub-struct at +0x49 (exact sub-struct layout
 * unconfirmed).
 *
 * After the switch (all 17 `kind`s converge here, whether via the shared
 * loop or their own inline one): sets widget+0x28 bit 0x800 if
 * `focusIndex` went negative, installs fn_800BF0A8 as the widget's
 * per-frame callback via InitPadTriggerPopupRecord(widget, fn_800BF0A8, 0x18, 0), sets
 * +0x34 to 0x18, positions the widget at (boxX, boxY) via the standard
 * fn_800BC158/fn_800BC148 position+target pair (both called with the
 * IDENTICAL (boxX, boxY, 1) triple - "no pending movement" init, same
 * convention documented in game/sweep/sweep_800BC148.c), writes 2 fixed
 * ARGB border/text colors to +0x10/+0x14/+0x18/+0x1C, and - only if
 * `extra` is nonzero - stores it to +0x40.
 *
 * `kind` values outside [0, 16] skip the switch (and its `boxX`/`boxY`/
 * `lineCount` initialization) entirely and fall straight into the common
 * tail with whatever `boxX`/`boxY`/`lineCount`/`table` happen to already
 * hold - real retail dead code (no `default` case in the original
 * switch), reproduced as-is rather than "fixed".
 *
 * NonMatching (28/0x680 bytes short, ~440 real instructions): every
 * callee, table, mask constant, and branch of control flow is confirmed
 * correct via full ground-truth disasm cross-check (including the 64-bit
 * `g_currentSaveSlot`+0xB8/+0xBC mask tests in cases 7/9/10-13, which
 * only reproduce retail's exact and/xor/or compare sequence when written
 * as a real `u64` compared against a real 64-bit constant - decomposing
 * the comparison into two 32-bit halves by hand compiles to a shorter,
 * DIFFERENT sequence). The remaining gap is a single top-of-function
 * register-allocation tie-break (retail assigns r31/r30/r29/r28/r27 to
 * node/boxX/boxY/extra/focusIndex; this compile assigns r27/r26/r25/r31/
 * r30 to the same 5 locals) that cascades into most later instructions
 * showing as "different" while being byte-for-byte the same operation on
 * a renamed register - tried reordering every local declaration and an
 * explicit per-line "cursor" pointer local (matching m2c's own var_r22)
 * without finding the combination that flips MWCC's allocator to
 * retail's mapping; a short decomp-permuter run (tools/permuter_work/
 * SetupHubTransitionHintWidget, GC/2.7 + `-use_lmw_stmw on`, confirmed byte-identical to
 * this project's own ninja build before permuting) got as low as ~8900/
 * 11475 score but did not reach 0 in the time budgeted here. Re-run
 * independently in a later session (~5100 iterations, same flags) and
 * plateaued at the identical 8900 score - reproducible, likely a genuine
 * structural plateau rather than a short-run false negative, though not
 * exhaustively confirmed unfixable. Real
 * struct/field names beyond the confirmed offsets are unconfirmed; no
 * `bl` caller other than game/HubTransitionUpdate.c's own
 * `SetupHubTransitionHintWidget(mask, -1, growAmount)` has been checked.
 */
void *SetupHubTransitionHintWidget(u32 flags, s32 focusIndex, u32 extra) {
    void *node = AllocPadTriggerPopupRecord();
    s32 boxX, boxY;
    s32 lineCount;
    s32 recordCursor;
    u32 lineStateMask;
    s32 *table;
    s32 i;

    if (node != NULL) {
    recordCursor = 1;
    lineStateMask = 0;

    switch (flags) {
    case 0:
    case 5:
        boxX = 0xCC;
        boxY = 0xB4;
        table = lbl_80169DC8[GetLanguage(0)];
        lineCount = 2;
        *(s8 *) ((u8 *) node + 0xE) = 0;
        goto shared_loop;
    case 1:
        table = lbl_80169DE0[GetLanguage(0)];
        goto shared_b;
    case 2:
        table = lbl_80169DF8[GetLanguage(0)];
        goto shared_b;
    case 3:
        table = lbl_80169DC8[GetLanguage(0)];
shared_b:
        boxX = 0xCC;
        *(s8 *) ((u8 *) node + 0xE) = 1;
        boxY = 0xA8;
        lineCount = 3;
        goto shared_loop;
    case 4:
        boxX = 0x98;
        boxY = 0xB4;
        table = lbl_80169E10[GetLanguage(0)];
        lineCount = 2;
        *(s8 *) ((u8 *) node + 0xE) = 2;
        goto shared_loop;
    case 6:
        table = lbl_80169E28[GetLanguage(0)];
        goto shared_b;
    case 7:
        boxX = 0x62;
        boxY = 0x7C;
        table = lbl_80169E40[GetLanguage(0)];
        lineCount = 4;
        *(s8 *) ((u8 *) node + 0xE) = 3;
        recordCursor = 0;
        {
            u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
            u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;
            u64 mask64 = ((u64) hi << 32) | lo;

            if ((mask64 & 0x3FFFFFFFFULL) == 0) {
                lineStateMask = 0x10;
            }
        }
        goto shared_loop;
    case 8:
        boxX = 0xAC;
        boxY = 0xA4;
        table = lbl_80169E58[GetLanguage(0)];
        lineCount = 3;
        recordCursor = 0;
        *(s8 *) ((u8 *) node + 0xE) = 4;
        goto shared_loop;
    case 9: {
        u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
        u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;
        u64 mask64 = ((u64) hi << 32) | lo;

        *(s8 *) ((u8 *) node + 0xE) = 5;
        table = lbl_80169D30;
        boxX = 0x9C;
        boxY = 0x98;
        lineCount = 4;
        if ((mask64 & 0x3FFULL) == 0) {
            lineStateMask = 1;
        }
        if ((mask64 & 0xFFC00ULL) == 0) {
            lineStateMask |= 2;
        }
        if ((mask64 & 0x3F00000ULL) == 0) {
            lineStateMask |= 4;
        }
        if ((mask64 & 0x3FC000000ULL) == 0) {
            lineStateMask |= 8;
        }
        recordCursor = 0;
        goto shared_loop;
    }
    case 10: {
        s32 matched = 0;

        table = lbl_80169D40;
        boxX = 0x7C;
        boxY = 0x50;
        for (i = 0; i < 0xA; i++) {
            u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
            u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;

            if ((((u64) 1 << i) & (((u64) hi << 32) | lo)) != 0) {
                AppendWidgetEntry(node, i, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        *(s8 *) ((u8 *) node + 0xE) = 6;
        goto tail;
    }
    case 11: {
        s32 matched = 0;

        table = lbl_80169D68;
        boxX = 0x7C;
        boxY = 0x50;
        for (i = 0; i < 0xA; i++) {
            s32 bit = i + 0xA;
            u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
            u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;

            if ((((u64) 1 << bit) & (((u64) hi << 32) | lo)) != 0) {
                AppendWidgetEntry(node, bit, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        *(s8 *) ((u8 *) node + 0xE) = 7;
        goto tail;
    }
    case 12: {
        s32 matched = 0;

        table = lbl_80169D90;
        boxX = 0x7C;
        boxY = 0x80;
        for (i = 0; i < 6; i++) {
            s32 bit = i + 0x14;
            u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
            u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;

            if ((((u64) 1 << bit) & (((u64) hi << 32) | lo)) != 0) {
                AppendWidgetEntry(node, bit, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        *(s8 *) ((u8 *) node + 0xE) = 8;
        goto tail;
    }
    case 13: {
        s32 matched = 0;

        table = lbl_80169DA8;
        boxX = 0x7C;
        boxY = 0x68;
        for (i = 0; i < 8; i++) {
            s32 bit = i + 0x1A;
            u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
            u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;

            if ((((u64) 1 << bit) & (((u64) hi << 32) | lo)) != 0) {
                AppendWidgetEntry(node, bit, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        *(s8 *) ((u8 *) node + 0xE) = 9;
        goto tail;
    }
    case 14:
        boxX = 0x9C;
        boxY = 0xD0;
        *(s8 *) ((u8 *) node + 0xE) = 0xA;
        lineCount = 1;
        table = &lbl_80169F98[GetLanguage(0)];
        recordCursor = 0;
        goto shared_loop;
    case 15:
        *(s8 *) ((u8 *) node + 0xE) = 0xB;
        table = &lbl_80169F98[1];
        boxX = 0x9C;
        boxY = 0xD0;
        lineCount = 1;
        recordCursor = 0;
        goto shared_loop;
    case 16:
        boxX = 0x9C;
        boxY = 0xD0;
        *(s8 *) ((u8 *) node + 0xE) = 0xB;
        lineCount = 1;
        table = &lbl_80169FB0[GetLanguage(0)];
        recordCursor = 0;
        goto shared_loop;
    default:
shared_loop: {
        u8 *cursor = (u8 *) node;

        for (i = 0; i < lineCount; i++) {
            s32 lineFlag = 0;

            if (lineStateMask & (1 << i)) {
                lineFlag = 1;
                if (i == focusIndex) {
                    focusIndex += 1;
                }
            } else if (i == focusIndex) {
                lineFlag = 8;
            }
            AppendWidgetEntry(node, i, *table, lineFlag);
            if (recordCursor != 0) {
                *(cursor + 0x49) = (u8) (i + 1);
            }
            table += 1;
            cursor += 0xC;
        }
        break;
    }
    }

tail:
    if (focusIndex < 0) {
        *(u16 *) ((u8 *) node + 0x28) |= 0x800;
    }
    InitPadTriggerPopupRecord(node, fn_800BF0A8, 0x18, 0);
    *(s16 *) ((u8 *) node + 0x34) = 0x18;
    fn_800BC158((s16 *) node, (s16) boxX, (s16) boxY, 1);
    fn_800BC148((s16 *) node, (s16) boxX, (s16) boxY, 1);
    *(s32 *) ((u8 *) node + 0x10) = -1;
    *(s32 *) ((u8 *) node + 0x14) = 0x9DBDC1FF;
    *(s32 *) ((u8 *) node + 0x18) = -1;
    *(s32 *) ((u8 *) node + 0x1C) = 0x1E6173FF;
    if (extra != 0) {
        *(u32 *) ((u8 *) node + 0x40) = extra;
    }
    }
    return node;
}
