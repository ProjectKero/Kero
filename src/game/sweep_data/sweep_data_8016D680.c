/* The part of the 0x8016A5F8-0x8016F3C0 .data span from the THP volume table
   on; see sweep_data_8016A5F8.c for how these objects were recovered. */

#include "game/CornerShot.h"
#include "game/DrawItemListSetup.h"
#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/LanguageStringTables.h"
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/SaveSlotSelectDraw.h"
#include "game/ShopMenuGrid.h"
#include "game/UpdateSuddenDeathThrowResult.h"
#include "game/TryClaimFlaggedSlot.h"
#include "game/TryClaimFlaggedSlot2.h"
#include "game/TickActorCode1CParts.h"
#include "game/TickActorCode20.h"
#include "game/sweep_data/TickGadget.h"
#include "game/TickActorCode22.h"
#include "game/sweep_data/DrawOffsetQuadWithScroll.h"
#include "game/DrawWindowFrame.h"
#include "game/sweep_data/fn_8006C4F0.h"
#include "game/sweep_data/DrawSplitFrame.h"
#include "game/sweep_data/fn_8006C68C.h"
#include "game/sweep_data/DrawWideFrame.h"
#include "game/sweep_data/DrawFrameWithIconUnlessOne.h"
#include "game/sweep_data/DrawFrameWithIconWhenSet.h"
#include "game/sweep_data/DrawSmallFrame.h"
#include "game/sweep_data/fn_8006CA88.h"
#include "game/sweep_data/fn_8006CAF4.h"
#include "game/ResultsPhases.h"
#include "game/sweep_data/fn_80071020.h"
#include "game/RunGashaponFrames.h"
#include "game/TickActorCode2E.h"
#include "game/TickActorCode28.h"
#include "game/TickLandingBonusBalloon.h"
#include "game/JpTitlePhases.h"
#include "game/ParticleEffectPresets.h"
#include "game/TickActorCode39.h"
#include "game/TickActorCode3B.h"
#include "game/TickActorCode3A.h"
#include "game/UpdateStrokePlayTransitionPhase.h"
#include "game/UpdateStrokePlayCameraPhase.h"
#include "game/UpdateStrokePlayDialogPhase.h"
#include "game/AdvanceStrokePlayTurn.h"
#include "game/DispatchStrokePlayAimReaction.h"
#include "game/UpdateStrokePlayPowerPhase.h"
#include "game/SetupStrokePlayTurnState.h"
#include "game/AutoAdvanceStrokePlayThrowResult.h"
#include "game/sweep_data/fn_80094BFC.h"
#include "game/TickScorecardState.h"
#include "game/sweep_80060BAC.h"
#include "game/sweep_data/sweep_data_80143640.h"

#pragma force_active on

extern char kSkitterFrogNameJp[];
extern char kSkitterFrogBioJp[];
extern char kSebastianFrogNameJp[];
extern char kSebastianFrogBioJp[];
extern char kSluggerFrogNameJp[];
extern char kSluggerFrogBioJp[];
extern char kPouncerFrogNameJp[];
extern char kPouncerFrogBioJp[];
extern char kDipsyFrogNameJp[];
extern char kDipsyFrogBioJp[];
extern char kLilLunkFrogNameJp[];
extern char kLilLunkFrogBioJp[];
extern char kBinkyFrogNameJp[];
extern char kBinkyFrogBioJp[];
extern char kWadsworthFrogNameJp[];
extern char kWadsworthFrogBioJp[];
extern char kShakeyFrogNameJp[];
extern char kShakeyFrogBioJp[];
extern char kAtomFrogNameJp[];
extern char kAtomFrogBioJp[];
extern char kFlippyFrogNameJp[];
extern char kFlippyFrogBioJp[];
extern char kFlyGuyFrogNameJp[];
extern char kFlyGuyFrogBioJp[];
extern char kScrappyFrogNameJp[];
extern char kScrappyFrogBioJp[];
extern char kKingCroakyFrogNameJp[];
extern char kKingCroakyFrogBioJp[];
extern char kPigStyFrogNameJp[];
extern char kPigStyFrogBioJp[];
extern char kScooterBcNameJp[];
extern char kScooterBcTaglineJp[];
extern char kScooterBcDescJp[];
extern char kPicwickBcNameJp[];
extern char kPicwickBcTaglineJp[];
extern char kPicwickBcDescJp[];
extern char kPanPan1BcNameJp[];
extern char kPanPan1BcTaglineJp[];
extern char kPanPan1BcDescJp[];
extern char kPanPan2BcNameJp[];
extern char kPanPan2BcTaglineJp[];
extern char kPanPan2BcDescJp[];
extern char kPrincessTippi1BcNameJp[];
extern char kPrincessTippi1BcTaglineJp[];
extern char kPrincessTippi1BcDescJp[];
extern char kPrincessTippi2BcNameJp[];
extern char kPrincessTippi2BcTaglineJp[];
extern char kPrincessTippi2BcDescJp[];
extern char kKosmo1BcNameJp[];
extern char kKosmo1BcTaglineJp[];
extern char kKosmo1BcDescJp[];
extern char kKosmo2BcNameJp[];
extern char kKosmo2BcTaglineJp[];
extern char kKosmo2BcDescJp[];
extern char kSirWaddlelot1BcNameJp[];
extern char kSirWaddlelot1BcTaglineJp[];
extern char kSirWaddlelot1BcDescJp[];
extern char kSirWaddlelot2BcNameJp[];
extern char kSirWaddlelot2BcTaglineJp[];
extern char kSirWaddlelot2BcDescJp[];
extern char kSparkyWhoosh1BcNameJp[];
extern char kSparkyWhoosh1BcTaglineJp[];
extern char kSparkyWhoosh1BcDescJp[];
extern char kSparkyWhoosh2BcNameJp[];
extern char kSparkyWhoosh2BcTaglineJp[];
extern char kSparkyWhoosh2BcDescJp[];
extern char kLunk1BcNameJp[];
extern char kLunk1BcTaglineJp[];
extern char kLunk1BcDescJp[];
extern char kLunk2BcNameJp[];
extern char kLunk2BcTaglineJp[];
extern char kLunk2BcDescJp[];
extern char kPappyBcNameJp[];
extern char kPappyBcTaglineJp[];
extern char kPappyBcDescJp[];
extern char kPepePappyPapooBcNameJp[];
extern char kPepePappyPapooBcTaglineJp[];
extern char kPepePappyPapooBcDescJp[];
extern char kGumbahGooBcNameJp[];
extern char kGumbahGooBcTaglineJp[];
extern char kGumbahGooBcDescJp[];
extern char kBubbleBcNameJp[];
extern char kBubbleBcTaglineJp[];
extern char kBubbleBcDescJp[];
extern char kFlyBcNameJp[];
extern char kFlyBcTaglineJp[];
extern char kFlyBcDescJp[];
extern char kSpiderWebBcNameJp[];
extern char kSpiderWebBcTaglineJp[];
extern char kSpiderWebBcDescJp[];
extern char kSnakeBcNameJp[];
extern char kSnakeBcTaglineJp[];
extern char kSnakeBcDescJp[];
extern char kDinoBirdBcNameJp[];
extern char kDinoBirdBcTaglineJp[];
extern char kDinoBirdBcDescJp[];
extern char kFrogLauncherBcNameJp[];
extern char kFrogLauncherBcTaglineJp[];
extern char kFrogLauncherBcDescJp[];
extern char kSalamanderBcNameJp[];
extern char kSalamanderBcTaglineJp[];
extern char kSalamanderBcDescJp[];
extern char kBlizzardMonsterBcNameJp[];
extern char kBlizzardMonsterBcTaglineJp[];
extern char kBlizzardMonsterBcDescJp[];
extern char kTinyTeesBcNameJp[];
extern char kTinyTeesBcTaglineJp[];
extern char kTinyTeesBcDescJp[];
extern char kChompBcNameJp[];
extern char kChompBcTaglineJp[];
extern char kChompBcDescJp[];
extern char kBlackHoleBcNameJp[];
extern char kBlackHoleBcTaglineJp[];
extern char kBlackHoleBcDescJp[];
extern char kWoollyBcNameJp[];
extern char kWoollyBcTaglineJp[];
extern char kWoollyBcDescJp[];
extern char kSlimiesBcNameJp[];
extern char kSlimiesBcTaglineJp[];
extern char kSlimiesBcDescJp[];
extern char kDropsieBcNameJp[];
extern char kDropsieBcTaglineJp[];
extern char kDropsieBcDescJp[];
extern char kBubbleGhostBcNameJp[];
extern char kBubbleGhostBcTaglineJp[];
extern char kBubbleGhostBcDescJp[];
extern char kSmushyBcNameJp[];
extern char kSmushyBcTaglineJp[];
extern char kSmushyBcDescJp[];
extern char kUFOBcNameJp[];
extern char kUFOBcTaglineJp[];
extern char kUFOBcDescJp[];
extern char kBubbleTowerBcNameJp[];
extern char kBubbleTowerBcTaglineJp[];
extern char kBubbleTowerBcDescJp[];
extern char kCloudBcNameJp[];
extern char kCloudBcTaglineJp[];
extern char kCloudBcDescJp[];
extern char kFrozoBcNameJp[];
extern char kFrozoBcTaglineJp[];
extern char kFrozoBcDescJp[];
extern char kFlyingWhaleBcNameJp[];
extern char kFlyingWhaleBcTaglineJp[];
extern char kFlyingWhaleBcDescJp[];
extern char kBombBcNameJp[];
extern char kBombBcTaglineJp[];
extern char kBombBcDescJp[];
extern char kClodBcNameJp[];
extern char kClodBcTaglineJp[];
extern char kClodBcDescJp[];
extern char kSluggyBcNameJp[];
extern char kSluggyBcTaglineJp[];
extern char kSluggyBcDescJp[];
extern char kKingBcNameJp[];
extern char kKingBcTaglineJp[];
extern char kKingBcDescJp[];
extern char kChamberlainsBcNameJp[];
extern char kChamberlainsBcTaglineJp[];
extern char kChamberlainsBcDescJp[];
extern char kCaptainOinkaBcNameJp[];
extern char kCaptainOinkaBcTaglineJp[];
extern char kCaptainOinkaBcDescJp[];
extern char kSnorkBcNameJp[];
extern char kSnorkBcTaglineJp[];
extern char kSnorkBcDescJp[];
extern char kSkitter2BcNameJp[];
extern char kSkitter2BcTaglineJp[];
extern char kSkitter2BcDescJp[];
extern char kBlasterIIBcNameJp[];
extern char kBlasterIIBcTaglineJp[];
extern char kBlasterIIBcDescJp[];
extern char kVendOMaticBcNameJp[];
extern char kVendOMaticBcTaglineJp[];
extern char kVendOMaticBcDescJp[];
extern char kFUVBcNameJp[];
extern char kFUVBcTaglineJp[];
extern char kFUVBcDescJp[];
extern char kTheFrolfCupBcNameJp[];
extern char kTheFrolfCupBcTaglineJp[];
extern char kTheFrolfCupBcDescJp[];
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/UpdateVsSetupWizard.h"
#include "game/SetupStrokePlayAimTurnState.h"
#include "game/AttractMode.h"

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
} g_jpTitlePhaseHandlers = {
    (void*)((u8*)UpdateJpTitleMenuPhase),
    (void*)((u8*)UpdateJpTitleFadeToHubPhase),
    (void*)((u8*)UpdateJpTitleMoviePhase),
    (void*)((u8*)UpdateJpTitleMoviePhase),
    (void*)((u8*)UpdateJpTitleFadeToVsSetupPhase),
    (void*)((u8*)UpdateJpTitleOptionsPhase)
};

struct {
    void* p1;
    void* p2;
    void* p3;
} g_jpTitleMenuTexts = {
    (void*)((u8*)lbl_8014A8D0),
    (void*)((u8*)lbl_8014A908),
    (void*)((u8*)lbl_8014A944)
};

/* TexturedRect[0xB]: disasm at 0x80081E2C-0x80082034 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x80,0xA0) and passes each entry to
 * DrawQuad / game/DrawTiledScrollBackground.c's DrawTiledScrollBackground
 * (both take a TexturedRect* as their first arg).
 */
TexturedRect g_jpTitleMenuRects[0xb] = {
    { 0, 0, 128, 64, 11008, 512, 15104, 4608 },
    { 168, 73, 472, 129, 0, 0, 9728, 3584 },
    { 192, 161, 448, 209, 0, 3584, 8192, 6656 },
    { 240, 216, 400, 256, 0, 9728, 5120, 12288 },
    { 238, 265, 406, 313, 5120, 9728, 10496, 12800 },
    { 192, 161, 448, 209, 0, 6656, 8192, 9728 },
    { 240, 216, 400, 256, 0, 12288, 5120, 14848 },
    { 238, 265, 406, 313, 5120, 12800, 10496, 15872 },
    { 96, 336, 128, 416, 8192, 3584, 9216, 8704 },
    { 128, 336, 144, 416, 9216, 3584, 9728, 8704 },
    { 512, 336, 544, 416, 9728, 3584, 10752, 8704 },
};

/* TexturedRect[0x17] + a trailing 4-byte field: disasm at 0x80082040-
 * 0x8008212C directly confirms entries 0 and 1 (offset 0, 0x10) passed to
 * DrawTiledScrollBackground/DrawQuad, then a loop starting at entry
 * index+2 (base offset 0x20, stride 0x10) - matching the same TexturedRect
 * convention as this file's many sibling atlas tables. Object size (0x174)
 * is exactly 0x17 TexturedRect entries (0x170 bytes) plus 4 leftover
 * trailing bytes with no confirmed accessor found - left opaque. */
struct {
    TexturedRect entries[0x17];
    u8 trailer[4]; /* accessor search done, no confirmed reader found */
} g_jpTitleOptionsRects = {
    {
        { 0, 0, 112, 56, 8192, 9898, 15360, 12288 },
        { 208, 65, 432, 129, 0, 0, 14336, 2730 },
        { 84, 166, 204, 206, 0, 6144, 7680, 7850 },
        { 103, 208, 183, 248, 8192, 7850, 13312, 9557 },
        { 84, 250, 204, 290, 7680, 6144, 15360, 7850 },
        { 288, 166, 408, 206, 0, 2730, 7680, 4437 },
        { 288, 166, 408, 206, 7680, 2730, 15360, 4437 },
        { 438, 166, 558, 206, 0, 4437, 7680, 6144 },
        { 438, 166, 558, 206, 7680, 4437, 15360, 6144 },
        { 315, 208, 379, 248, 0, 9557, 4096, 11264 },
        { 315, 208, 379, 248, 0, 7850, 4096, 9557 },
        { 467, 208, 531, 248, 4096, 9557, 8192, 11264 },
        { 467, 208, 531, 248, 4096, 7850, 8192, 9557 },
        { 315, 250, 379, 290, 0, 9557, 4096, 11264 },
        { 315, 250, 379, 290, 0, 7850, 4096, 9557 },
        { 467, 250, 531, 290, 4096, 9557, 8192, 11264 },
        { 467, 250, 531, 290, 4096, 7850, 8192, 9557 },
        { 96, 313, 128, 393, 8192, 12629, 10240, 16042 },
        { 128, 313, 144, 393, 10240, 12629, 11264, 16042 },
        { 512, 313, 544, 393, 11264, 12629, 13312, 16042 },
        { 40, 160, 88, 216, 13312, 12629, 16384, 15018 },
        { 0, 0, 128, 40, 0, 12970, 8192, 14677 },
        { 255, 398, 383, 438, 0, 11264, 8192, 12970 },
    },
    { 0x00, 0x00, 0x00, 0x00 },
};

CornerShot g_cornerShot = {
    0,
    { 0, 0, 0 },
    8.0f,
    6.0f,
    { 0.0f, 0.0f, 0.0f },
};

/* TexturedRect[4]: disasm at 0x80084CA4-0x80084CF4 loads this table with a
 * clean 0x10-byte stride (0,0x10,0x20,0x30) and passes each entry to
 * DrawColoredQuad/DrawQuad.
 */
TexturedRect lbl_8016D8E0[0x4] = {
    { 424, 43, 624, 107, 0, 0, 12800, 8192 },
    { 424, 43, 624, 107, 0, 8192, 12800, 16384 },
    { 499, 27, 547, 51, 12800, 0, 15872, 3072 },
    { 499, 107, 547, 131, 12800, 3072, 15872, 6144 },
};

/* TexturedRect: disasm at 0x80084D50-0x80084D5C passes this object directly
 * (no stride) to DrawQuad as its rect arg; size is exactly one
 * TexturedRect (0x10 bytes).
 */
TexturedRect lbl_8016D920 = { 81, 59, 177, 91, 0, 12288, 12288, 16384 };

/* FloatUvRect[5]: real ARRAY SHAPE recovered via
 * a fresh full-.text accessor search at the CALLER, fn_80088198 (two sites,
 * 0x80088198+0x11C and +0x134): `mulli r4,r0,0x18` (24-byte stride,
 * confirmed - not guessed) computes `base + index*0x18` before calling the
 * landed DrawFloatUvRectQuad(record, depth); 0x78/0x18 = 5 records
 * exactly. The first 16 bytes of each record read as 4 consistent f32
 * screen-space corners (records 1-4 share IDENTICAL values, only record 0
 * differs); the trailing 8 bytes are the 4 s16 texture-UV corners
 * DrawFloatUvRectQuad feeds GXTexCoord2s16 (they read as implausible
 * denormal floats as f32 - consistent with s16 halfwords, values 0x1800-0x4000.
 * Same 0x18 shape as the caller's own extern (game/fn_80088198.c). */
FloatUvRect lbl_8016D930[5] = {
    { -0.5f, 1.0f, 0.5f, 0.0f, { 0x2200, 0x0000, 0x3200, 0x4000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x0000, 0x3800, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x0000, 0x3E00, 0x1800 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3200, 0x1800, 0x3800, 0x3000 } },
    { -0.03125f, 0.71875f, 0.34375f, 0.34375f, { 0x3800, 0x1800, 0x3E00, 0x3000 } },
};

/* Real per-entry field meaning, confirmed via direct disasm at 0x80088300-
 * 0x80088368 (the only accessor, indexed `base + index*0xC` with index
 * scaled by `mulli r31, r4, 0xc` - confirming the 0xC-byte stride): entry
 * `tickFn` (old `ptr1`, offset 4) and `userData` (old `data2`, offset 8,
 * loaded as a single 4-byte word not 4 raw bytes) are passed as-is to
 * game/AllocTask.c's real `AllocTask(count, initVec, tick, userData,
 * stride)` (include/game/AllocTask.h) as its `tick`/`userData` args (with
 * `stride` hardcoded to 0x70 at the call site, not read from this table);
 * entry `initCallback` (old `ptr0`, offset 0) is then called via a raw
 * `bctrl` on the just-returned task pointer (still resident in r3, never
 * explicitly reloaded) if non-NULL - a real "run once right after alloc"
 * task-init hook, real signature unconfirmed (never called with any
 * argument beyond the implicit task pointer already in r3). `userData` is
 * 0 in all 10 current entries. */
struct {
    struct {
        void (*initCallback)(void *task);
        s32 (*tickFn)(void *, f32);
        s32 userData;
    } entries[10];
} lbl_8016D9A8 = {
    {
        { (void (*)(void *))((u8*)ConfigureRandomHeadingEffectB), (s32 (*)(void *, f32))((u8*)TickRandomHeadingPresetB), 0 },
        { (void (*)(void *))((u8*)ConfigureRandomHeadingEffect), (s32 (*)(void *, f32))((u8*)TickRandomHeadingPreset), 0 },
        { (void (*)(void *))((u8*)ConfigureInwardHalfScatterEffect), (s32 (*)(void *, f32))((u8*)TickInwardHalfScatterPreset), 0 },
        { (void (*)(void *))((u8*)ConfigureOutwardScatterEffect), (s32 (*)(void *, f32))((u8*)TickOutwardScatterPreset), 0 },
        { (void (*)(void *))((u8*)ConfigureInwardScatterEffect), (s32 (*)(void *, f32))((u8*)TickInwardScatterPreset), 0 },
        { (void (*)(void *))((u8*)ConfigurePlayerChaseEffect), (s32 (*)(void *, f32))((u8*)TickPlayerChasePreset), 0 },
        { (void (*)(void *))((u8*)ConfigureScatterEffect128Copy), (s32 (*)(void *, f32))((u8*)TickScatterPresetCopy), 0 },
        { (void (*)(void *))((u8*)ConfigureScatterEffect128), (s32 (*)(void *, f32))((u8*)TickScatterPreset), 0 },
        { (void (*)(void *))((u8*)ConfigureScatterEffect32Copy), (s32 (*)(void *, f32))((u8*)TickScatterPresetCopy), 0 },
        { (void (*)(void *))((u8*)ConfigureScatterEffect32), (s32 (*)(void *, f32))((u8*)TickScatterPreset), 0 },
    },
};
