#ifndef _GAME_HUBITEM
#define _GAME_HUBITEM

#include <dolphin/types.h>
#include "game/LanguageMenu.h"
#include "game/TextureCacheEntry.h"
#include "game/HubTransition.h"

/*
 * The REAL, complete type of the single shared hub/menu scratch block every
 * g_hubTransitionHandlers phase (game/HubTransition.c) reinterprets - what
 * every phase's own code just calls `item`. This is the type of the value
 * held in `g_hubState` (a real 4-byte pointer slot; the storage
 * declaration in game/OSInternalStateGap1a.c still sizes it as an anonymous
 * `u8[0x8]` matching symbols.txt's own auto-detected 8-byte boundary,
 * intentionally left alone rather than renamed/resized - see that file's
 * own top comment for why touching a gap-filler file's byte counts is
 * dangerous).
 *
 * REAL ALLOCATION (ground truth, not inferred): game/HubTransition.c's
 * `MaybeInitLoadingScreenState` (.text:0x80025A30, not yet ported to C)
 * calls `GameHeapAlloc(0x500)` (`li r3,0x500` / `bl GameHeapAlloc` at
 * 0x80025A70/0x80025A74), stores the result into r31, sets `phase = 7`
 * (`li r0,7` / `stb r0,0(r31)`), then stores the pointer itself into
 * `g_hubState` (`stw r31,-0x7ba8(r13)`, i.e. r13-relative SDA addressing
 * for exactly that symbol's address 0x8029C098). So THE REAL TOTAL SIZE OF
 * THIS BLOCK IS 0x500 (1280) BYTES - not a guess, a direct disasm read of
 * the actual allocation call. The matching exit function
 * (.text:0x8002599C, not yet ported) frees it in reverse: if `helpOverlayHandle`
 * (+0xA4) is non-NULL, calls `ReleasePadTriggerPopupRecord` on it (the SAME free function
 * game/HubTransitionUpdate.c's own dispatcher uses for the identical field);
 * if `titleCatBuffer` (+0x9C) or `unkA0Buffer` (+0xA0) are non-NULL, each is
 * passed to `GameHeapFree` and cleared to NULL; finally the whole block
 * itself is `GameHeapFree`'d and `g_hubState` is reset to NULL.
 *
 * REAL SHAPE - one linear struct, NOT a tagged union: every offset checked
 * below was cross-referenced against every file that touches the shared
 * `item` pointer (game/HubTransitionUpdate.c, game/HubTransitionEntry.c,
 * game/OptionsLanguageSetting.c, plus game/MainMenuState.h/game/OptionsMenu.h's
 * own already-confirmed per-phase private fields) and NO byte range was
 * found where two different phases assign genuinely INCOMPATIBLE meanings
 * to the same offset. What looked like "reinterpreted 20 different ways"
 * from the outside resolves to:
 *   (1) a small shared HEADER (0x00-0x0F, plus xHeld at 0x24 and
 *       scrollPhase at 0x2A) that the outer dispatcher itself
 *       (MaybeUpdateLoadingScreenState) reads/writes on behalf of EVERY
 *       phase, with genuinely consistent meaning everywhere it's touched -
 *       this is exactly what game/MainMenuState.h already modeled as
 *       phase/prevPhase/initialized/cursor/promptScale/xHeld, just
 *       incomplete (it stopped at 0x24 and never named the dispatcher-only
 *       fields at 0x08/0x0C/0x2A/0xA4 because nothing in MainMenuState.c
 *       ITSELF touches them - they're real, just not phase-3-owned);
 *   (2) a ONE-TIME-loaded shared resource pool (0x54-0x9C, the 6
 *       TextureCacheEntry title%s.cat sub-images, populated once by
 *       phase 7/MaybeHubTransitionEntry and consumed generically by
 *       whichever phase's own draw routine wants a particular slot -
 *       genuinely shared DATA, not a phase-private interpretation of
 *       shared bytes);
 *   (3) a per-item highlight-scale scratch array (0x10-0x23) reused with
 *       CONSISTENT meaning ("this row/item's highlight scale") but
 *       different live counts per phase (3 for MainMenuState.cursorScale,
 *       5 for OptionsMenuState.rowScale) - compatible reuse of a
 *       generically-sized array, not a real conflict;
 *   (4) genuinely phase-PRIVATE trailing regions (OptionsMenuState's own
 *       0x25-0x53/0x98 fields, LanguageMenuState's own state at 0x4D8) that
 *       simply don't overlap any other phase's own claimed fields.
 * See game/MainMenuState.h and game/OptionsMenu.h for each phase's own
 * private view of this same block - they're kept as separate, smaller
 * per-phase struct typedefs (not merged into this one) since their own
 * functions (UpdateMainMenuState/MaybeUpdateSoundOptionsMenu) are already
 * landed against those exact types; THIS struct exists specifically for
 * the cross-phase/dispatcher-level code (HubTransitionUpdate.c's own
 * MaybeUpdateLoadingScreenState + draw dispatch, HubTransitionEntry.c,
 * OptionsLanguageSetting.c) that previously reached every one of these
 * fields via raw `(u8 *) item + 0xNN` casts instead of a named type.
 *
 * prevPhase==0xa MYSTERY, resolved in light of this shape: CONFIRMED dead
 * code (see game/HubTransitionUpdate.c's own DrawMovieWaitBackground
 * comment for the full write-site enumeration), NOT a byte-fragment from
 * some other phase's incompatible reinterpretation - there IS no
 * incompatible reinterpretation anywhere in this block for that theory to
 * apply to. The dead branch is simply retail's own defensive code checking
 * for a phase value that provably never occurs, not evidence of a tagged
 * union.
 */
typedef struct HubItem {
    u8 phase;             /* 0x00 - a HubPhase value (game/HubTransition.h); see game/MainMenuState.h */
    u8 prevPhase;         /* 0x01 - a HubPhase value (game/HubTransition.h); see game/MainMenuState.h */
    u8 initialized;       /* 0x02 - see game/MainMenuState.h; also reused by
                            * game/OptionsLanguageSetting.c's own phase 8 as
                            * a 0/1/2 sub-step counter, same "own byte 2"
                            * convention every phase reuses. */
    u8 cursor;            /* 0x03 - see game/MainMenuState.h */
    f32 promptScale;      /* 0x04 - see game/MainMenuState.h; ALSO written
                            * (to g_menuCursorScaleMin, never read back) by
                            * game/OptionsLanguageSetting.c's own phase 8 on
                            * entry - i.e. this is really a generic
                            * "whichever phase is active gets a scratch
                            * float here" slot, not exclusively the title-
                            * screen pulse value (that's just phases 2/3/4's
                            * OWN use of it). */
    s32 *frameCopyPendingPtr; /* 0x08 - dispatcher-owned (MaybeUpdateLoadingScreenState
                            * only): non-NULL gates a call to fn_800BEC88(this)
                            * and, later, ForwardToDrainMessageQueue(this) - the SAME
                            * pointer value forwarded to both, not its address
                            * (CORRECTS an earlier same-project claim that this
                            * field was a plain s32 flag passed by address to
                            * ForwardToDrainMessageQueue - real ground-truth disasm at both
                            * call sites shows a single `lwz` loading this
                            * field's own VALUE, immediately reused unclobbered
                            * for the following `bl`, never an `addi` address
                            * computation; same "pending frame-copy" shape as
                            * CourseSelectState.h/HolePreviewState.h/
                            * SaveSlotSelectState.h's own frameCopyPendingPtr
                            * fields). Real purpose still not independently
                            * understood (see fn_800BEC88/ForwardToDrainMessageQueue's own
                            * files). */
    s32 *textRenderPending; /* 0x0C - dispatcher-owned: non-zero (checked only
                             * when frameCopyPendingPtr is also non-NULL) gates a
                             * call to MaybeInitTextRenderState(textRenderPending) -
                             * really a TextWindowState* (game/
                             * MaybeInitTextRenderState.c), stored generically. */
    u8 pad10[0x14];       /* 0x10-0x23 - per-phase highlight-scale scratch;
                            * see MainMenuState.cursorScale[3] (phase 3) /
                            * OptionsMenuState.rowScale[5] (phase 4) - same
                            * generic array reused at different live sizes,
                            * not modeled here since no cross-phase code
                            * touches it directly. */
    u8 xHeld;             /* 0x24 - see game/MainMenuState.h/game/OptionsMenu.h;
                            * ALSO read/reset generically by the dispatcher
                            * itself (MaybeUpdateLoadingScreenState) to gate
                            * the helpOverlayHandle grow-widget below, and
                            * reset to 0 by game/OptionsLanguageSetting.c's
                            * own phase 8 on entry - genuinely one shared
                            * "X held" byte with the same meaning everywhere,
                            * not a conflict. */
    u8 pad25[5];          /* 0x25-0x29 - phase 4/Options-private (stereoMono..controllerType, see OptionsMenuState) */
    u16 scrollPhase;      /* 0x2A - dispatcher-advanced generic scroll/animation
                            * counter: MaybeUpdateLoadingScreenState increments
                            * this every real tick UNCONDITIONALLY (regardless
                            * of which phase is active) and wraps it to 0 at
                            * 0x780 - the EXACT SAME offset and wrap-at-0x780
                            * shape as OptionsMenuState.scrollPhase, which
                            * feeds it into DrawTiledScrollBackground's
                            * `span` parameter. Confirms these are the SAME
                            * field: a shared, dispatcher-driven scroll-phase
                            * counter that any phase's own draw routine may
                            * consume (only Options' draw routine is
                            * confirmed to actually use it, but the counter
                            * itself is advanced for every phase, not just
                            * when phase 4 is active). */
    u8 pad2C[0x28];       /* 0x2C-0x53 - phase 4/Options-private (blinkPhase..controllerTypeScale, see OptionsMenuState) */
    TextureCacheEntry languageBgEntry; /* 0x54-0x5F - a 6th
                            * TextureCacheEntry-shaped slot, passed as
                            * `renderCtx` to MaybeDrawLanguageSelectMenu by
                            * game/HubTransitionUpdate.c's own
                            * DrawLanguageSelectBackground (phase 8's draw
                            * case) - confirmed same shape (that function
                            * reads its own +8 as a BindTextTexture index,
                            * matching TextureCacheEntry.boundIndex
                            * exactly), but NOT populated by
                            * MaybeHubTransitionEntry's own 5-entry loop below
                            * (that loop only ever touches 0x60-0x9C) - real
                            * populator not found in currently-decompiled
                            * code, left unconfirmed rather than guessed. */
    TextureCacheEntry entries[5]; /* 0x60-0x9B - the 5 real title%s.cat
                            * sub-image cache entries, populated once by
                            * phase 7 (MaybeHubTransitionEntry) from a single
                            * shared LZ-decompressed archive: entries[0]=item+0x60,
                            * [1]=+0x6C, [2]=+0x78, [3]=+0x84, [4]=+0x90 (each
                            * entry exactly 0xC apart, confirmed by that
                            * function's own 5 call sites). Consumers:
                            * DrawLoadingScreenBackground (phase 0) reads
                            * entries[0]/[1].boundIndex, DrawSharedHubBackground
                            * (phases 2/3/4/5's shared background) reads
                            * entries[2]/[3].boundIndex, and
                            * OptionsMenuState.bgTextureCacheIndex (0x98) IS
                            * entries[4].boundIndex - the exact same field,
                            * named twice from 2 different phases' own
                            * vantage points, with fully consistent meaning
                            * both times. */
    void *titleCatBuffer; /* 0x9C - the raw decompressed title%s.cat buffer
                            * pointer, stashed by MaybeHubTransitionEntry
                            * (NULL on a failed load) - freed via GameHeapFree
                            * and cleared to NULL by the hub's own exit
                            * function (.text:0x8002599C) if non-NULL. Not
                            * read back anywhere in currently-decompiled
                            * code. */
    void *unkA0Buffer;     /* 0xA0 - CONFIRMED (via the exit function's own
                            * disasm) to be a second independently
                            * GameHeapAlloc'd/GameHeapFree'd buffer pointer,
                            * freed identically to titleCatBuffer - but no
                            * currently-decompiled code writes it, so its
                            * real purpose/populator is still unconfirmed. */
    void *helpOverlayHandle; /* 0xA4 - the Help message overlay shown while
                            * holding X (CONFIRMED by the user directly from
                            * in-game screenshots - not a guess): allocated
                            * via the shared hint/message-box widget factory
                            * `SetupHubTransitionHintWidget(mask, -1, growAmount)` (see that
                            * file's own comment - it's a generic 17-"kind"
                            * message-box allocator used for many different
                            * UI messages project-wide, of which this Help
                            * overlay is just one caller/kind) while xHeld is
                            * held and this is still NULL, released via
                            * `ReleasePadTriggerPopupRecord` (and reset to NULL) once xHeld
                            * releases - CONFIRMED to be the exact same field
                            * the hub's own exit function (.text:0x8002599C)
                            * also frees via ReleasePadTriggerPopupRecord on a hub teardown
                            * mid-hold. */
    u8 pad_a8[0x430];     /* 0xA8-0x4D7 - unclaimed/unconfirmed; large enough
                            * to hold phase 0's own internal load-sequence
                            * scratch and anything else not yet independently
                            * traced. */
    LanguageMenuState languageMenu; /* 0x4D8-0x4F3 - phase 8's own private
                            * UpdateLanguageSelectMenu/MaybeDrawLanguageSelectMenu
                            * widget instance (game/OptionsLanguageSetting.c),
                            * the same reusable widget game/GameBoot.c's
                            * separate boot-time scratch buffer also embeds
                            * (a DIFFERENT allocation, not this one - see
                            * that file's own `scratch` local). */
    u8 padEnd[0xC];       /* 0x4F4-0x4FF - trailing unclaimed bytes rounding
                            * this struct out to the CONFIRMED real
                            * 0x500-byte GameHeapAlloc size above. */
} HubItem; /* 0x500 bytes total - confirmed via the real GameHeapAlloc(0x500) call site, not inferred from field layout alone. */

/* The loading/hub screen state, allocated by MaybeInitLoadingScreenState and freed by ExitLoadingScreenState; NULL otherwise. */
extern HubItem *g_hubState;

#endif
