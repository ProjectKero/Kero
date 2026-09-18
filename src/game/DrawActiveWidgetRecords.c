#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/GameState.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/MtxRowConcat.h"
#include "game/Message.h"
#include "game/fn_8012D7E0.h"
#include "game/DrawActiveWidgetRecords.h"

/* The shared resource-load-record manager - see game/AllocWidgetRecord.c's
 * own extern comment for the full allocation-time layout (a `u8 count`
 * header at +0, an active-record bitset byte at +1, a cached
 * texture-cache-entry pointer at +4, `count` fixed-stride 0xD0-byte records
 * starting at +0x10). This function (like game/FreeAllWidgetRecords.c and
 * game/fn_800BB594.c, both confirmed via the same ground-truth disasm
 * cross-check) walks records starting at the manager pointer itself with
 * 0-based stride 0xD0 - i.e. its own `record + 0xNN` field offsets read
 * 0x10 lower than game/AllocWidgetRecord.c's own `record + 0x10 + 0xNN`
 * framing for what is numerically the same byte. */
extern u8 *lbl_8029C188;

extern const f32 lbl_8029EDA0; /* 1.0f - real value confirmed via direct DOL float read; same pooled literal as game/AllocWidgetRecord.c/game/fn_800BB594.c's own use */
extern const f32 lbl_8029EDBC; /* 0.0f - real value confirmed via direct DOL float read; same pooled literal as game/AllocWidgetRecord.c/game/fn_800BB594.c's own use */

/* Called instead of drawing whenever the current game state is 0x11 - real
 * behavior/signature unconfirmed elsewhere (genuinely unreferenced project-
 * wide beyond this one call site), 0-arg per ground-truth disasm (no
 * argument-setup instructions before the `bl`). */
extern void fn_80098A78(void);

/* Not yet decompiled elsewhere (real address 0x800BA164, size 0x604) - a
 * big per-record text-draw-prep helper, called here with the SAME
 * `record + 0x10` sub-struct pointer game/AdvanceMessageTypewriter.c's own
 * `self` argument uses (real 1-arg shape confirmed via ground-truth
 * disasm - no other argument-setup instructions before the `bl`). */
extern void fn_800BA164(void *self);

/* Real 4-entry function-pointer table at this exact call site - also
 * referenced by game/sweep_data/sweep_data_8024B138.c's own comment there,
 * though that comment's own index formula (`((flags>>1)&3)*4`, i.e. flag
 * bits 1-2) doesn't hold up against ground-truth disasm/rawdiff at THIS
 * call site: `rlwinm r0,r0,0x1f,0x1c,0x1d` (SH=31, a rotate-RIGHT-by-1, not
 * left) resolves to `(flags >> 3) & 3` - flag bits 3-4, one position
 * higher. Only slot 0 (fn_800B9C2C) is a real, non-trivial function - the
 * other 3 are genuine confirmed no-ops (Nop_800B9C28/24/20). Declared
 * locally as a typed array (rather than reusing that file's own untyped
 * 4-void*-member struct definition) to match this call site's own real
 * (self, fontAtlas, table) argument shape. */
typedef void (*WidgetGlyphDrawFn)(void *self, void *fontAtlas, void *table);
extern WidgetGlyphDrawFn lbl_8024FFF0[4];

/**
 * @note Address: 0x800BB32C
 * @note Size: 0x268
 * @note Match: 95.23% fuzzy (612/616 raw bytes correct; every branch target/
 *       callee/relocation confirmed correct via ground-truth disasm and
 *       raw_bytes_match)
 *
 * Per-frame DRAW step for every currently-active record reachable via the
 * shared resource-load-record manager blob lbl_8029C188 (see
 * game/AllocWidgetRecord.c's own top comment for the manager layout) - the
 * render-side sibling of game/fn_800BB594.c's own per-frame TICK step
 * (both walk the exact same manager with the exact same 0-based framing;
 * this function even reads the same `+0x70` phase float that
 * game/fn_800BB594.c's own tick step writes). Called with zero arguments
 * once per frame from many *StateUpdate.c handlers project-wide
 * (game/CharacterSelectState.c, game/LevelStateUpdate.c,
 * game/SaveSlotSelectState.c, game/CourseSelectStateUpdate.c,
 * game/HubTransitionUpdate.c, game/LevelStateUpdateAttractMode.c,
 * game/LevelStateUpdateStrokePlay.c, game/MaybeUpdateSaveScreenState.c,
 * game/MaybeUpdateSlideshowState.c, game/ResultsStateUpdate.c) - always
 * AFTER that same state's own game/fn_800BB594.c call and interleaved with
 * other real GX draw calls in the same function, confirming this really
 * does issue draw commands (SetChannelMtx/BindTextTexture/a glyph-draw
 * dispatch), not just bookkeeping, despite living in an "Update" file (an
 * established project pattern - see e.g. game/DrawChampionAimRibbon.c's
 * own call sites).
 *
 * If the current game state is 0x11, calls fn_80098A78() instead of
 * drawing anything and returns.
 *
 * Otherwise, if the manager hasn't been allocated yet, does nothing.
 * Otherwise, lazily kicks a resource load for the manager's own cached
 * texture-cache entry (+4) if its own +4 handle is still the -1 sentinel
 * (`fn_8012D7E0(entry, 1, 0x430)` - the exact same "kick the load the
 * moment it's about to be drawn" idiom as game/DrawIndexedLevelBox.c's own
 * fn_8012D7E0 call and game/AttachMessageTextureCacheEntry.c's own +4
 * sentinel check), then for each bit set in the manager's own
 * active-record bitmask byte (+1), for that record:
 *   - skip (but still count) if the record has no +0x34 glyph buffer
 *     allocated yet, or if its own +0x30 flags word has bit 0x4 set (a
 *     real confirmed "don't draw this record" gate - meaning beyond that
 *     unconfirmed);
 *   - build a scale/pivot matrix: identity by default, but if the +0x30
 *     flags word has bit 0x1000 or 0x2000 set (the SAME "currently
 *     opening/closing" bits game/fn_800BB594.c's own +0x70 phase advance
 *     tests), reads that same +0x70 phase (inverted, `1.0f - phase`, when
 *     bit 0x1000 is set) as a uniform scale factor; if that scale is
 *     exactly 0.0f the record is fully collapsed and this record is
 *     skipped entirely (still counted); otherwise sets the matrix's own
 *     [0][0]/[1][1] diagonal to the scale and its own [3][0]/[3][1]
 *     translation to `pivot * (1.0f - scale)` (the standard "scale around
 *     a fixed pivot" transform), where `pivot = (boxWidth * pivotFracX,
 *     boxHeight * pivotFracY)` - `boxWidth`/`boxHeight` are the record's
 *     own +0x14/+0x16 fields (game/AllocWidgetRecord.c's own "rounded-up
 *     box width/height" fields) and `pivotFracX`/`pivotFracY` are its own
 *     +0x18/+0x1c fields (game/AllocWidgetRecord.c's own "0.0f" default
 *     float fields - real per-widget anchor fractions, unconfirmed beyond
 *     that default);
 *   - concats that scale/pivot matrix with a translate-only matrix built
 *     from the record's own +0x10/+0x12 screen position
 *     (game/AllocWidgetRecord.c's own `x`/`y` fields) and +0x78 Z
 *     (game/AllocWidgetRecord.c's own "1.0f default" field) via
 *     fn_801402A8, then applies the combined matrix via
 *     `SetChannelMtx(0, ...)`;
 *   - if the record's own +0x7c flags word has bit 0x10 set, calls the
 *     SAME per-record function-pointer field game/fn_800BB594.c's own
 *     tick step calls (+0x84), here with mode `3` and a raw `0` 3rd
 *     argument instead of that function's own mode `2`+dt - i.e. this one
 *     field/signature is reused for both a per-frame "tick" invocation and
 *     a per-frame "draw" invocation, gated by 2 different bits of the same
 *     +0x7c word; if that call returns non-zero, this record is done for
 *     this pass;
 *   - otherwise, unless the +0x30 flags word has bit 0x800 set, binds the
 *     manager's own cached texture-cache entry's own +8 texture id via
 *     BindTextTexture and calls fn_800BA164(record + 0x10);
 *   - either way, dispatches through the real 4-entry lbl_8024FFF0 table
 *     (see its own comment above) as
 *     `lbl_8024FFF0[(flags >> 3) & 3](record + 0x10, SetFontAtlas(record's
 *     own +0x2f font-atlas-index byte - game/AdvanceMessageTypewriter.c's
 *     own `self[0x1f]` field, same real byte through that function's own
 *     0x10-lower "self" framing), lbl_8024FFF0)`.
 *
 * Finally, if any record was active this pass, resets the channel matrix
 * back to identity via one more `Mtx44Identity`/`SetChannelMtx(0, ...)`
 * pair - real cleanup, only needed when this function actually touched the
 * channel matrix during the loop.
 *
 * Struct/field semantics beyond what's cross-confirmed above are left as
 * raw offset casts, same as game/FreeAllWidgetRecords.c/game/fn_800BB594.c/
 * game/ResetResourceRecordManager.c.
 *
 * NonMatching: raw_bytes_match confirms every instruction/operand/branch
 * target/relocation matches retail except one spot in the scale/pivot
 * matrix computation - retail rounds the (already-single-precision) phase
 * value into a second register via a redundant `frsp` before reusing it in
 * both `fmadds` calls; this compiles the same 2 `fneg`+2 `fmadds` shape but
 * reuses the one register directly, 1 instruction (4 bytes) short (612/616
 * real bytes). Tried: `pivot*(1.0f-phase)` (CSE'd to a shared `fsubs`+2
 * `fmuls`, 2 short), `pivot - pivot*phase` (fused to `fnmsubs`x2, 4 short),
 * a separate named copy of `phase` before the fmadds pair (no change), and
 * a genetic decomp-permuter run (~50 evaluated candidates, best found no
 * improvement over this shape) - a real MWCC register-scheduling tie-break,
 * not chased further.
 */
void DrawActiveWidgetRecords(void) {
    if (g_gameStateIndex == 0x11) {
        fn_80098A78();
        return;
    }

    {
        u8 *mgr = lbl_8029C188;

        if (mgr != NULL) {
            Mtx44 mtx2 __attribute__((aligned(16)));
            Mtx44 mtx1 __attribute__((aligned(16)));
            Mtx44 mtx0 __attribute__((aligned(16)));
            void *entry = *(void **) (mgr + 4);
            s32 localMask = mgr[1];
            u8 *record = mgr;
            s32 i;
            s32 activeCount;

            if (*(s32 *) ((u8 *) entry + 4) == -1) {
                fn_8012D7E0(entry, 1, 0x430);
            }

            activeCount = 0;
            for (i = 0; localMask != 0; record += 0xD0, i++) {
                s32 bit = 1 << i;
                void *loopEntry;
                s32 texId;
                u16 recordFlags;

                if (!(localMask & bit)) {
                    continue;
                }
                localMask &= ~bit;

                loopEntry = *(void **) (mgr + 4);
                texId = *(s32 *) ((u8 *) loopEntry + 8);

                if (*(void **) (record + 0x34) == NULL) {
                    goto count_record;
                }
                if (*(u16 *) (record + 0x30) & 4) {
                    goto count_record;
                }

                Mtx44Identity(mtx0);
                recordFlags = *(u16 *) (record + 0x30);

                if (recordFlags & 0x3000) {
                    f32 boxWidth = (f32) *(s16 *) (record + 0x14);
                    f32 boxHeight = (f32) *(s16 *) (record + 0x16);
                    f32 pivotFracX = *(f32 *) (record + 0x18);
                    f32 pivotFracY = *(f32 *) (record + 0x1c);
                    f32 pivotOffsetX = boxWidth * pivotFracX;
                    f32 pivotOffsetY = boxHeight * pivotFracY;
                    f32 phase = *(f32 *) (record + 0x70);

                    if (recordFlags & 0x1000) {
                        phase = lbl_8029EDA0 - phase;
                    }

                    if (phase == lbl_8029EDBC) {
                        goto count_record;
                    }

                    {
                        f32 negPivotOffsetX = -pivotOffsetX;
                        f32 negPivotOffsetY = -pivotOffsetY;

                        mtx0[1][1] = phase;
                        mtx0[0][0] = phase;
                        mtx0[3][0] = negPivotOffsetX * phase + pivotOffsetX;
                        mtx0[3][1] = negPivotOffsetY * phase + pivotOffsetY;
                    }
                }

                Mtx44Identity(mtx1);
                mtx1[3][0] = (f32) *(s16 *) (record + 0x10);
                mtx1[3][1] = (f32) *(s16 *) (record + 0x12);
                mtx1[3][2] = *(f32 *) (record + 0x78);

                fn_801402A8(mtx0, mtx0, mtx1);
                SetChannelMtx(0, mtx0);

                if (*(u32 *) (record + 0x7c) & 0x10) {
                    s32 (*tickFn)(void *, s32, u32) = *(void **) (record + 0x84);

                    if (tickFn(record + 0x10, 3, 0) != 0) {
                        goto count_record;
                    }
                }

                if (!(*(u16 *) (record + 0x30) & 0x800)) {
                    BindTextTexture(texId);
                    fn_800BA164(record + 0x10);
                }
                lbl_8024FFF0[(*(u16 *) (record + 0x30) >> 3) & 3](
                    record + 0x10, SetFontAtlas(record[0x2f]), lbl_8024FFF0);

count_record:
                activeCount++;
            }

            if (activeCount > 0) {
                Mtx44Identity(mtx2);
                SetChannelMtx(0, mtx2);
            }
        }
    }
}
