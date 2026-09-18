#ifndef GAME_FADESTATE_H
#define GAME_FADESTATE_H

#include <dolphin/types.h>

/**
 * Shared secondary UI fade/"grow-state" timer (real backing storage:
 * game/DolphinRuntimeState.c, .bss, 0x40 = 64 bytes; was an opaque
 * `u8 g_fadeState[0x40]` byte array). Sibling of `g_screenFadeOverlay`
 * (include/game/ScreenFadeOverlay.h) - both are driven by nearly
 * identical per-frame "advance elapsed toward duration, clear on
 * completion" helpers (`AdvanceScreenFadeOverlay` for g_screenFadeOverlay,
 * `MaybeUpdateFadeState` for g_fadeState) and are drawn by sibling
 * functions (`DrawScreenFadeOverlay` / `fn_8013F0F0`, the latter still
 * undecompiled). `g_fadeState`'s own real 0x40-byte span ends EXACTLY
 * where `g_screenFadeOverlay` begins in .bss (confirmed via
 * game/HubTransitionUpdate.c's own comment, where retail reuses the
 * already-materialized `&g_screenFadeOverlay` register via a negative
 * displacement to also reach `&g_fadeState`) - `g_fadeState` MUST stay
 * declared immediately before `g_screenFadeOverlay` in
 * game/DolphinRuntimeState.c or this adjacency (and the codegen that
 * depends on it) breaks.
 *
 * **Shared-leading-struct hypothesis, investigated and NOT confirmed**:
 * both globals' first 4 bytes/2 floats (phase-like byte, an unconfirmed
 * byte, a flags byte, elapsed/duration floats) look superficially like a
 * shared embedded "FadeTimer" sub-struct. A full audit turned up no
 * direct proof: `AdvanceScreenFadeOverlay` (void *ctx, f32 delta) is called
 * at every one of its ~20 call sites with `&g_screenFadeOverlay` and
 * NEVER with `g_fadeState`; conversely `MaybeUpdateFadeState`,
 * `InitSmoothedRumbleValue`, and `fn_8013F710` (the 3 generic-pointer helpers that
 * touch g_fadeState's own front bytes) are called at every one of their
 * own sites with `g_fadeState` and NEVER with `&g_screenFadeOverlay`. No
 * generic helper was found called with both globals as the same
 * argument. Worse for the hypothesis: `InitSmoothedRumbleValue` WRITES g_fadeState's
 * own offset +0x1 (real confirmed behavior - see `unk1` below), while
 * `g_screenFadeOverlay`'s analogous +0x1 (`easingType`) is a real curve
 * selector set only via `SetScreenFadeOverlayEasingType` - the two
 * fields' actual runtime semantics diverge, not just their names. Also,
 * `InitSmoothedRumbleValue` is independently confirmed to ALSO be used as a generic
 * "smoothed value with 2 rates and a target" initializer for an
 * unrelated pad-rumble-channel record (indirected through
 * `lbl_8029C068`, see game/InitSmoothedRumbleValue.c's own top comment) - so the
 * 0-0x14/0x3C field shape it imposes is a genuinely reused template
 * across multiple unrelated systems, not evidence specific to
 * g_screenFadeOverlay. Given this, g_fadeState is kept as its OWN
 * struct (not merged into a shared type with ScreenFadeOverlay) - but
 * see `phase`/`flags`/`elapsed`/`duration` below, which use the same
 * names ScreenFadeOverlay's own analogous fields use, since those 4
 * fields' semantics (not just their shape) really do match. If stronger
 * evidence surfaces later (e.g. a 3rd shared generic consumer), revisit.
 *
 * Every field below is confirmed via a full project-wide audit
 * (2026-09-13) of every file that reads/writes a `g_fadeState` byte
 * offset directly, PLUS every generic-pointer helper independently
 * confirmed to be called ONLY with `g_fadeState` (`MaybeUpdateFadeState`
 * - game/UpdateFadeState.c, TRUE 100%; `InitSmoothedRumbleValue` - game/InitSmoothedRumbleValue.c,
 * NonMatching; `fn_8013F710` - game/sweep/sweep_8013F710.c, TRUE 100%).
 * No file anywhere in the project accesses any offset outside the set
 * documented here:
 *  - phase: active/kind byte. Set via InitSmoothedRumbleValue's own `phase` (was
 *    `b`) parameter (values 1/2/list[-1]-derived seen at call sites);
 *    checked `!= 0` (active) / `== 1` (specific mode) by nearly every
 *    consumer, matching MaybeUpdateFadeState's own confirmed guard
 *    ("only runs while phase is 1 or 2"); cleared to 0 by many
 *    *StateInit-style reset functions and one dispatch-table opcode
 *    handler (game/ActorEventHandlerCluster_80029FFC.c). Named `phase`
 *    (not `kind`, unlike ScreenFadeOverlay) to match the name
 *    MaybeUpdateFadeState's own already-landed doc comment uses.
 *  - unk1: zeroed by InitSmoothedRumbleValue as part of its generic front-field
 *    reset; separately overwritten to a literal 1 by fn_8013F710 right
 *    after, at both of fn_8013F710's confirmed call sites
 *    (game/ActorEventHandlerCluster_80029FFC.c's OpInitSecondGrowState,
 *    game/MaybeUpdateCourseSelectTransitionOut.c). No confirmed READ site
 *    anywhere - real purpose (beyond "gets set to 1 sometimes") unconfirmed.
 *    Deliberately NOT named `easingType` - ScreenFadeOverlay's own
 *    analogous byte is a real multi-value (0-3) curve selector with a
 *    dedicated setter; this byte's only confirmed values are 0 and a
 *    literal 1, a different real shape.
 *  - unk2: always written as 0 by InitSmoothedRumbleValue; no confirmed read site
 *    anywhere in the project (same "written but never read" shape as
 *    ScreenFadeOverlay's own `unk2`, which is why this field keeps the
 *    same name, though ScreenFadeOverlay's is always written 2, not 0).
 *  - flags: bit 0 is a "started"/"in-use" flag, OR'd in by nearly every
 *    caller right after setup (e.g. `g_fadeState.flags |= 1`); read back
 *    as `flags & 1` by MaybeUpdateFadeState to decide whether reaching
 *    the elapsed/duration target should reset `phase` to 0. Also passed
 *    by value to the still-undecompiled fn_8006E930 (game/ResultsState.c).
 *  - elapsed/duration: feed `elapsed >= duration` completion checks
 *    project-wide (e.g. game/ActorEventHandlerCluster_80029FFC.c's
 *    OpGetGrowStateProgressComplete, game/MaybeUpdateCourseSelectTransitionOut.c)
 *    and are the exact fields MaybeUpdateFadeState grows/clamps every
 *    frame while phase is 1 or 2. elapsed is reset to 0.0f and duration
 *    set from the caller-supplied `duration` parameter by InitSmoothedRumbleValue.
 *  - unkC/unk10: both written by InitSmoothedRumbleValue from its own generic `e`/`f`
 *    parameters (real per-call values, e.g. lbl_8029CFD0/lbl_8029D3E0/
 *    lbl_8029E008 - small nonzero float constants). No confirmed read
 *    site anywhere in the project - real purpose unconfirmed.
 *  - posAccum/rate: posAccum is zeroed by InitSmoothedRumbleValue; MaybeUpdateFadeState
 *    grows it every call via `posAccum += rate * dt` (confirmed via
 *    ground-truth disasm, TRUE 100% - see game/UpdateFadeState.c's own
 *    doc comment, which already names these "a position accumulator" and
 *    "rate"). Note InitSmoothedRumbleValue does NOT write `rate` - no confirmed
 *    writer exists in currently-decompiled source. (The generic-pointer
 *    helper called immediately before InitSmoothedRumbleValue at all 3 of
 *    its own confirmed call sites is now identified as
 *    AttachMessageTextureCacheEntry (game/AttachMessageTextureCacheEntry.c,
 *    real address 0x8013F684, TRUE 100%, confirmed via ground-truth disasm
 *    of all 3 real bl callers project-wide) - it writes `ctx`'s own +0x34
 *    field, i.e. inside `pad1C` below, NOT `rate` at +0x18. The earlier
 *    "plausible candidate for rate" hypothesis is superseded - ruled out.)
 *  - pad1C: genuinely unconfirmed byte range (+0x1C-+0x3B) EXCEPT +0x34,
 *    which AttachMessageTextureCacheEntry writes a generic `entry`
 *    pointer into at all 3 of its own g_fadeState call sites (see above) -
 *    no consuming file anywhere in the project reads it back, so the
 *    field's real purpose/name stays unconfirmed and it's kept as plain
 *    byte padding per this project's own standing rule
 *    (kero_data_structure_not_just_bytes): don't guess a name/type for
 *    bytes with no confirmed READ site.
 *  - level: written by InitSmoothedRumbleValue from its own `duration`-shaped `d`
 *    parameter UNLESS `d <= 0.0f`, in which case a fallback 0.001f
 *    literal is stored instead (InitSmoothedRumbleValue's own local variable name,
 *    kept here for consistency). No confirmed read site anywhere in the
 *    project - real purpose unconfirmed.
 */
typedef struct FadeState {
    u8 phase;       /* +0x00 */
    u8 unk1;        /* +0x01 - unconfirmed purpose, see above */
    u8 unk2;        /* +0x02 - unconfirmed purpose, see above */
    u8 flags;       /* +0x03 - bit 0 = started/in-use */
    f32 elapsed;    /* +0x04 */
    f32 duration;   /* +0x08 */
    f32 unkC;       /* +0x0C - unconfirmed purpose, see above */
    f32 unk10;      /* +0x10 - unconfirmed purpose, see above */
    f32 posAccum;   /* +0x14 */
    f32 rate;       /* +0x18 */
    u8 pad1C[0x20]; /* +0x1C - unconfirmed */
    f32 level;      /* +0x3C - unconfirmed purpose, see above */
} FadeState;

extern FadeState g_fadeState;

#endif
