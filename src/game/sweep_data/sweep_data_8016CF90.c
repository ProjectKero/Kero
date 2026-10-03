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

/* Accessor search done: real callers found (disasm) - BindTextTexture,
 * DrawQuadOffsetXY, fn_800A4FA8 (DrawQuadAtCorners), ResetRenderState,
 * SetTextRenderState - same text/window render family as this file's
 * lbl_8016C9B0 above, but no confirmed fixed-offset field pattern recovered
 * for this specific object. Left opaque. */
u8 lbl_8016CF90[0x5C] = {
    0x00,0x01,0x02,0x03,0x03,0x04,0x04,0x05,0x05,0x06,0x06,0x07,0x07,0x08,0x08,0x09,
    0x09,0x0A,0x00,0x00,0x01,0x02,0x03,0x05,0x05,0x07,0x07,0x09,0x09,0x0B,0x0B,0x0D,
    0x0D,0x0F,0x0F,0x11,0x11,0x00,0x00,0x00,0x03,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
    0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x01,0x01,0x00,0x00,0x00,0x00,0xE4,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x4C,0x00,0xE4,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x4C,
    0x00,0x98,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

/* struct { u16 x, y; }[0x59]: field-level shape RECOVERED via a fresh
 * full-.text accessor search - game/GameStates.c's InitVsSetupState
 * (still asm, not yet decompiled to C, but a real symbols.txt name)
 * materializes this object's address into r4 (0x80081af8-0x80081afc), then
 * `mtctr r0` with r0 previously set to `li r0,0x59` (89 - the exact record
 * count) drives a loop that does `lhz r0,0(r4)` / `lhz r0,2(r4)` /
 * `addi r4,r4,4` per iteration (0x80081bec-0x80081c1c): a real 4-byte
 * stride, u16 pair, loop-bound-confirmed array of exactly 89 entries. Both
 * u16s are converted float via the classic 0x4330_0000-bias int-to-double
 * trick and written into a destination rect's fields - a real (x,y) grid
 * position table. The raw values confirm this reading: two back-to-back
 * 5-column x 4-row grids (x steps of 0x66=102 across 5 columns, y steps of
 * 0x2B=43 across 4 rows for the first 80; x steps of 0x3D=61 across 5
 * columns, constant y=0x80=128 for the next 20), plus one trailing entry -
 * a real VS-setup slot-position layout grid. */
struct {
    u16 x, y;
} lbl_8016CFEC[0x59] = {
    { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 },
    { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB },
    { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 },
    { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 },
    { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 },
    { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB }, { 0x00D1, 0x00FB },
    { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB }, { 0x006B, 0x0126 },
    { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 }, { 0x0203, 0x0126 },
    { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 }, { 0x00D1, 0x00D0 },
    { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 }, { 0x006B, 0x00FB },
    { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB }, { 0x0203, 0x00FB },
    { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 }, { 0x019D, 0x0126 },
    { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 }, { 0x006B, 0x00D0 },
    { 0x00D1, 0x00D0 }, { 0x0137, 0x00D0 }, { 0x019D, 0x00D0 }, { 0x0203, 0x00D0 },
    { 0x006B, 0x00FB }, { 0x00D1, 0x00FB }, { 0x0137, 0x00FB }, { 0x019D, 0x00FB },
    { 0x0203, 0x00FB }, { 0x006B, 0x0126 }, { 0x00D1, 0x0126 }, { 0x0137, 0x0126 },
    { 0x019D, 0x0126 }, { 0x0203, 0x0126 }, { 0x006B, 0x0151 }, { 0x00D1, 0x0151 },
    { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 },
    { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 }, { 0x01AA, 0x0080 },
    { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 }, { 0x016D, 0x0080 },
    { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 }, { 0x0130, 0x0080 },
    { 0x016D, 0x0080 }, { 0x01AA, 0x0080 }, { 0x01E7, 0x0080 }, { 0x0224, 0x0080 },
    { 0x0226, 0x00FB },
};

/* TexturedRect[0x51]: disasm across DrawVsSetupWizardItemTrackPanel (0x8007E94C-0x8007F544)
 * confirms a real 0x10-byte-stride table (12 distinct offsets observed:
 * 0x60,0x70,...0xE0, 0x200, 0x260, 0x270), each entry passed directly to
 * DrawQuadAtCorners (fn_800A4FA8/0x800A4FA8) as its `uvRect` arg - the
 * u0/v0/u1/v1 fields are read, x0/y0/x1/y1 overwritten by the 4 explicit
 * corner args on every call.
 */
TexturedRect lbl_8016D150[0x51] = {
    { 0, 0, 128, 64, 11904, 4096, 13952, 5120 },
    { 0, 0, 320, 56, 2432, 1280, 7552, 2176 },
    { 0, 0, 184, 48, 8192, 2944, 11136, 3712 },
    { 0, 0, 216, 48, 8192, 3712, 11648, 4480 },
    { 0, 0, 176, 48, 2432, 2944, 5248, 3712 },
    { 0, 0, 208, 48, 2432, 3712, 5760, 4480 },
    { 0, 0, 16, 16, 8704, 1664, 8960, 1920 },
    { 0, 0, 16, 32, 8704, 1152, 8960, 1664 },
    { 0, 0, 32, 32, 8960, 1152, 9472, 1664 },
    { 0, 0, 32, 16, 8960, 1664, 9472, 1920 },
    { 0, 0, 32, 32, 8960, 1920, 9472, 2432 },
    { 0, 0, 16, 32, 8704, 1920, 8960, 2432 },
    { 0, 0, 32, 32, 8192, 1920, 8704, 2432 },
    { 0, 0, 32, 16, 8192, 1664, 8704, 1920 },
    { 0, 0, 32, 32, 8192, 1152, 8704, 1664 },
    { 0, 0, 176, 48, 9472, 1152, 12288, 1920 },
    { 0, 0, 208, 48, 9472, 1920, 12800, 2688 },
    { 0, 0, 200, 48, 2432, 2176, 5632, 2944 },
    { 0, 0, 112, 32, 2432, 4480, 4224, 4992 },
    { 0, 0, 112, 32, 4224, 4480, 6016, 4992 },
    { 0, 0, 112, 32, 2432, 4992, 4224, 5504 },
    { 0, 0, 112, 32, 4224, 4992, 6016, 5504 },
    { 0, 0, 40, 48, 5632, 2176, 6272, 2944 },
    { 0, 0, 40, 48, 6272, 2176, 6912, 2944 },
    { 0, 0, 40, 48, 6912, 2176, 7552, 2944 },
    { 0, 0, 40, 48, 7552, 2176, 8192, 2944 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 88, 72, 8192, 0, 9600, 1152 },
    { 0, 0, 88, 72, 9600, 0, 11008, 1152 },
    { 0, 0, 88, 72, 11008, 0, 12416, 1152 },
    { 0, 0, 88, 72, 12416, 0, 13824, 1152 },
    { 0, 0, 88, 72, 13824, 0, 15232, 1152 },
    { 0, 0, 400, 40, 0, 0, 6400, 640 },
    { 0, 0, 56, 40, 6400, 0, 7296, 640 },
    { 0, 0, 56, 40, 7296, 0, 8192, 640 },
    { 0, 0, 56, 40, 6016, 4992, 6912, 5632 },
    { 0, 0, 56, 40, 6912, 4992, 7808, 5632 },
    { 0, 0, 96, 80, 12416, 2688, 13952, 3968 },
    { 0, 0, 40, 24, 7552, 640, 8192, 1024 },
    { 0, 0, 40, 24, 7552, 1024, 8192, 1408 },
    { 0, 0, 472, 40, 0, 640, 7552, 1280 },
    { 0, 0, 152, 272, 13952, 1152, 16384, 5504 },
    { 0, 0, 152, 272, 0, 1280, 2432, 5632 },
    { 0, 0, 64, 64, 6016, 2944, 7040, 3968 },
    { 0, 0, 64, 64, 7040, 2944, 8064, 3968 },
    { 0, 0, 64, 64, 6016, 3968, 7040, 4992 },
    { 0, 0, 64, 64, 7040, 3968, 8064, 4992 },
    { 0, 0, 80, 64, 11136, 2688, 12416, 3712 },
    { 0, 0, 304, 32, 9344, 7040, 14208, 7552 },
    { 0, 0, 384, 88, 9344, 5632, 15488, 7040 },
    { 0, 0, 584, 248, 0, 5632, 9344, 9600 },
    { 0, 0, 584, 64, 0, 8960, 9344, 9984 },
    { 0, 0, 200, 32, 9344, 7552, 12544, 8064 },
    { 0, 0, 12, 20, 9344, 8192, 9536, 8512 },
    { 0, 0, 12, 20, 9600, 8192, 9792, 8512 },
    { 0, 0, 12, 20, 9856, 8192, 10048, 8512 },
    { 0, 0, 12, 20, 10112, 8192, 10304, 8512 },
    { 0, 0, 12, 20, 10368, 8192, 10560, 8512 },
    { 0, 0, 12, 20, 10624, 8192, 10816, 8512 },
    { 0, 0, 12, 20, 10880, 8192, 11072, 8512 },
    { 0, 0, 12, 20, 11136, 8192, 11328, 8512 },
    { 0, 0, 12, 20, 11392, 8192, 11584, 8512 },
    { 0, 0, 12, 20, 11648, 8192, 11840, 8512 },
    { 0, 0, 160, 160, 0, 0, 2560, 2560 },
    { 0, 0, 160, 160, 2560, 0, 5120, 2560 },
    { 0, 0, 160, 160, 5120, 0, 7680, 2560 },
    { 0, 0, 160, 160, 7680, 0, 10240, 2560 },
    { 0, 0, 160, 160, 10240, 0, 12800, 2560 },
    { 0, 0, 160, 160, 12800, 0, 15360, 2560 },
    { 0, 0, 160, 160, 0, 2560, 2560, 5120 },
    { 0, 0, 160, 160, 2560, 2560, 5120, 5120 },
    { 0, 0, 160, 160, 5120, 2560, 7680, 5120 },
    { 0, 0, 160, 160, 7680, 2560, 10240, 5120 },
    { 0, 0, 160, 160, 10240, 2560, 12800, 5120 },
    { 0, 0, 160, 160, 12800, 2560, 15360, 5120 },
    { 0, 0, 160, 160, 0, 5120, 2560, 7680 },
    { 0, 0, 160, 160, 2560, 5120, 5120, 7680 },
    { 0, 0, 160, 160, 5120, 5120, 7680, 7680 },
    { 0, 0, 160, 160, 7680, 5120, 10240, 7680 },
    { 0, 0, 160, 160, 10240, 5120, 12800, 7680 },
    { 0, 0, 160, 160, 12800, 5120, 15360, 7680 },
};
