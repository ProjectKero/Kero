/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): resets a
 * cluster of 9 small adjacent statics (lbl_8029C6C3..lbl_8029C6DC, all
 * still raw fn_/lbl_ placeholders, not independently typed/owned by any
 * confirmed struct) to fixed defaults - all zero except
 * lbl_8029C6C5=1, lbl_8029C6C4=3, and lbl_8029C6C3 which takes bit 1 of
 * the caller's own `arg0`. Sole bl caller is fn_8011AFD4 (0x8011AFD4,
 * still undecompiled, itself the ONLY caller of this function) - no
 * other reference to any of these 9 globals exists anywhere else in the
 * project (checked via project-wide grep), so there's no independent
 * confirmation of what state this belongs to. Given the address range
 * (0x8011xxxx) sits inside the sound-engine region (see
 * include/game/SlotRecord.h/RampState.h neighbors), a per-voice or
 * per-channel "reset to idle" function is plausible but unconfirmed.
 * Next step if revisited: decompile fn_8011AFD4 (moderate, 0x118 bytes,
 * single caller itself too) - likely the fastest way to learn what
 * `arg0`'s bit 1 actually selects. */
void fn_8011AF9C(u32 arg0) {
    extern s8 lbl_8029C6C3;
    
    extern s8 lbl_8029C6C4;
    
    extern s8 lbl_8029C6C5;
    
    extern s32 lbl_8029C6C8;
    
    extern s32 lbl_8029C6CC;
    
    extern s32 lbl_8029C6D0;
    
    extern s32 lbl_8029C6D4;
    
    extern s32 lbl_8029C6D8;
    
    extern s8 lbl_8029C6DC;

    lbl_8029C6D8 = 0;

    lbl_8029C6D4 = 0;

    lbl_8029C6D0 = 0;

    lbl_8029C6CC = 0;

    lbl_8029C6C8 = 0;

    lbl_8029C6C5 = 1;

    lbl_8029C6C4 = 3;

    lbl_8029C6DC = 0;

    lbl_8029C6C3 = (arg0 >> 1U) & 1;

}

