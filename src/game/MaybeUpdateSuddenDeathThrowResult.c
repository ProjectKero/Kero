#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/MaybeUpdateSuddenDeathThrowResult.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/fn_8006CE34.h"
#include "game/fn_8006D15C.h"
#include "game/fn_80006414.h"
#include "game/fn_80006AA4.h"

extern f32 lbl_8029DE88, lbl_8029DE8C, lbl_8029DE90, lbl_8029DE94, lbl_8029DE98;
extern f32 lbl_8029DE9C, lbl_8029DEA0, lbl_8029DEA4, lbl_8029DEA8, lbl_8029DEAC;
extern f32 lbl_8029DEB0, lbl_8029DEB4, lbl_8029DEB8, lbl_8029DEBC, lbl_8029DEC0;
extern f32 lbl_8029DEC4, lbl_8029DEC8, lbl_8029DECC, lbl_8029DED0, lbl_8029DED4;
extern f32 lbl_8029DED8, lbl_8029DEDC, lbl_8029DEE0, lbl_8029DEE4, lbl_8029DEE8;
extern f32 lbl_8029DEEC, lbl_8029DEF0, lbl_8029DEF4, lbl_8029DEF8, lbl_8029DEFC;

/**
 * @note Address: 0x80069BE0
 * @note Size: 0x1494
 *
 * Sudden Death's slot-7 per-"kind" sub-state handler (see
 * game/sweep_data/sweep_data_8016A5F8.c's own `lbl_8016E77C` table
 * comment) - by far the largest of the 10 entries. Runs while the active
 * player's throw-result caption/board is on screen (see
 * game/LevelStateUpdateSuddenDeath.c's own top comment): first
 * accumulates the active pad's own analog-stick tilt into a persistent
 * X/Y "flick" counter (`sub->unk0`/`sub->unk4`, wrapping every 0x1E units
 * into `sub->unk808`/`+4`'s own -0x1F4..0x1F4 range) and OR's the real
 * D-pad-shaped bits 1/2/4/8 (PAD_BUTTON_LEFT/RIGHT/DOWN/UP) into a local
 * event mask alongside the pad's own real `trg` bits (so a stick flick is
 * treated exactly like a D-pad press) - then dispatches on
 * `sub->unk9` (the "throw-result board" sub-state: 0 = idle/waiting,
 * 1/2 = 2 different board layouts, each installed by fn_8006D15C/
 * fn_8006CE34 respectively, 3 = "board dismissed", default = -1 "no
 * change").
 *
 * The core "which sound/caption to show" mechanism: whenever the event
 * mask's PAD_BUTTON_A bit is set (sub-state 1's own "advance a throw"
 * path), the active player's own 5-entry throw-outcome-code array
 * (`g_levelData + activePlayer*0xA0 + 0x14 + slot + 0x71`, values 4-17)
 * is read for the CURRENT throw slot and fed through an identical
 * 4-way grouping switch TWICE (once for "advance" and once for "undo"):
 * codes {7,9,12,13,16} -> `MaybePlayUISound(0x155)`, {5,10,11,14,17} ->
 * `0x156`, {4,6,8} -> `0x157`, {15} -> `0x158` - i.e. the 14 possible
 * per-throw outcome codes collapse to only 4 shared sound effects,
 * grouped by (as far as could be determined from this function's own
 * control flow) throw-distance/quality tier, NOT by character identity:
 * the array is indexed by the ACTIVE PLAYER's own current-throw-slot
 * counter (`sub->unkC`/`unkD`, incremented/decremented like a small
 * deque, capped at 4-5 entries) rather than by any per-character
 * selector, and is a completely different array (different base, index
 * source, and value domain) than the confirmed per-character costume
 * tables `lbl_8016E728`/`lbl_801677F8` (game/LevelStateSuddenDeath.c) -
 * those are indexed by `g_levelTransitionParams` at level-SETUP time,
 * not by anything derived from this per-throw slot counter. No pointer
 * table referencing the project's trophy/name string blob
 * (game/sweep_data/sweep_data_80143640.c's own `"#1 Scooter"`-style
 * entries) was found anywhere in this function or its 5 callees either.
 *
 * The actual on-screen CAPTION text is not composed here: `fn_80006AA4`
 * (called with the same +0x71 outcome code) is what re-points the live
 * caption Actor (`g_levelData+0x298`) at one of 14 pre-existing,
 * pre-composed per-outcome caption Actors (`lbl_80262AD8[code+0x12A]`,
 * i.e. slots 302-315) - see that function's own top comment for the full
 * mechanism and why the literal caption strings could not be
 * independently recovered from static analysis alone.
 *
 * Real struct shape of the `sub` working record (`g_levelData+0x808`)
 * and the active player's own throw-record array are NOT independently
 * confirmed - kept as raw offset casts, same convention as
 * game/LevelStateUpdateSuddenDeath.c's own top comment. Confirmed via
 * m2c (build/GKREB2/asm/auto_01_80069BE0_text.s) + ground-truth disasm
 * of both internal jump tables (`jumptable_8016C2D8`/`jumptable_8016C310`,
 * game/sweep_data/sweep_data_8016A5F8.c); NonMatching, first cut - not
 * chased to byte-exact given the size of this function.
 *
 * INVESTIGATED 2026-09-05 (relocation-SET comparison of retail's real
 * disasm vs this compile's own object, same technique used to land real
 * fixes on the other LevelStateUpdate* siblings this pass): confirmed 2
 * distinct residual classes here, NEITHER a quick win given this
 * function's size (0x1494 bytes):
 *   1) `jumptable_8016C2D8`/`jumptable_8016C310` show as "missing" from
 *      this compile's own relocations, but they are NOT actually missing
 *      - this file's own switch statements for the 2 identical 4-way
 *      sound-group dispatches (grouping confirmed correct: {7,9,12,13,16}/
 *      {5,10,11,14,17}/{4,6,8}/{15}, matching both real tables' own
 *      14-entry contents index-for-index) DO compile to real jump tables,
 *      just MWCC's own per-object anonymous pool labels (`@267`/`@268`)
 *      instead of the specific named symbols dtk assigns retail's already-
 *      linked copy - the accepted "static/compiler-synthesized data with
 *      no symbols.txt entry" residual class (see
 *      kero_raw_bytes_match_two_bugs_fixed memory), not a real bug.
 *   2) A genuine, NOT-yet-fixed structural gap: retail caches roughly a
 *      dozen of this file's own `lbl_8029DE88`..`lbl_8029DEFC`-range pooled
 *      float constants into PERSISTENT callee-saved float registers
 *      (f24-f31) ONCE per case block and reuses them across every one of
 *      that block's many field-store statements; this file's current C
 *      (a direct, honest transcription - each field write reads its own
 *      global fresh) lets MWCC re-load the same constant fresh via `f0`
 *      before every single store instead, cascading into a difference at
 *      nearly every store in the function. Also found while comparing:
 *      `lbl_8029DF00`/`lbl_8029DF08` (real `double`s, exactly 2^52 and
 *      2^52+2^31 - the classic "magic-double integer-to-float" bias
 *      constants, same mechanism as this project's other confirmed
 *      magic-double sites) are genuinely used by retail's own `MTRandom()
 *      & 0x7FFF` -> float conversions inside the per-slot init loops
 *      (case 0/1's `for (i = 0; i < 5; i++)` blocks) - this file's current
 *      plain `(f32) (MTRandom() & 0x7FFF)` cast is semantically correct
 *      but MWCC doesn't reach for the identical instruction sequence
 *      retail's own compile does at these specific call sites. Fixing
 *      this properly means restructuring most of the function's field-
 *      init blocks to cache each reused constant into a local variable at
 *      the top of its own scope (mirroring retail's real register
 *      lifetime) - a substantial, mechanical but large rewrite, out of
 *      scope for this pass given the size and the risk of a partial/
 *      unverified rewrite; a real, concrete lead for a future dedicated
 *      pass, not a vague "too big to chase" dismissal.
 */
s32 MaybeUpdateSuddenDeathThrowResult(void *ctx, PadSlot *pad, f32 dt) {
    u8 *c = (u8 *) ctx;
    u8 *sub = c + 0x808;
    u8 *player = c + (c[0xE] * 0xA0) + 0x14;
    u32 mask = pad->trg;
    s8 stickX = pad->prevStickX;
    s8 stickY = pad->prevStickY;

    if (stickX < -0x1E) {
        if (*(s32 *) (sub + 0) == 0) {
            mask |= PAD_BUTTON_LEFT;
        }
        *(s32 *) (sub + 0) = stickX + *(s32 *) (sub + 0) + 0x1E;
    } else if (stickX > 0x1E) {
        if (*(s32 *) (sub + 0) == 0) {
            mask |= PAD_BUTTON_RIGHT;
        }
        *(s32 *) (sub + 0) = (stickX + *(s32 *) (sub + 0)) - 0x1E;
    } else {
        *(s32 *) (sub + 0) = 0;
    }

    if (stickY < -0x1E) {
        if (*(s32 *) (sub + 4) == 0) {
            mask |= PAD_BUTTON_DOWN;
        }
        *(s32 *) (sub + 4) = stickY + *(s32 *) (sub + 4) + 0x1E;
    } else if (stickY > 0x1E) {
        if (*(s32 *) (sub + 4) == 0) {
            mask |= PAD_BUTTON_UP;
        }
        *(s32 *) (sub + 4) = (stickY + *(s32 *) (sub + 4)) - 0x1E;
    } else {
        *(s32 *) (sub + 4) = 0;
    }

    if (*(s32 *) (sub + 0) < -0x1F4) {
        mask |= PAD_BUTTON_LEFT;
        *(s32 *) (sub + 0) += 0xC8;
    } else if (*(s32 *) (sub + 0) > 0x1F4) {
        mask |= PAD_BUTTON_RIGHT;
        *(s32 *) (sub + 0) -= 0xC8;
    }
    if (*(s32 *) (sub + 4) < -0x1F4) {
        mask |= PAD_BUTTON_DOWN;
        *(s32 *) (sub + 4) += 0xC8;
    } else if (*(s32 *) (sub + 4) > 0x1F4) {
        mask |= PAD_BUTTON_UP;
        *(s32 *) (sub + 4) -= 0xC8;
    }

    switch (sub[9]) {
    default:
        return -1;
    case 3:
        return (*(u8 *) (sub + 0x928) == 0) ? 0 : -1;

    case 0:
        if (mask & PAD_BUTTON_B) {
            u8 *rec = c + (c[0xE] * 0xA0);
            s32 i;
            u8 *e;

            if ((rec[0x14] != 0) || ((u8) (*g_levelTransitionParams - 4) <= 1U) || (*g_levelTransitionParams == 2)) {
                e = sub + 0x558;
                *(f32 *) (sub + 0x82C) = lbl_8029DE88;
                *(f32 *) (sub + 0x83C) = lbl_8029DE8C;
                *(f32 *) (sub + 0x840) = lbl_8029DE90;
                *(f32 *) (sub + 0x830) = lbl_8029DE90;
                *(f32 *) (sub + 0x84C) = lbl_8029DE94;
                *(f32 *) (sub + 0x85C) = lbl_8029DE98;
                *(f32 *) (sub + 0x860) = lbl_8029DE9C;
                *(f32 *) (sub + 0x850) = lbl_8029DE9C;
                *(f32 *) (sub + 0x88C) = lbl_8029DEA0;
                *(f32 *) (sub + 0x89C) = lbl_8029DEA4;
                *(f32 *) (sub + 0x8A0) = lbl_8029DE9C;
                *(f32 *) (sub + 0x890) = lbl_8029DE9C;
                *(f32 *) (sub + 0x8EC) = lbl_8029DE94;
                *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                *(f32 *) (sub + 0x900) = lbl_8029DEAC;
                *(f32 *) (sub + 0x8F0) = lbl_8029DEAC;
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = lbl_8029DEB0;
                    *(f32 *) (e + 0x24) = lbl_8029DEB4;
                    *(f32 *) (e + 0x18) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
                    *(f32 *) (e + 0x28) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
                    *(f32 *) (e + 0x44) = lbl_8029DEB4;
                    e += 0x50;
                }
                *(f32 *) (sub + 0x7FC) = lbl_8029DEB4;
                *(f32 *) (sub + 0x800) = lbl_8029DE9C;
                *(f32 *) (sub + 0x81C) = lbl_8029DEB4;
            } else {
                *(f32 *) (sub + 0x82C) = lbl_8029DEBC;
                *(f32 *) (sub + 0x83C) = lbl_8029DEC0;
                *(f32 *) (sub + 0x840) = lbl_8029DE9C;
                *(f32 *) (sub + 0x830) = lbl_8029DE9C;
                *(f32 *) (sub + 0x84C) = lbl_8029DEC4;
                *(f32 *) (sub + 0x85C) = lbl_8029DEC8;
                *(f32 *) (sub + 0x860) = lbl_8029DECC;
                *(f32 *) (sub + 0x850) = lbl_8029DECC;
                *(f32 *) (sub + 0x86C) = lbl_8029DEC4;
                *(f32 *) (sub + 0x87C) = lbl_8029DEC8;
                *(f32 *) (sub + 0x880) = lbl_8029DECC;
                *(f32 *) (sub + 0x870) = lbl_8029DECC;
                *(f32 *) (sub + 0x7FC) = lbl_8029DEB4;
                *(f32 *) (sub + 0x800) = lbl_8029DE9C;
                *(f32 *) (sub + 0x81C) = lbl_8029DEB4;
            }
            sub[9] = 3;
            ClearPadSlotFlags(1);
            sub[8] = 0;
            *(f32 *) (sub + 0x930) = lbl_8029DEB4;
            *(f32 *) (sub + 0x934) = lbl_8029DED0;
            MaybePlayUISound(0x188);
        } else if (mask & PAD_BUTTON_A) {
            MaybePlayUISound(0x178);
            if (sub[0xB] != 0) {
                fn_8006CE34(sub);
            } else {
                fn_8006D15C(sub);
            }
        } else {
            if (mask & PAD_BUTTON_UP) {
                if (sub[0xB] != 0) {
                    MaybePlayUISound(0x184);
                    sub[0xB] = 0;
                    *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_DOWN) {
                if (sub[0xB] == 0) {
                    MaybePlayUISound(0x184);
                    sub[0xB] = 1;
                    *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }
        return -1;

    case 1:
        if (mask & PAD_BUTTON_B) {
            u8 *rec = c + (c[0xE] * 0xA0);

            if ((rec[0x14] != 0) || ((u8) (*g_levelTransitionParams - 4) <= 1U) || (*g_levelTransitionParams == 2)) {
                u8 *e = sub + 0x558;
                s32 i;

                *(f32 *) (sub + 0x82C) = lbl_8029DE88;
                *(f32 *) (sub + 0x83C) = lbl_8029DE8C;
                *(f32 *) (sub + 0x840) = lbl_8029DE90;
                *(f32 *) (sub + 0x830) = lbl_8029DE90;
                *(f32 *) (sub + 0x84C) = lbl_8029DE94;
                *(f32 *) (sub + 0x85C) = lbl_8029DE98;
                *(f32 *) (sub + 0x860) = lbl_8029DE9C;
                *(f32 *) (sub + 0x850) = lbl_8029DE9C;
                *(f32 *) (sub + 0x88C) = lbl_8029DEA0;
                *(f32 *) (sub + 0x89C) = lbl_8029DEA4;
                *(f32 *) (sub + 0x8A0) = lbl_8029DE9C;
                *(f32 *) (sub + 0x890) = lbl_8029DE9C;
                *(f32 *) (sub + 0x8EC) = lbl_8029DE94;
                *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                *(f32 *) (sub + 0x900) = lbl_8029DEAC;
                *(f32 *) (sub + 0x8F0) = lbl_8029DEAC;
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = lbl_8029DEB0;
                    *(f32 *) (e + 0x24) = lbl_8029DEB4;
                    *(f32 *) (e + 0x18) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
                    *(f32 *) (e + 0x28) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
                    *(f32 *) (e + 0x44) = lbl_8029DEB4;
                    e += 0x50;
                }
                *(f32 *) (sub + 0x7FC) = lbl_8029DEB4;
                *(f32 *) (sub + 0x800) = lbl_8029DE9C;
                *(f32 *) (sub + 0x81C) = lbl_8029DEB4;
                sub[9] = 3;
                ClearPadSlotFlags(1);
                sub[8] = 0;
                *(f32 *) (sub + 0x930) = lbl_8029DEB4;
                *(f32 *) (sub + 0x934) = lbl_8029DED0;
                MaybePlayUISound(0x188);
            } else {
                u8 *e = sub + 0x558;
                s32 i;

                MaybePlayUISound(0x17B);
                sub[9] = 0;
                *(f32 *) (sub + 0x82C) = lbl_8029DEBC;
                *(f32 *) (sub + 0x83C) = lbl_8029DED8;
                *(f32 *) (sub + 0x840) = lbl_8029DE90;
                *(f32 *) (sub + 0x830) = lbl_8029DE90;
                *(f32 *) (sub + 0x84C) = lbl_8029DEC4;
                *(f32 *) (sub + 0x85C) = lbl_8029DEDC;
                *(f32 *) (sub + 0x860) = lbl_8029DE9C;
                *(f32 *) (sub + 0x850) = lbl_8029DE9C;
                *(f32 *) (sub + 0x86C) = lbl_8029DEC4;
                *(f32 *) (sub + 0x87C) = lbl_8029DEE0;
                *(f32 *) (sub + 0x880) = lbl_8029DEAC;
                *(f32 *) (sub + 0x870) = lbl_8029DEAC;
                *(f32 *) (sub + 0x7DC) = lbl_8029DEE4;
                *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
                *(f32 *) (sub + 0x81C) = lbl_8029DEE8;
                *(f32 *) (sub + 0x88C) = lbl_8029DEA0;
                *(f32 *) (sub + 0x89C) = lbl_8029DEA4;
                *(f32 *) (sub + 0x8A0) = lbl_8029DE9C;
                *(f32 *) (sub + 0x890) = lbl_8029DE9C;
                *(f32 *) (sub + 0x8EC) = lbl_8029DE94;
                *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
                *(f32 *) (sub + 0x900) = lbl_8029DEAC;
                *(f32 *) (sub + 0x8F0) = lbl_8029DEAC;
                for (i = 0; i < 5; i++) {
                    *(f32 *) (e + 0x14) = lbl_8029DEB0;
                    *(f32 *) (e + 0x24) = lbl_8029DEB4;
                    *(f32 *) (e + 0x18) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
                    *(f32 *) (e + 0x28) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
                    *(f32 *) (e + 0x44) = lbl_8029DEB4;
                    e += 0x50;
                }
            }
        } else if (mask & PAD_BUTTON_A) {
            u8 slot = sub[0xC];
            u8 *rec = c + (c[0xE] * 0xA0);
            s32 remaining = rec[0x8B] - 1;
            s32 thisOne = (rec + slot)[0x85] - 1;
            s32 kind;

            if (thisOne < 0) {
                kind = 4;
            } else if (thisOne < 3) {
                kind = 0;
            } else if (remaining < 0) {
                kind = 1;
            } else if (remaining == (s32) slot) {
                kind = 2;
            } else {
                kind = 3;
            }

            switch (kind) {
            case 0: {
                u8 idx = sub[0xC];
                s32 pos = (idx * 0x43) + 0xB4;
                u8 *e = sub + (idx * 0x50);
                s32 i;

                MaybePlayUISound(0x131);
                fn_80006AA4(player[idx + 0x71]);
                if (player[0x77] > idx) {
                    player[0x77] -= 1;
                    *(f32 *) (sub + 0x90C) = (f32) (((player[0x77] - 1) * 0x43) + 9);
                    *(f32 *) (sub + 0x910) = lbl_8029DED0;
                }

                for (i = idx; i < 4; i++) {
                    player[i + 0x71] = player[i + 0x72];
                    *(f32 *) (e + 0x55C) = (f32) pos;
                    *(f32 *) (e + 0x558) = (f32) (((i + 1) * 0x43) + 0xB4);
                    *(f32 *) (e + 0x560) = lbl_8029DED0;
                    pos += 0x43;
                    e += 0x50;
                }

                player[0x75] = 0;
                if (((u8 *) player)[sub[0xC] + 0x71] == 0) {
                    u8 curSlot;
                    s32 kind2;
                    u8 *slotRec = sub + (sub[0xC] * 0x50);

                    *(f32 *) (slotRec + 0x57C) = lbl_8029DEEC;
                    *(f32 *) (slotRec + 0x580) = lbl_8029DE9C;
                    if (sub[0xC] != 0) {
                        sub[0xC] -= 1;
                    }
                    slotRec = sub + (sub[0xC] * 0x50);
                    *(f32 *) (slotRec + 0x580) = lbl_8029DE9C;

                    curSlot = sub[0xC];
                    remaining = rec[0x8B] - 1;
                    thisOne = (rec + curSlot)[0x85] - 1;
                    if (thisOne < 0) {
                        kind2 = 4;
                    } else if (thisOne < 3) {
                        kind2 = 0;
                    } else if (remaining < 0) {
                        kind2 = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind2 = 2;
                    } else {
                        kind2 = 3;
                    }
                    if (kind2 == 4) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEF0 + (f32) (sub[0xC] * 0x43);
                }
                break;
            }
            case 1: {
                f32 pos;

                fn_80006AA4(player[slot + 0x71]);
                player[0x77] = sub[0xC] + 1;
                pos = (f32) ((sub[0xC] * 0x43) + 9);
                *(f32 *) (sub + 0x90C) = pos;
                *(f32 *) (sub + 0x908) = pos;
                *(f32 *) (sub + 0x940) = lbl_8029DEEC;
                *(f32 *) (sub + 0x944) = lbl_8029DE9C;

                switch (((u8 *) player)[sub[0xC] + 0x71]) {
                case 7: case 9: case 12: case 13: case 16:
                    MaybePlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    MaybePlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    MaybePlayUISound(0x157);
                    break;
                case 15:
                    MaybePlayUISound(0x158);
                    break;
                }
                break;
            }
            case 2:
                MaybePlayUISound(0x178);
                fn_80006AA4(0);
                player[0x77] = 0;
                *(f32 *) (sub + 0x940) = lbl_8029DEB4;
                *(f32 *) (sub + 0x944) = lbl_8029DED0;
                break;
            case 3:
                MaybePlayUISound(0x178);
                fn_80006AA4(0);
                fn_80006AA4(((u8 *) player)[sub[0xC] + 0x71]);
                player[0x77] = sub[0xC] + 1;
                *(f32 *) (sub + 0x90C) = (f32) ((sub[0xC] * 0x43) + 9);
                *(f32 *) (sub + 0x910) = lbl_8029DED0;

                switch (((u8 *) player)[sub[0xC] + 0x71]) {
                case 7: case 9: case 12: case 13: case 16:
                    MaybePlayUISound(0x155);
                    break;
                case 5: case 10: case 11: case 14: case 17:
                    MaybePlayUISound(0x156);
                    break;
                case 4: case 6: case 8:
                    MaybePlayUISound(0x157);
                    break;
                case 15:
                    MaybePlayUISound(0x158);
                    break;
                }
                break;
            default:
                MaybePlayUISound(0x17C);
                break;
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (sub[0xC] != 0) {
                    s32 kind;
                    u8 curSlot;
                    u8 *rec = c + (c[0xE] * 0xA0);
                    s32 remaining, thisOne;
                    u8 *e0 = sub + (sub[0xC] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x57C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    sub[0xC] -= 1;
                    e0 = sub + (sub[0xC] * 0x50);
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEF0 + (f32) (sub[0xC] * 0x43);

                    curSlot = sub[0xC];
                    remaining = rec[0x8B] - 1;
                    thisOne = (rec + curSlot)[0x85] - 1;
                    if (thisOne < 0) {
                        kind = 4;
                    } else if (thisOne < 3) {
                        kind = 0;
                    } else if (remaining < 0) {
                        kind = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind = 2;
                    } else {
                        kind = 3;
                    }
                    if (kind == 4) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = sub[0xC];
                if ((curIdx < 4U) && (player[curIdx + 0x72] != 0)) {
                    s32 kind;
                    u8 curSlot;
                    u8 *rec = c + (c[0xE] * 0xA0);
                    s32 remaining, thisOne;
                    u8 *e0 = sub + (sub[0xC] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x57C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    sub[0xC] += 1;
                    e0 = sub + (sub[0xC] * 0x50);
                    *(f32 *) (e0 + 0x580) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEF0 + (f32) (sub[0xC] * 0x43);

                    curSlot = sub[0xC];
                    remaining = rec[0x8B] - 1;
                    thisOne = (rec + curSlot)[0x85] - 1;
                    if (thisOne < 0) {
                        kind = 4;
                    } else if (thisOne < 3) {
                        kind = 0;
                    } else if (remaining < 0) {
                        kind = 1;
                    } else if (remaining == (s32) curSlot) {
                        kind = 2;
                    } else {
                        kind = 3;
                    }
                    if (kind == 4) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }
        return -1;

    case 2:
        if (mask & PAD_BUTTON_B) {
            u8 *e = sub + 0x558;
            s32 i;
            u32 r;
            f32 f2, f4;

            MaybePlayUISound(0x17B);
            sub[9] = 0;
            *(f32 *) (sub + 0x82C) = lbl_8029DEBC;
            *(f32 *) (sub + 0x83C) = lbl_8029DED8;
            *(f32 *) (sub + 0x840) = lbl_8029DE90;
            *(f32 *) (sub + 0x830) = lbl_8029DE90;
            *(f32 *) (sub + 0x84C) = lbl_8029DEC4;
            *(f32 *) (sub + 0x85C) = lbl_8029DEDC;
            *(f32 *) (sub + 0x860) = lbl_8029DE9C;
            *(f32 *) (sub + 0x850) = lbl_8029DE9C;
            *(f32 *) (sub + 0x86C) = lbl_8029DEC4;
            *(f32 *) (sub + 0x87C) = lbl_8029DEE0;
            *(f32 *) (sub + 0x880) = lbl_8029DEAC;
            *(f32 *) (sub + 0x870) = lbl_8029DEAC;
            *(f32 *) (sub + 0x7DC) = lbl_8029DEE4;
            *(f32 *) (sub + 0x7EC) = lbl_8029DED4 + (f32) (sub[0xB] * 0x35);
            *(f32 *) (sub + 0x81C) = lbl_8029DEE8;
            *(f32 *) (sub + 0x8AC) = lbl_8029DEF4;
            *(f32 *) (sub + 0x8BC) = lbl_8029DEA4;
            *(f32 *) (sub + 0x8C0) = lbl_8029DE9C;
            *(f32 *) (sub + 0x8B0) = lbl_8029DE9C;
            *(f32 *) (sub + 0x8EC) = lbl_8029DE94;
            *(f32 *) (sub + 0x8FC) = lbl_8029DEA8;
            *(f32 *) (sub + 0x900) = lbl_8029DEAC;
            *(f32 *) (sub + 0x8F0) = lbl_8029DEAC;
            *(f32 *) (sub + 0x6FC) = lbl_8029DEF8;
            *(f32 *) (sub + 0x70C) = lbl_8029DEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            *(f32 *) (sub + 0x700) = (lbl_8029DEB8 * f2) + lbl_8029DE90;
            r = MTRandom() & 0x7FFF;
            f4 = (f32) r;
            f2 = (lbl_8029DEB8 * f4) + lbl_8029DE90;
            *(f32 *) (sub + 0x710) = f2;
            *(f32 *) (sub + 0x72C) = lbl_8029DEB4;
            *(f32 *) (sub + 0x74C) = lbl_8029DEF8;
            *(f32 *) (sub + 0x75C) = lbl_8029DEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            *(f32 *) (sub + 0x750) = (lbl_8029DEB8 * f2) + lbl_8029DE90;
            r = MTRandom() & 0x7FFF;
            f4 = (f32) r;
            f2 = (lbl_8029DEB8 * f4) + lbl_8029DE90;
            *(f32 *) (sub + 0x760) = f2;
            *(f32 *) (sub + 0x77C) = lbl_8029DEB4;
            *(f32 *) (sub + 0x79C) = lbl_8029DEF8;
            *(f32 *) (sub + 0x7AC) = lbl_8029DEB4;

            r = MTRandom() & 0x7FFF;
            f2 = (f32) r;
            *(f32 *) (sub + 0x7A0) = (lbl_8029DEB8 * f2) + lbl_8029DE90;
            *(f32 *) (sub + 0x7B0) = (lbl_8029DEB8 * (f32) (MTRandom() & 0x7FFF)) + lbl_8029DE90;
            *(f32 *) (sub + 0x7CC) = lbl_8029DEB4;

            (void) e;
            (void) i;
        } else if (mask & PAD_BUTTON_A) {
            u8 *rec = c + (c[0xE] * 0xA0);
            u8 slot = sub[0xD];

            if (slot != rec[0x7C]) {
                u8 field78;

                MaybePlayUISound(0x178);
                rec[0x7C] = slot;
                field78 = (rec + slot)[0x78];
                fn_80006414(field78 - 1, *(void **) (rec + (slot * 4) + 0x18));
                *(f32 *) (sub + 0x8CC) = (f32) ((slot * 0x43) + 9);
                *(f32 *) (sub + 0x8D0) = lbl_8029DED0;
                if (slot == *(u8 *) (c + (c[0xE] * 0xA0) + 0x90)) {
                    *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                    *(f32 *) (sub + 0x954) = lbl_8029DED0;
                } else {
                    *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                    *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                }
            } else {
                MaybePlayUISound(0x17C);
            }
        } else {
            if (mask & PAD_BUTTON_LEFT) {
                if (sub[0xD] != 0) {
                    u8 *e0 = sub + (sub[0xD] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x70C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    sub[0xD] -= 1;
                    e0 = sub + (sub[0xD] * 0x50);
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEFC + (f32) (sub[0xD] * 0x43);
                    if (sub[0xD] == *(u8 *) (c + (c[0xE] * 0xA0) + 0x90)) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
            if (mask & PAD_BUTTON_RIGHT) {
                u8 curIdx = sub[0xD];
                if ((curIdx < 2U) && (player[curIdx + 0x79] != 0)) {
                    u8 *e0 = sub + (sub[0xD] * 0x50);

                    MaybePlayUISound(0x184);
                    *(f32 *) (e0 + 0x70C) = lbl_8029DEEC;
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    sub[0xD] += 1;
                    e0 = sub + (sub[0xD] * 0x50);
                    *(f32 *) (e0 + 0x710) = lbl_8029DE9C;
                    *(f32 *) (sub + 0x7DC) = lbl_8029DEFC + (f32) (sub[0xD] * 0x43);
                    if (sub[0xD] == *(u8 *) (c + (c[0xE] * 0xA0) + 0x90)) {
                        *(f32 *) (sub + 0x950) = lbl_8029DEEC;
                        *(f32 *) (sub + 0x954) = lbl_8029DED0;
                    } else {
                        *(f32 *) (sub + 0x950) = lbl_8029DEB4;
                        *(f32 *) (sub + 0x954) = lbl_8029DE9C;
                    }
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }
        return -1;
    }
    return -1;
}
