#include <dolphin/types.h>
#include "game/SetupHelpPopupWidget.h"
#include "game/PadTriggerPopup.h"
#include "game/fn_800BF0A8.h"

#include "game/GetLanguage.h"
#include "game/SaveSlotState.h"

/**
 * @note Address: 0x800BFC14
 * @note Size: 0x680
 * @note Match: 82.60% (fuzzy)
 *
 * Allocates a help popup via AllocPadTriggerPopupRecord and, if that
 * succeeds, configures it per `kind` (0-16):
 * each case picks a screen position (`boxX`/`boxY`), the popup's
 * `style`, a line count, and a per-language (or,
 * for the sound-channel-mask cases 10-13, a fixed) table of hint-line
 * content words fed to AddPadTriggerPopupItem one line at a time. Cases 7/9 gate a
 * `lineStateMask` bit from `g_currentSaveSlot`'s own +0xB8/+0xBC 64-bit
 * field (read as one `(hi:lo)` pair spanning both words - same convention
 * as every other raw-cast struct access in this project, re-read fresh,
 * never cached); cases 10-13 instead loop over consecutive bit positions
 * of that same 64-bit field via 3 differently-offset/sized sub-tables,
 * each populating one hint line per set bit and flagging the FIRST such
 * line found (an inlined variant of the same AddPadTriggerPopupItem-per-line loop,
 * not routed through the shared `lineCount` loop below).
 *
 * Falls through from `kind` 0/5 directly into the shared per-line loop
 * (real retail structure - not a decompiler artifact): for `i` in
 * [0, lineCount), computes a per-line highlight byte (8 if `i` is the
 * caller's `focusIndex`, 1 if `lineStateMask` has bit `i` set - which
 * also advances `focusIndex` past a masked-out line, 0 otherwise), calls
 * AddPadTriggerPopupItem(widget, i, table[i], highlightByte), and - only when
 * `recordCursor` is set (kinds 0-6) - sets each item's 1-based `icon`.
 *
 * After the switch (all 17 `kind`s converge here, whether via the shared
 * loop or their own inline one): sets flags bit 0x800 if `focusIndex`
 * went negative, installs fn_800BF0A8 as the popup's callback via
 * InitPadTriggerPopupRecord(node, fn_800BF0A8, 0x18, 0), sets
 * `lineHeight` to 0x18, places the popup at (boxX, boxY) with both
 * SetPadTriggerPopupPos and SetPadTriggerPopupSlidePos (so it doesn't
 * slide), sets its four colors, and - only if `resourceSlot` is non-NULL -
 * stores it as the popup's `resourceSlot`.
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
 * node/boxX/boxY/resourceSlot/focusIndex; this compile assigns r27/r26/r25/r31/
 * r30 to the same 5 locals) that cascades into most later instructions
 * showing as "different" while being byte-for-byte the same operation on
 * a renamed register - tried reordering every local declaration and an
 * explicit per-line "cursor" pointer local (matching m2c's own var_r22)
 * without finding the combination that flips MWCC's allocator to
 * retail's mapping; a short decomp-permuter run (tools/permuter_work/
 * SetupHelpPopupWidget, GC/2.7 + `-use_lmw_stmw on`, confirmed byte-identical to
 * this project's own ninja build before permuting) got as low as ~8900/
 * 11475 score but did not reach 0 in the time budgeted here. Re-run
 * independently in a later session (~5100 iterations, same flags) and
 * plateaued at the identical 8900 score - reproducible, likely a genuine
 * structural plateau rather than a short-run false negative, though not
 * exhaustively confirmed unfixable. Real
 * struct/field names beyond the confirmed offsets are unconfirmed; no
 * `bl` caller other than game/FrontEnd.c's own
 * `SetupHelpPopupWidget(mask, -1, growAmount)` has been checked.
 */
PadTriggerPopupRecord *SetupHelpPopupWidget(u32 flags, s32 focusIndex, TextureCacheEntry *resourceSlot) {
    PadTriggerPopupRecord *node = AllocPadTriggerPopupRecord();
    s32 boxX, boxY;
    s32 lineCount;
    s32 recordCursor;
    u32 lineStateMask;
    char **table;
    s32 i;

    if (node != NULL) {
    recordCursor = 1;
    lineStateMask = 0;

    switch (flags) {
    case 0:
    case 5:
        boxX = 0xCC;
        boxY = 0xB4;
        table = lbl_80169DC8[GetLanguage()];
        lineCount = 2;
        node->style = 0;
        goto shared_loop;
    case 1:
        table = lbl_80169DE0[GetLanguage()];
        goto shared_b;
    case 2:
        table = lbl_80169DF8[GetLanguage()];
shared_b:
        boxX = 0xCC;
        node->style = 1;
        boxY = 0xA8;
        lineCount = 3;
        goto shared_loop;
    case 3:
        table = lbl_80169DC8[GetLanguage()];
        goto shared_b;
    case 4:
        boxX = 0x98;
        boxY = 0xB4;
        table = lbl_80169E10[GetLanguage()];
        lineCount = 2;
        node->style = 2;
        goto shared_loop;
    case 6:
        table = lbl_80169E28[GetLanguage()];
        goto shared_b;
    case 7:
        boxX = 0x62;
        boxY = 0x7C;
        table = lbl_80169E40[GetLanguage()];
        lineCount = 4;
        node->style = 3;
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
        table = lbl_80169E58[GetLanguage()];
        lineCount = 3;
        recordCursor = 0;
        node->style = 4;
        goto shared_loop;
    case 9: {
        u32 hi = ((SaveSlotData *) g_currentSaveSlot)->hintSeenHi;
        u32 lo = ((SaveSlotData *) g_currentSaveSlot)->hintSeenLo;
        u64 mask64 = ((u64) hi << 32) | lo;

        node->style = 5;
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
                AddPadTriggerPopupItem(node, i, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        node->style = 6;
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
                AddPadTriggerPopupItem(node, bit, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        node->style = 7;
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
                AddPadTriggerPopupItem(node, bit, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        node->style = 8;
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
                AddPadTriggerPopupItem(node, bit, *table, 8 & -((matched == 0) & 1));
                matched += 1;
            }
            table += 1;
        }
        node->style = 9;
        goto tail;
    }
    case 14:
        boxX = 0x9C;
        boxY = 0xD0;
        node->style = 0xA;
        lineCount = 1;
        table = &lbl_80169F98[GetLanguage()];
        recordCursor = 0;
        goto shared_loop;
    case 15:
        node->style = 0xB;
        table = &lbl_80169F98[1];
        boxX = 0x9C;
        boxY = 0xD0;
        lineCount = 1;
        recordCursor = 0;
        goto shared_loop;
    case 16:
        boxX = 0x9C;
        boxY = 0xD0;
        node->style = 0xB;
        lineCount = 1;
        table = &lbl_80169FB0[GetLanguage()];
        recordCursor = 0;
        goto shared_loop;
    default:
shared_loop: {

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
            AddPadTriggerPopupItem(node, i, *table, lineFlag);
            if (recordCursor != 0) {
                node->items[i].icon = i + 1;
            }
            table += 1;
        }
        break;
    }
    }

tail:
    if (focusIndex < 0) {
        node->flags |= 0x800;
    }
    InitPadTriggerPopupRecord(node, fn_800BF0A8, 0x18, 0);
    node->lineHeight = 0x18;
    SetPadTriggerPopupPos(node, boxX, boxY, 1);
    SetPadTriggerPopupSlidePos(node, boxX, boxY, 1);
    node->itemColor = 0xFFFFFFFF;
    node->disabledColor = 0x9DBDC1FF;
    node->highlightColor = 0xFFFFFFFF;
    node->textColor = 0x1E6173FF;
    if (resourceSlot != NULL) {
        node->resourceSlot = resourceSlot;
    }
    }
    return node;
}
