#ifndef GAME_VSSETUPSTATERODATA_H
#define GAME_VSSETUPSTATERODATA_H

#include "game/Color4f.h"

/* The VS-setup wizard's .rodata constant block (kVsSetupStateRodata, defined in
 * game/sweep_data/sweep_data_80143640.c). Retail addresses the whole block
 * off one base register, so it's one object here rather than separate
 * symbols. The 3 texts are Shift-JIS, each NUL-padded to a 4-byte
 * boundary, and copied into the wizard's text panels by fn_80063B10. */
typedef struct VsSetupStateRodata {
    u8 pad0[0xC];            /* +0x00 - all zero, no confirmed reader */
    Color4f fadeColorStart;  /* +0x0C - opaque black */
    Color4f fadeColorEnd;    /* +0x1C - transparent black */
    char totalScoreModeText[0x70]; /* +0x2C - "４ホールの　トータルスコアが　いちばん／たかかった　プレーヤーが　かちます。／（１～４プレーヤーで　あそべます）" */
    char holeMatchModeText[0x70];  /* +0x9C - "ホールごとのスコアで　かちまけをきめていき／かったホールが　おおいプレーヤーがかちます。／（２プレーヤーよう）" */
    char noHumanPlayerText[0x64];  /* +0x10C - "ＣＯＭキャラクターだけでは　あそべません。／プレーヤ－を　ひとりいじょう　わりあてて／ください。" */
} VsSetupStateRodata;

extern VsSetupStateRodata kVsSetupStateRodata;

#endif
