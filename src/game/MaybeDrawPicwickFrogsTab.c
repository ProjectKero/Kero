#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "game/SaveSlotState.h"
#include "game/DrawQuad.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/SetTevPresetA.h"
#include "game/Message.h"
#include "game/MaybeDrawPicwickFrogsTab.h"


/* Real named .sdata2 pooled constants (confirmed via m2c re-decompile
 * against a fresh disasm of this function) - this file previously used
 * bare `255.0f`/`28.0f`/`24.0f` literals, which compile to an anonymous
 * MWCC pool label at the exact same instruction position rather than a
 * relocation pointing at these real named symbols (the standing "always
 * fix, never accept" anonymous-vs-named pooled constant rule). */
extern const f32 kFrogGlowAlphaScale255; /* 255.0f - alpha scale for the translucent backdrop quads */
extern const f32 kFrogGlowHalfWidth28;   /* 28.0f - per-frog owned-glow quad half-width/x-offset */
extern const f32 kFrogGlowHalfHeight24;  /* 24.0f - per-frog owned-glow quad half-height/y-offset */

/* Shared 640-entry render-slot-handle array - see game/LevelStateUpdate.c's
 * own extern comment for the full identity writeup. */
extern s32 g_renderSlotHandleTable[640];

/* 8-byte-stride table at g_actorManager->unk4c; reading `+8` off a given
 * index actually lands on the NEXT slot's own first field - same
 * struct-array-subscript trick used throughout this project (e.g.
 * game/TestPointWithinScaledRadiusOfAabb.c's own identically-named/shaped TableEntry8). */
typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/* Opaque atlas-rect-ish tables - real callers/shapes already surveyed in
 * game/sweep_data/sweep_data_8016A5F8.c's own top comments (this
 * function is one of the real callers that survey found: BindTextTexture,
 * DrawColoredQuad(Offset)/DrawQuadOffsetXY, MaybeSetTevPresetA,
 * MaybeEnableBlendingB, fn_800A4CAC = DrawColoredQuadAtCorners). Both are real
 * TexturedRect arrays - see that file's own current definitions. */
extern TexturedRect lbl_8016A92C[102];
extern TexturedRect lbl_8016AF8C[45];

/* The real 15-frog name/bio table - see game/DrawAttractModeThrowMarkerBoard.c's own extern
 * comment for the full identity writeup (8 bytes/entry: {char *name,
 * char *bio}), and game/sweep_data/sweep_data_8024B138.c's own top
 * comment for the parent table's full identity list. This is the
 * FROGS-tab's own "player picks/browses an owned frog and sees its
 * name+bio" screen (a real screenshot of Picwick's FROGS tab shows this
 * exact "STOCKED" grid + name/description readout) - the primary
 * consumer this table was always missing until now (the only other
 * confirmed reader, game/DrawAttractModeThrowMarkerBoard.c's Attract Mode throw-marker
 * overlay, is a minor secondary user of the same data). */
extern u8 g_activeFrogRosterTable[];

/* Local-only view of g_activeFrogRosterTable's real {name, bio} entry shape (not
 * declared project-wide - DrawAttractModeThrowMarkerBoard.c's own convention of a raw u8[]
 * base + explicit byte offsets stays as-is there) used ONLY to reproduce
 * retail's own real indexing shape for the 1-based `frogId` lookup below:
 * ground-truth disasm shows retail computes `table + frogId*8` (NOT
 * `(frogId-1)*8`) then reads the name/bio fields via the LOAD's own -8/-4
 * immediate offset, i.e. real source indexes `((FrogEntry *) table +
 * frogId)[-1]`, not `(frogId - 1)`-in-the-multiply. Both are numerically
 * identical; only the struct-typed, index-then-subtract-one-entry form
 * reproduces retail's exact instruction shape (compute the address once,
 * fold the "-1 entry" into the load's own immediate offset). */
typedef struct {
    void *name;
    void *bio;
} FrogEntry;

#include "game/ForwardSimpleEvent1.h"
#include "game/fn_800A5F68.h"
#include "game/ComputeTextLineWidth.h"

/* fn_800A5F68 is MaybeForwardSimpleEvent1's own real underlying target,
 * called DIRECTLY at this file's own 2 sites (bypassing the wrapper) with
 * a real 8th argument (0x41) in r10 - CONFIRMED, not circumstantial:
 * game/ForwardSimpleEvent1.c's own plain-C reconstruction
 * (`fn_800A5F68(eventId, ..., color, eventId)` - the wrapper's own
 * eventId, duplicated as the 8th arg) compiles byte-for-byte identical
 * to retail, which is only possible if fn_800A5F68 genuinely has this
 * 8-arg signature. See that file's own top comment for the full
 * evidence trail. Not itself decompiled here (out of this function's
 * own scope). */

/* Ground-truth-disasm-confirmed (0x801378AC) to walk a null-terminated
 * string byte by byte, accumulating each glyph's own advance width from
 * the current font's glyph-width table (a small per-glyph-range lookup
 * gated on a font-state global at -0x7370(r13), returning 0 if that
 * global is NULL) - i.e. "this string's own total on-screen pixel
 * width". Its own return value here feeds the bio text draw's own first
 * argument (`+0x55`), i.e. the bio is positioned relative to how wide the
 * name string rendered. Not itself decompiled here (out of this
 * function's own scope, a separate text/font-metrics subsystem). */

/**
 * @note Address: 0x8005E73C
 * @note Size: 0x2E8
 * @note Match: 69.26% (fuzzy)
 *
 * Picwick's own FROGS-tab draw half (game state 4's 3-tab FROGS/ITEMS/
 * OPTIONS management screen - see game/PicwickMenuGrid.c's own top
 * comment for the full screen writeup). Called from DrawPicwickScreenFrame (game/
 * DrawPicwickScreenFrame.c, now decompiled - the screen's own top-level draw
 * dispatcher) only while `state+0x20` (a per-tab crossfade byte, reused
 * below to build this function's own text colors) is nonzero - the same
 * "gate a screen panel behind its own fade byte/timer" idiom documented in
 * game/MaybeDrawVsSetupWizard.c's own top comment, just a plain byte
 * here instead of a float timer.
 *
 * Draws, every call:
 *  1. Two translucent white backdrop quads (`lbl_8016AF8C+0x40`/`+0x270`,
 *     alpha from `state+0x1C`), each preceded by the same
 *     "BindSlotMessageTexture"-style idiom already established in
 *     game/MaybeDrawVsSetupWizard.c: resolve `g_renderSlotHandleTable[5]`/`[4]`'s own
 *     render-slot handle to a message-texture id via
 *     `g_actorManager->unk4c`'s 8-byte-stride table, then
 *     `MaybeEnableBlendingB`/`BindTextTexture`/`MaybeSetTevPresetA`.
 *  2. A per-frog "owned" highlight-glow quad for each of the 13 FROGS-tab
 *     list slots whose own `g_currentSaveSlot[i+9]` byte is nonzero (the
 *     SAME per-slot byte range game/PicwickMenuGrid.c's own mode 4/5
 *     dispatch reads/shifts as a "recently picked" list - real meaning of
 *     the value itself, beyond "nonzero = owned", not confirmed), sized
 *     from that slot's own per-widget position/rate fields (`+0x27C`/
 *     `+0x4EC`/`+0x70C`, same fields game/PicwickMenuGrid.c's own mode
 *     4/5 handlers animate) and picking a style rect from `lbl_8016A92C`
 *     via `slot + (count-1)*15 + 3` - real meaning of `count` (read as
 *     the gate itself) beyond "a style-rect selector" not confirmed.
 *  3. While in mode 4 (`state+0x7DF==4`, PicwickMenuGrid.c's own "FROGS:
 *     browse/pick sub-mode"): if the cursor's own reordered slot
 *     (`g_currentSaveSlot[cursor+6]`, the SAME "anchor" field that file's
 *     own mode-4 handler shifts/reassigns) names a nonzero frog id, draws
 *     that frog's name (`MaybeForwardSimpleEvent1`, `g_activeFrogRosterTable`'s own
 *     field0 at `(id-1)*8`) then its bio (`fn_800A5F68` direct, field1 at
 *     `(id-1)*8+4`, positioned via the name's own measured pixel width -
 *     `ComputeTextLineWidth`).
 *  4. While in mode 5 (`state+0x7DF==5`, that file's own "FROGS: browse
 *     the empty/default list state"): the same name+bio draw, but keyed
 *     directly off the cursor byte at `state+0x7E3` (no anchor
 *     indirection - gated on that SAME slot's own `g_currentSaveSlot[
 *     cursor+9]` "owned" byte from step 2, not a saved frog id).
 *
 * THE primary "select a frog, see its name+bio" screen this table was
 * always missing a proven direct consumer for (see game/DrawAttractModeThrowMarkerBoard.c's
 * own top comment) - found via `tools/elfutil.py`'s `find_sda_refs`
 * against `g_activeFrogRosterTable`'s own real address, then ground-truth disasm +
 * m2c (build/GKREB2/asm/auto_01_8005DD34_text.s) to confirm the full
 * body. `g_actorManager`'s own struct shape and the various small
 * per-index tables above are NOT independently confirmed - kept as raw
 * offset casts, same convention as game/LevelStateUpdateAttractMode.c's
 * own top comment.
 *
 * NonMatching (first cut) - real control flow/field offsets/call shapes
 * all confirmed via m2c + ground-truth disasm cross-check, not guessed;
 * not yet chased to byte-exact.
 *
 * UPDATE 2026-09-06: 2 real fixes found this pass. (1) A stale
 * `symbols.txt` entry (`fn_800A4CAC`, never renamed when
 * game/DrawColoredQuadAtCorners.c landed under its real name) made
 * retail's own disasm show a DIFFERENT symbol name than this file's
 * real `DrawColoredQuadAtCorners` call at the exact same address -
 * fixed project-wide in symbols.txt, not just here. (2) The mode-4
 * (FROGS browse/pick) frog name/bio lookup computed `g_activeFrogRosterTable +
 * (frogId - 1) * 8` directly; real disasm shows retail instead computes
 * `table + frogId * 8` ONCE then folds the "-1 entry" into the LOAD's
 * own `-8`/`-4` immediate offset - i.e. real source indexes
 * `((FrogEntry *) table + frogId)[-1]`, not `(frogId - 1)` inside the
 * multiply. Declaring a local-only `FrogEntry {void *name; void *bio;}`
 * struct and rewriting both the name and bio lookups as `entry[-1]`
 * reproduces retail's exact `lwz rX, -0x8/-0x4(r5)` load shape (verified
 * instruction-for-instruction, register number aside). Mode 5's
 * (0-based `idx5`) equivalent lookups were ALREADY the correct direct-
 * indexed shape (no offset trick needed there) and were left alone.
 * fuzzy_match_percent 68.55% -> 69.26% combined (112 -> 111 real word
 * diffs) - a real, if modest, gain; the bulk of the remaining gap is
 * register-allocation churn around these same call sites, not further
 * structural bugs.
 */
void MaybeDrawPicwickFrogsTab(void *state) {
    u8 *saveSlot = (u8 *) g_currentSaveSlot;
    u32 backdropColor;
    s32 i;
    u8 cursor;
    u8 frogId;

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        u16 idx = *(u16 *) (slot + 0x14);
        TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
        u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

        u8 alpha = (u8) (s32) (kFrogGlowAlphaScale255 * *(f32 *) ((u8 *) state + 0x1C));
        backdropColor = alpha | 0xFFFF0000;
        backdropColor |= 0xFF00;

        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) (entry + 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuad(&lbl_8016AF8C[4], 1, backdropColor);
        DrawColoredQuad(&lbl_8016AF8C[39], 1, backdropColor);
    }

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[4];
        u16 idx = *(u16 *) (slot + 0x14);
        TableEntry8 *table = (TableEntry8 *) g_actorManager->shapeTable;
        u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;

        MaybeEnableBlendingB();
        BindTextTexture(*(u16 *) (entry + 0x2E));
        MaybeSetTevPresetA(1);
    }

    for (i = 0; i < 0xD; i++) {
        u8 count = saveSlot[i + 9];

        if (count != 0) {
            u8 *rec = (u8 *) state + i * 0x10;
            f32 rate = *(f32 *) (rec + 0x70C);
            f32 cxF = kFrogGlowHalfWidth28 + *(f32 *) (rec + 0x27C);
            f32 cyF = kFrogGlowHalfHeight24 + *(f32 *) (rec + 0x4EC);
            s32 cx = (s32) cxF;
            s32 cy = (s32) cyF;
            s32 hw = (s32) (kFrogGlowHalfWidth28 * rate);
            s32 hh = (s32) (kFrogGlowHalfHeight24 * rate);
            s32 rectIdx = i + (count - 1) * 0xF + 3;

            DrawColoredQuadAtCorners(&lbl_8016A92C[rectIdx], 1, backdropColor,
                cx - hw, cy - hh, cx + hw, cy + hh);
        }
    }

    SetFontAtlas(0);

    /* Both branches below re-read the frog-id byte (and the g_activeFrogRosterTable
     * table base pointer) a SECOND time from memory for the bio lookup,
     * rather than reusing a cached pointer/index from the name lookup
     * just above it - confirmed via m2c re-decompile (the same "retail
     * often re-reads a field fresh rather than caching" idiom the
     * register-tiebreak playbook already documents elsewhere in this
     * project). Written to match that exact redundant re-read. */
    cursor = *((u8 *) state + 0x7E2);
    if (*((u8 *) state + 0x7DF) == 4 && (frogId = saveSlot[cursor + 6]) != 0) {
        u8 fadeByte = *((u8 *) state + 0x20);
        FrogEntry *entry = (FrogEntry *) g_activeFrogRosterTable + frogId;
        void *namePtr = entry[-1].name;

        MaybeForwardSimpleEvent1(0x41, 0x174, 0x12, 0x17, 0, namePtr, fadeByte | 0xFA420000 | 0x9500);
        {
            FrogEntry *entry2 = (FrogEntry *) g_activeFrogRosterTable + saveSlot[cursor + 6];
            fn_800A5F68(ComputeTextLineWidth(namePtr) + 0x55, 0x174, 0x12, 0x17, 1,
                entry2[-1].bio, fadeByte | 0x7D0000 | 0xFC00, 0x41);
        }
    }

    if (*((u8 *) state + 0x7DF) == 5) {
        u8 idx5 = *((u8 *) state + 0x7E3);

        if (saveSlot[idx5 + 9] != 0) {
            u8 fadeByte = *((u8 *) state + 0x20);
            void *namePtr = *(void **) (g_activeFrogRosterTable + idx5 * 8);

            MaybeForwardSimpleEvent1(0x41, 0x174, 0x12, 0x15, 0, namePtr, fadeByte | 0xFA420000 | 0x9500);
            fn_800A5F68(ComputeTextLineWidth(namePtr) + 0x55, 0x174, 0x12, 0x17, 1,
                *(void **) (g_activeFrogRosterTable + *((u8 *) state + 0x7E3) * 8 + 4), fadeByte | 0x7D0000 | 0xFC00, 0x41);
        }
    }
}
