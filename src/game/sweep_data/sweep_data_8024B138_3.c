#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/AllocActor.h"
#include "game/LanguageStringTables.h"
#include "game/DrawAlternatingQuadStream.h"
#include "game/DrawAlternatingTriStream.h"
#include "game/DrawAscendingQuadStream.h"
#include "game/DrawAscendingTriStream.h"
#include "game/DrawDescendingQuadStream.h"
#include "game/DrawDoubledQuadStream.h"
#include "game/DrawDoubledTriStream.h"
#include "game/DrawQuadrupledQuadStream.h"
#include "game/DrawQuadrupledQuadStream2.h"
#include "game/DrawQuadrupledTriStream.h"
#include "game/DrawQuadrupledTriStream2.h"
#include "game/DrawQuintupledQuadStream.h"
#include "game/DrawQuintupledQuadStream2.h"
#include "game/DrawQuintupledTriStream.h"
#include "game/DrawQuintupledTriStream2.h"
#include "game/DrawSextupledQuadStream.h"
#include "game/DrawSextupledTriStream.h"
#include "game/DrawSparseQuadStream.h"
#include "game/DrawSparseTriStream.h"
#include "game/DrawTripledQuadStream.h"
#include "game/DrawTripledSmallQuadStream.h"
#include "game/DrawTripledSmallQuadStream2.h"
#include "game/DrawTripledTriStream.h"
#include "game/DrawUnrolledDescendingTriStream.h"
#include "game/DrawUnrolledDoubledQuadStream.h"
#include "game/DrawUnrolledDoubledTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream2.h"
#include "game/ReturnThirdArg.h"
#include "game/ReturnThirdArg10.h"
#include "game/ReturnThirdArg11.h"
#include "game/ReturnThirdArg12.h"
#include "game/ReturnThirdArg13.h"
#include "game/ReturnThirdArg14.h"
#include "game/ReturnThirdArg15.h"
#include "game/ReturnThirdArg16.h"
#include "game/ReturnThirdArg17.h"
#include "game/ReturnThirdArg18.h"
#include "game/ReturnThirdArg19.h"
#include "game/ReturnThirdArg2.h"
#include "game/ReturnThirdArg20.h"
#include "game/ReturnThirdArg21.h"
#include "game/ReturnThirdArg22.h"
#include "game/ReturnThirdArg23.h"
#include "game/ReturnThirdArg24.h"
#include "game/ReturnThirdArg25.h"
#include "game/ReturnThirdArg26.h"
#include "game/ReturnThirdArg27.h"
#include "game/ReturnThirdArg28.h"
#include "game/ReturnThirdArg29.h"
#include "game/ReturnThirdArg3.h"
#include "game/ReturnThirdArg30.h"
#include "game/ReturnThirdArg31.h"
#include "game/ReturnThirdArg32.h"
#include "game/ReturnThirdArg33.h"
#include "game/ReturnThirdArg34.h"
#include "game/ReturnThirdArg35.h"
#include "game/ReturnThirdArg36.h"
#include "game/ReturnThirdArg37.h"
#include "game/ReturnThirdArg38.h"
#include "game/ReturnThirdArg39.h"
#include "game/ReturnThirdArg4.h"
#include "game/ReturnThirdArg40.h"
#include "game/ReturnThirdArg5.h"
#include "game/ReturnThirdArg6.h"
#include "game/ReturnThirdArg7.h"
#include "game/ReturnThirdArg8.h"
#include "game/ReturnThirdArg9.h"
#include "game/Nop_80059F54.h"
#include "game/Nop_80083198.h"
#include "game/Nop_80083CBC.h"
#include "game/Nop_800AAB18.h"
#include "game/Nop_800AB218.h"
#include "game/WidgetRecord.h"
#include "game/Nop_800B9C20.h"
#include "game/Nop_800B9C24.h"
#include "game/Nop_800B9C28.h"
#include "game/Nop_800BE6B8.h"
#include "game/Nop_800BEB88.h"
#include "game/sweep_data/UpdateMusicStreamState.h"
#include "game/sweep_data/fn_80032EF8.h"
#include "game/sweep_data/DrawParticleLines.h"
#include "game/DrawParticleQuads.h"
#include "game/DrawParticleTaskQuads.h"
#include "game/DrawWavePool.h"
#include "game/DrawTrailPool.h"
#include "game/DrawRibbonPool.h"
#include "game/DrawNoisePool.h"
#include "game/DrawActorCode0FCurveStrip.h"
#include "game/UpdateSceneViewPathFollow.h"
#include "game/sweep_data/DrawQuadBatchNode.h"
#include "game/sweep_data/DrawSpriteNode.h"
#include "game/sweep_data/DrawFadingParticleItem.h"
#include "game/DrawParticleGlintQuads.h"
#include "game/DrawParticleColorQuads.h"
#include "game/DrawParticleSpinQuads.h"
#include "game/DrawParticleFacingQuads.h"
#include "game/DrawParticleFlipbookQuads.h"
#include "game/DrawJitteredShapePrimitive.h"
#include "game/DrawShimmerShapePrimitive.h"
#include "game/DrawShapePrimitiveListed.h"
#include "game/fn_8005FBEC.h"
#include "game/DrawBillboardNumber.h"
#include "game/sweep_data/fn_80062008.h"
#include "game/DrawGlowRings.h"
#include "game/sweep_data/DrawActorCode33.h"
#include "game/sweep_data/fn_800786C8.h"
#include "game/DrawBalloonString.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/UpdateSceneViewDuel.h"
#include "game/UpdateSceneViewBlendOrbit.h"
#include "game/UpdateSceneViewShake.h"
#include "game/DrawParticleBillboards.h"
#include "game/fn_800AA430.h"
#include "game/fn_800AA480.h"
#include "game/fn_800AA4D4.h"
#include "game/fn_800AA528.h"
#include "game/fn_800AA57C.h"
#include "game/fn_800AA5C4.h"
#include "game/fn_800AA610.h"
#include "game/fn_800AA65C.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawParticleBlades.h"
#include "game/DrawParticleChannelQuads.h"
#include "game/CardWorkerThread.h"
#include "game/PoolNodeReleaseHook.h"
#include "game/DrawWidgetGlyphGrid.h"
#include "game/AdvanceMessageTypewriter.h"
#include "game/UpdateSceneViewLookAtTarget.h"
#include "game/UpdateSceneViewSideOrbit.h"
#include "game/UpdateSceneViewFacingUp.h"
#include "game/sweep_data/UpdateFollowSceneViewCamera.h"
#include "game/UpdateSceneViewChaseTarget.h"
#include "game/UpdateSceneViewSpringFollow.h"
#include "game/UpdateSceneViewOrbitFollow.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/StartSceneViewReactionShot.h"
#include "game/CurveKey.h"
#include "game/sweep_data/sweep_data_80143640.h"
#pragma force_active on

extern CurveKey lbl_8024A638[];
extern CurveKey lbl_8024A664[];
extern CurveKey lbl_8024A714[];
extern CurveKey lbl_8024A874[];
extern CurveKey lbl_8024A7C4[];
extern CurveKey lbl_8024A924[];
extern CurveKey lbl_8024A950[];
extern CurveKey lbl_8024AA00[];
extern CurveKey lbl_8024AB60[];
extern CurveKey lbl_8024AAB0[];
extern CurveKey lbl_8024AC10[];
extern CurveKey lbl_8024AC3C[];
extern CurveKey lbl_8024ACEC[];
extern CurveKey lbl_8024AE4C[];
extern CurveKey lbl_8024AD9C[];
extern CurveKey lbl_8024AEFC[];
extern CurveKey lbl_8024AF28[];
extern CurveKey lbl_8024AFD8[];
extern CurveKey lbl_8024B088[];
extern char kScooterBcNameIt[];
extern char kScooterBcTaglineIt[];
extern char kScooterBcDescIt[];
extern char kPicwickBcNameIt[];
extern char kPicwickBcTaglineIt[];
extern char kPicwickBcDescIt[];
extern char kPanPan1BcNameIt[];
extern char kPanPan1BcTaglineIt[];
extern char kPanPan1BcDescIt[];
extern char kPanPan2BcNameIt[];
extern char kPanPan2BcTaglineIt[];
extern char kPanPan2BcDescIt[];
extern char kPrincessTippi1BcNameIt[];
extern char kPrincessTippi1BcTaglineIt[];
extern char kPrincessTippi1BcDescIt[];
extern char kPrincessTippi2BcNameIt[];
extern char kPrincessTippi2BcTaglineIt[];
extern char kPrincessTippi2BcDescIt[];
extern char kKosmo1BcNameIt[];
extern char kKosmo1BcTaglineIt[];
extern char kKosmo1BcDescIt[];
extern char kKosmo2BcNameIt[];
extern char kKosmo2BcTaglineIt[];
extern char kKosmo2BcDescIt[];
extern char kSirWaddlelot1BcNameIt[];
extern char kSirWaddlelot1BcTaglineIt[];
extern char kSirWaddlelot1BcDescIt[];
extern char kSirWaddlelot2BcNameIt[];
extern char kSirWaddlelot2BcTaglineIt[];
extern char kSirWaddlelot2BcDescIt[];
extern char kSparkyWhoosh1BcNameIt[];
extern char kSparkyWhoosh1BcTaglineIt[];
extern char kSparkyWhoosh1BcDescIt[];
extern char kSparkyWhoosh2BcNameIt[];
extern char kSparkyWhoosh2BcTaglineIt[];
extern char kSparkyWhoosh2BcDescIt[];
extern char kLunk1BcNameIt[];
extern char kLunk1BcTaglineIt[];
extern char kLunk1BcDescIt[];
extern char kLunk2BcNameIt[];
extern char kLunk2BcTaglineIt[];
extern char kLunk2BcDescIt[];
extern char kPappyBcNameIt[];
extern char kPappyBcTaglineIt[];
extern char kPappyBcDescIt[];
extern char kPepePappyPapooBcNameIt[];
extern char kPepePappyPapooBcTaglineIt[];
extern char kPepePappyPapooBcDescIt[];
extern char kGumbahGooBcNameIt[];
extern char kGumbahGooBcTaglineIt[];
extern char kGumbahGooBcDescIt[];
extern char kBubbleBcNameIt[];
extern char kBubbleBcTaglineIt[];
extern char kBubbleBcDescIt[];
extern char kFlyBcNameIt[];
extern char kFlyBcTaglineIt[];
extern char kFlyBcDescIt[];
extern char kSpiderWebBcNameIt[];
extern char kSpiderWebBcTaglineIt[];
extern char kSpiderWebBcDescIt[];
extern char kSnakeBcNameIt[];
extern char kSnakeBcTaglineIt[];
extern char kSnakeBcDescIt[];
extern char kDinoBirdBcNameIt[];
extern char kDinoBirdBcTaglineIt[];
extern char kDinoBirdBcDescIt[];
extern char kFrogLauncherBcNameIt[];
extern char kFrogLauncherBcTaglineIt[];
extern char kFrogLauncherBcDescIt[];
extern char kSalamanderBcNameIt[];
extern char kSalamanderBcTaglineIt[];
extern char kSalamanderBcDescIt[];
extern char kBlizzardMonsterBcNameIt[];
extern char kBlizzardMonsterBcTaglineIt[];
extern char kBlizzardMonsterBcDescIt[];
extern char kTinyTeesBcNameIt[];
extern char kTinyTeesBcTaglineIt[];
extern char kTinyTeesBcDescIt[];
extern char kChompBcNameIt[];
extern char kChompBcTaglineIt[];
extern char kChompBcDescIt[];
extern char kBlackHoleBcNameIt[];
extern char kBlackHoleBcTaglineIt[];
extern char kBlackHoleBcDescIt[];
extern char kWoollyBcNameIt[];
extern char kWoollyBcTaglineIt[];
extern char kWoollyBcDescIt[];
extern char kSlimiesBcNameIt[];
extern char kSlimiesBcTaglineIt[];
extern char kSlimiesBcDescIt[];
extern char kDropsieBcNameIt[];
extern char kDropsieBcTaglineIt[];
extern char kDropsieBcDescIt[];
extern char kBubbleGhostBcNameIt[];
extern char kBubbleGhostBcTaglineIt[];
extern char kBubbleGhostBcDescIt[];
extern char kSmushyBcNameIt[];
extern char kSmushyBcTaglineIt[];
extern char kSmushyBcDescIt[];
extern char kUFOBcNameIt[];
extern char kUFOBcTaglineIt[];
extern char kUFOBcDescIt[];
extern char kBubbleTowerBcNameIt[];
extern char kBubbleTowerBcTaglineIt[];
extern char kBubbleTowerBcDescIt[];
extern char kCloudBcNameIt[];
extern char kCloudBcTaglineIt[];
extern char kCloudBcDescIt[];
extern char kFrozoBcNameIt[];
extern char kFrozoBcTaglineIt[];
extern char kFrozoBcDescIt[];
extern char kFlyingWhaleBcNameIt[];
extern char kFlyingWhaleBcTaglineIt[];
extern char kFlyingWhaleBcDescIt[];
extern char kBombBcNameIt[];
extern char kBombBcTaglineIt[];
extern char kBombBcDescIt[];
extern char kClodBcNameIt[];
extern char kClodBcTaglineIt[];
extern char kClodBcDescIt[];
extern char kSluggyBcNameIt[];
extern char kSluggyBcTaglineIt[];
extern char kSluggyBcDescIt[];
extern char kKingBcNameIt[];
extern char kKingBcTaglineIt[];
extern char kKingBcDescIt[];
extern char kChamberlainsBcNameIt[];
extern char kChamberlainsBcTaglineIt[];
extern char kChamberlainsBcDescIt[];
extern char kCaptainOinkaBcNameIt[];
extern char kCaptainOinkaBcTaglineIt[];
extern char kCaptainOinkaBcDescIt[];
extern char kSnorkBcNameIt[];
extern char kSnorkBcTaglineIt[];
extern char kSnorkBcDescIt[];
extern char kSkitter2BcNameIt[];
extern char kSkitter2BcTaglineIt[];
extern char kSkitter2BcDescIt[];
extern char kBlasterIIBcNameIt[];
extern char kBlasterIIBcTaglineIt[];
extern char kBlasterIIBcDescIt[];
extern char kVendOMaticBcNameIt[];
extern char kVendOMaticBcTaglineIt[];
extern char kVendOMaticBcDescIt[];
extern char kFUVBcNameIt[];
extern char kFUVBcTaglineIt[];
extern char kFUVBcDescIt[];
extern char kTheFrolfCupBcNameIt[];
extern char kTheFrolfCupBcTaglineIt[];
extern char kTheFrolfCupBcDescIt[];
extern char kScooterBcNameDe[];
extern char kScooterBcTaglineDe[];
extern char kScooterBcDescDe[];
extern char kPicwickBcNameDe[];
extern char kPicwickBcTaglineDe[];
extern char kPicwickBcDescDe[];
extern char kPanPan1BcNameDe[];
extern char kPanPan1BcTaglineDe[];
extern char kPanPan1BcDescDe[];
extern char kPanPan2BcNameDe[];
extern char kPanPan2BcTaglineDe[];
extern char kPanPan2BcDescDe[];
extern char kPrincessTippi1BcNameDe[];
extern char kPrincessTippi1BcTaglineDe[];
extern char kPrincessTippi1BcDescDe[];
extern char kPrincessTippi2BcNameDe[];
extern char kPrincessTippi2BcTaglineDe[];
extern char kPrincessTippi2BcDescDe[];
extern char kKosmo1BcNameDe[];
extern char kKosmo1BcTaglineDe[];
extern char kKosmo1BcDescDe[];
extern char kKosmo2BcNameDe[];
extern char kKosmo2BcTaglineDe[];
extern char kKosmo2BcDescDe[];
extern char kSirWaddlelot1BcNameDe[];
extern char kSirWaddlelot1BcTaglineDe[];
extern char kSirWaddlelot1BcDescDe[];
extern char kSirWaddlelot2BcNameDe[];
extern char kSirWaddlelot2BcTaglineDe[];
extern char kSirWaddlelot2BcDescDe[];
extern char kSparkyWhoosh1BcNameDe[];
extern char kSparkyWhoosh1BcTaglineDe[];
extern char kSparkyWhoosh1BcDescDe[];
extern char kSparkyWhoosh2BcNameDe[];
extern char kSparkyWhoosh2BcTaglineDe[];
extern char kSparkyWhoosh2BcDescDe[];
extern char kLunk1BcNameDe[];
extern char kLunk1BcTaglineDe[];
extern char kLunk1BcDescDe[];
extern char kLunk2BcNameDe[];
extern char kLunk2BcTaglineDe[];
extern char kLunk2BcDescDe[];
extern char kPappyBcNameDe[];
extern char kPappyBcTaglineDe[];
extern char kPappyBcDescDe[];
extern char kPepePappyPapooBcNameDe[];
extern char kPepePappyPapooBcTaglineDe[];
extern char kPepePappyPapooBcDescDe[];
extern char kGumbahGooBcNameDe[];
extern char kGumbahGooBcTaglineDe[];
extern char kGumbahGooBcDescDe[];
extern char kBubbleBcNameDe[];
extern char kBubbleBcTaglineDe[];
extern char kBubbleBcDescDe[];
extern char kFlyBcNameDe[];
extern char kFlyBcTaglineDe[];
extern char kFlyBcDescDe[];
extern char kSpiderWebBcNameDe[];
extern char kSpiderWebBcTaglineDe[];
extern char kSpiderWebBcDescDe[];
extern char kSnakeBcNameDe[];
extern char kSnakeBcTaglineDe[];
extern char kSnakeBcDescDe[];
extern char kDinoBirdBcNameDe[];
extern char kDinoBirdBcTaglineDe[];
extern char kDinoBirdBcDescDe[];
extern char kFrogLauncherBcNameDe[];
extern char kFrogLauncherBcTaglineDe[];
extern char kFrogLauncherBcDescDe[];
extern char kSalamanderBcNameDe[];
extern char kSalamanderBcTaglineDe[];
extern char kSalamanderBcDescDe[];
extern char kBlizzardMonsterBcNameDe[];
extern char kBlizzardMonsterBcTaglineDe[];
extern char kBlizzardMonsterBcDescDe[];
extern char kTinyTeesBcNameDe[];
extern char kTinyTeesBcTaglineDe[];
extern char kTinyTeesBcDescDe[];
extern char kChompBcNameDe[];
extern char kChompBcTaglineDe[];
extern char kChompBcDescDe[];
extern char kBlackHoleBcNameDe[];
extern char kBlackHoleBcTaglineDe[];
extern char kBlackHoleBcDescDe[];
extern char kWoollyBcNameDe[];
extern char kWoollyBcTaglineDe[];
extern char kWoollyBcDescDe[];
extern char kSlimiesBcNameDe[];
extern char kSlimiesBcTaglineDe[];
extern char kSlimiesBcDescDe[];
extern char kDropsieBcNameDe[];
extern char kDropsieBcTaglineDe[];
extern char kDropsieBcDescDe[];
extern char kBubbleGhostBcNameDe[];
extern char kBubbleGhostBcTaglineDe[];
extern char kBubbleGhostBcDescDe[];
extern char kSmushyBcNameDe[];
extern char kSmushyBcTaglineDe[];
extern char kSmushyBcDescDe[];
extern char kUFOBcNameDe[];
extern char kUFOBcTaglineDe[];
extern char kUFOBcDescDe[];
extern char kBubbleTowerBcNameDe[];
extern char kBubbleTowerBcTaglineDe[];
extern char kBubbleTowerBcDescDe[];
extern char kCloudBcNameDe[];
extern char kCloudBcTaglineDe[];
extern char kCloudBcDescDe[];
extern char kFrozoBcNameDe[];
extern char kFrozoBcTaglineDe[];
extern char kFrozoBcDescDe[];
extern char kFlyingWhaleBcNameDe[];
extern char kFlyingWhaleBcTaglineDe[];
extern char kFlyingWhaleBcDescDe[];
extern char kBombBcNameDe[];
extern char kBombBcTaglineDe[];
extern char kBombBcDescDe[];
extern char kClodBcNameDe[];
extern char kClodBcTaglineDe[];
extern char kClodBcDescDe[];
extern char kSluggyBcNameDe[];
extern char kSluggyBcTaglineDe[];
extern char kSluggyBcDescDe[];
extern char kKingBcNameDe[];
extern char kKingBcTaglineDe[];
extern char kKingBcDescDe[];
extern char kChamberlainsBcNameDe[];
extern char kChamberlainsBcTaglineDe[];
extern char kChamberlainsBcDescDe[];
extern char kCaptainOinkaBcNameDe[];
extern char kCaptainOinkaBcTaglineDe[];
extern char kCaptainOinkaBcDescDe[];
extern char kSnorkBcNameDe[];
extern char kSnorkBcTaglineDe[];
extern char kSnorkBcDescDe[];
extern char kSkitter2BcNameDe[];
extern char kSkitter2BcTaglineDe[];
extern char kSkitter2BcDescDe[];
extern char kBlasterIIBcNameDe[];
extern char kBlasterIIBcTaglineDe[];
extern char kBlasterIIBcDescDe[];
extern char kVendOMaticBcNameDe[];
extern char kVendOMaticBcTaglineDe[];
extern char kVendOMaticBcDescDe[];
extern char kFUVBcNameDe[];
extern char kFUVBcTaglineDe[];
extern char kFUVBcDescDe[];
extern char kTheFrolfCupBcNameDe[];
extern char kTheFrolfCupBcTaglineDe[];
extern char kTheFrolfCupBcDescDe[];
extern char kScooterBcNameEn[];
extern char kScooterBcTaglineEn[];
extern char kScooterBcDescEn[];
extern char kPicwickBcNameEn[];
extern char kPicwickBcTaglineEn[];
extern char kPicwickBcDescEn[];
extern char kPanPan1BcNameEn[];
extern char kPanPan1BcTaglineEn[];
extern char kPanPan1BcDescEn[];
extern char kPanPan2BcNameEn[];
extern char kPanPan2BcTaglineEn[];
extern char kPanPan2BcDescEn[];
extern char kPrincessTippi1BcNameEn[];
extern char kPrincessTippi1BcTaglineEn[];
extern char kPrincessTippi1BcDescEn[];
extern char kPrincessTippi2BcNameEn[];
extern char kPrincessTippi2BcTaglineEn[];
extern char kPrincessTippi2BcDescEn[];
extern char kKosmo1BcNameEn[];
extern char kKosmo1BcTaglineEn[];
extern char kKosmo1BcDescEn[];
extern char kKosmo2BcNameEn[];
extern char kKosmo2BcTaglineEn[];
extern char kKosmo2BcDescEn[];
extern char kSirWaddlelot1BcNameEn[];
extern char kSirWaddlelot1BcTaglineEn[];
extern char kSirWaddlelot1BcDescEn[];
extern char kSirWaddlelot2BcNameEn[];
extern char kSirWaddlelot2BcTaglineEn[];
extern char kSirWaddlelot2BcDescEn[];
extern char kSparkyWhoosh1BcNameEn[];
extern char kSparkyWhoosh1BcTaglineEn[];
extern char kSparkyWhoosh1BcDescEn[];
extern char kSparkyWhoosh2BcNameEn[];
extern char kSparkyWhoosh2BcTaglineEn[];
extern char kSparkyWhoosh2BcDescEn[];
extern char kLunk1BcNameEn[];
extern char kLunk1BcTaglineEn[];
extern char kLunk1BcDescEn[];
extern char kLunk2BcNameEn[];
extern char kLunk2BcTaglineEn[];
extern char kLunk2BcDescEn[];
extern char kPappyBcNameEn[];
extern char kPappyBcTaglineEn[];
extern char kPappyBcDescEn[];
extern char kPepePappyPapooBcNameEn[];
extern char kPepePappyPapooBcTaglineEn[];
extern char kPepePappyPapooBcDescEn[];
extern char kGumbahGooBcNameEn[];
extern char kGumbahGooBcTaglineEn[];
extern char kGumbahGooBcDescEn[];
extern char kBubbleBcNameEn[];
extern char kBubbleBcTaglineEn[];
extern char kBubbleBcDescEn[];
extern char kFlyBcNameEn[];
extern char kFlyBcTaglineEn[];
extern char kFlyBcDescEn[];
extern char kSpiderWebBcNameEn[];
extern char kSpiderWebBcTaglineEn[];
extern char kSpiderWebBcDescEn[];
extern char kSnakeBcNameEn[];
extern char kSnakeBcTaglineEn[];
extern char kSnakeBcDescEn[];
extern char kDinoBirdBcNameEn[];
extern char kDinoBirdBcTaglineEn[];
extern char kDinoBirdBcDescEn[];
extern char kFrogLauncherBcNameEn[];
extern char kFrogLauncherBcTaglineEn[];
extern char kFrogLauncherBcDescEn[];
extern char kSalamanderBcNameEn[];
extern char kSalamanderBcTaglineEn[];
extern char kSalamanderBcDescEn[];
extern char kBlizzardMonsterBcNameEn[];
extern char kBlizzardMonsterBcTaglineEn[];
extern char kBlizzardMonsterBcDescEn[];
extern char kTinyTeesBcNameEn[];
extern char kTinyTeesBcTaglineEn[];
extern char kTinyTeesBcDescEn[];
extern char kChompBcNameEn[];
extern char kChompBcTaglineEn[];
extern char kChompBcDescEn[];
extern char kBlackHoleBcNameEn[];
extern char kBlackHoleBcTaglineEn[];
extern char kBlackHoleBcDescEn[];
extern char kWoollyBcNameEn[];
extern char kWoollyBcTaglineEn[];
extern char kWoollyBcDescEn[];
extern char kSlimiesBcNameEn[];
extern char kSlimiesBcTaglineEn[];
extern char kSlimiesBcDescEn[];
extern char kDropsieBcNameEn[];
extern char kDropsieBcTaglineEn[];
extern char kDropsieBcDescEn[];
extern char kBubbleGhostBcNameEn[];
extern char kBubbleGhostBcTaglineEn[];
extern char kBubbleGhostBcDescEn[];
extern char kSmushyBcNameEn[];
extern char kSmushyBcTaglineEn[];
extern char kSmushyBcDescEn[];
extern char kUFOBcNameEn[];
extern char kUFOBcTaglineEn[];
extern char kUFOBcDescEn[];
extern char kBubbleTowerBcNameEn[];
extern char kBubbleTowerBcTaglineEn[];
extern char kBubbleTowerBcDescEn[];
extern char kCloudBcNameEn[];
extern char kCloudBcTaglineEn[];
extern char kCloudBcDescEn[];
extern char kFrozoBcNameEn[];
extern char kFrozoBcTaglineEn[];
extern char kFrozoBcDescEn[];
extern char kFlyingWhaleBcNameEn[];
extern char kFlyingWhaleBcTaglineEn[];
extern char kFlyingWhaleBcDescEn[];
extern char kBombBcNameEn[];
extern char kBombBcTaglineEn[];
extern char kBombBcDescEn[];
extern char kClodBcNameEn[];
extern char kClodBcTaglineEn[];
extern char kClodBcDescEn[];
extern char kSluggyBcNameEn[];
extern char kSluggyBcTaglineEn[];
extern char kSluggyBcDescEn[];
extern char kKingBcNameEn[];
extern char kKingBcTaglineEn[];
extern char kKingBcDescEn[];
extern char kChamberlainsBcNameEn[];
extern char kChamberlainsBcTaglineEn[];
extern char kChamberlainsBcDescEn[];
extern char kCaptainOinkaBcNameEn[];
extern char kCaptainOinkaBcTaglineEn[];
extern char kCaptainOinkaBcDescEn[];
extern char kSnorkBcNameEn[];
extern char kSnorkBcTaglineEn[];
extern char kSnorkBcDescEn[];
extern char kSkitter2BcNameEn[];
extern char kSkitter2BcTaglineEn[];
extern char kSkitter2BcDescEn[];
extern char kBlasterIIBcNameEn[];
extern char kBlasterIIBcTaglineEn[];
extern char kBlasterIIBcDescEn[];
extern char kVendOMaticBcNameEn[];
extern char kVendOMaticBcTaglineEn[];
extern char kVendOMaticBcDescEn[];
extern char kFUVBcNameEn[];
extern char kFUVBcTaglineEn[];
extern char kFUVBcDescEn[];
extern char kTheFrolfCupBcNameEn[];
extern char kTheFrolfCupBcTaglineEn[];
extern char kTheFrolfCupBcDescEn[];
extern char kScooterBcNameEs[];
extern char kScooterBcTaglineEs[];
extern char kScooterBcDescEs[];
extern char kPicwickBcNameEs[];
extern char kPicwickBcTaglineEs[];
extern char kPicwickBcDescEs[];
extern char kPanPan1BcNameEs[];
extern char kPanPan1BcTaglineEs[];
extern char kPanPan1BcDescEs[];
extern char kPanPan2BcNameEs[];
extern char kPanPan2BcTaglineEs[];
extern char kPanPan2BcDescEs[];
extern char kPrincessTippi1BcNameEs[];
extern char kPrincessTippi1BcTaglineEs[];
extern char kPrincessTippi1BcDescEs[];
extern char kPrincessTippi2BcNameEs[];
extern char kPrincessTippi2BcTaglineEs[];
extern char kPrincessTippi2BcDescEs[];
extern char kKosmo1BcNameEs[];
extern char kKosmo1BcTaglineEs[];
extern char kKosmo1BcDescEs[];
extern char kKosmo2BcNameEs[];
extern char kKosmo2BcTaglineEs[];
extern char kKosmo2BcDescEs[];
extern char kSirWaddlelot1BcNameEs[];
extern char kSirWaddlelot1BcTaglineEs[];
extern char kSirWaddlelot1BcDescEs[];
extern char kSirWaddlelot2BcNameEs[];
extern char kSirWaddlelot2BcTaglineEs[];
extern char kSirWaddlelot2BcDescEs[];
extern char kSparkyWhoosh1BcNameEs[];
extern char kSparkyWhoosh1BcTaglineEs[];
extern char kSparkyWhoosh1BcDescEs[];
extern char kSparkyWhoosh2BcNameEs[];
extern char kSparkyWhoosh2BcTaglineEs[];
extern char kSparkyWhoosh2BcDescEs[];
extern char kLunk1BcNameEs[];
extern char kLunk1BcTaglineEs[];
extern char kLunk1BcDescEs[];
extern char kLunk2BcNameEs[];
extern char kLunk2BcTaglineEs[];
extern char kLunk2BcDescEs[];
extern char kPappyBcNameEs[];
extern char kPappyBcTaglineEs[];
extern char kPappyBcDescEs[];
extern char kPepePappyPapooBcNameEs[];
extern char kPepePappyPapooBcTaglineEs[];
extern char kPepePappyPapooBcDescEs[];
extern char kGumbahGooBcNameEs[];
extern char kGumbahGooBcTaglineEs[];
extern char kGumbahGooBcDescEs[];
extern char kBubbleBcNameEs[];
extern char kBubbleBcTaglineEs[];
extern char kBubbleBcDescEs[];
extern char kFlyBcNameEs[];
extern char kFlyBcTaglineEs[];
extern char kFlyBcDescEs[];
extern char kSpiderWebBcNameEs[];
extern char kSpiderWebBcTaglineEs[];
extern char kSpiderWebBcDescEs[];
extern char kSnakeBcNameEs[];
extern char kSnakeBcTaglineEs[];
extern char kSnakeBcDescEs[];
extern char kDinoBirdBcNameEs[];
extern char kDinoBirdBcTaglineEs[];
extern char kDinoBirdBcDescEs[];
extern char kFrogLauncherBcNameEs[];
extern char kFrogLauncherBcTaglineEs[];
extern char kFrogLauncherBcDescEs[];
extern char kSalamanderBcNameEs[];
extern char kSalamanderBcTaglineEs[];
extern char kSalamanderBcDescEs[];
extern char kBlizzardMonsterBcNameEs[];
extern char kBlizzardMonsterBcTaglineEs[];
extern char kBlizzardMonsterBcDescEs[];
extern char kTinyTeesBcNameEs[];
extern char kTinyTeesBcTaglineEs[];
extern char kTinyTeesBcDescEs[];
extern char kChompBcNameEs[];
extern char kChompBcTaglineEs[];
extern char kChompBcDescEs[];
extern char kBlackHoleBcNameEs[];
extern char kBlackHoleBcTaglineEs[];
extern char kBlackHoleBcDescEs[];
extern char kWoollyBcNameEs[];
extern char kWoollyBcTaglineEs[];
extern char kWoollyBcDescEs[];
extern char kSlimiesBcNameEs[];
extern char kSlimiesBcTaglineEs[];
extern char kSlimiesBcDescEs[];
extern char kDropsieBcNameEs[];
extern char kDropsieBcTaglineEs[];
extern char kDropsieBcDescEs[];
extern char kBubbleGhostBcNameEs[];
extern char kBubbleGhostBcTaglineEs[];
extern char kBubbleGhostBcDescEs[];
extern char kSmushyBcNameEs[];
extern char kSmushyBcTaglineEs[];
extern char kSmushyBcDescEs[];
extern char kUFOBcNameEs[];
extern char kUFOBcTaglineEs[];
extern char kUFOBcDescEs[];
extern char kBubbleTowerBcNameEs[];
extern char kBubbleTowerBcTaglineEs[];
extern char kBubbleTowerBcDescEs[];
extern char kCloudBcNameEs[];
extern char kCloudBcTaglineEs[];
extern char kCloudBcDescEs[];
extern char kFrozoBcNameEs[];
extern char kFrozoBcTaglineEs[];
extern char kFrozoBcDescEs[];
extern char kFlyingWhaleBcNameEs[];
extern char kFlyingWhaleBcTaglineEs[];
extern char kFlyingWhaleBcDescEs[];
extern char kBombBcNameEs[];
extern char kBombBcTaglineEs[];
extern char kBombBcDescEs[];
extern char kClodBcNameEs[];
extern char kClodBcTaglineEs[];
extern char kClodBcDescEs[];
extern char kSluggyBcNameEs[];
extern char kSluggyBcTaglineEs[];
extern char kSluggyBcDescEs[];
extern char kKingBcNameEs[];
extern char kKingBcTaglineEs[];
extern char kKingBcDescEs[];
extern char kChamberlainsBcNameEs[];
extern char kChamberlainsBcTaglineEs[];
extern char kChamberlainsBcDescEs[];
extern char kCaptainOinkaBcNameEs[];
extern char kCaptainOinkaBcTaglineEs[];
extern char kCaptainOinkaBcDescEs[];
extern char kSnorkBcNameEs[];
extern char kSnorkBcTaglineEs[];
extern char kSnorkBcDescEs[];
extern char kSkitter2BcNameEs[];
extern char kSkitter2BcTaglineEs[];
extern char kSkitter2BcDescEs[];
extern char kBlasterIIBcNameEs[];
extern char kBlasterIIBcTaglineEs[];
extern char kBlasterIIBcDescEs[];
extern char kVendOMaticBcNameEs[];
extern char kVendOMaticBcTaglineEs[];
extern char kVendOMaticBcDescEs[];
extern char kFUVBcNameEs[];
extern char kFUVBcTaglineEs[];
extern char kFUVBcDescEs[];
extern char kTheFrolfCupBcNameEs[];
extern char kTheFrolfCupBcTaglineEs[];
extern char kTheFrolfCupBcDescEs[];
extern char kScooterBcNameFr[];
extern char kScooterBcTaglineFr[];
extern char kScooterBcDescFr[];
extern char kPicwickBcNameFr[];
extern char kPicwickBcTaglineFr[];
extern char kPicwickBcDescFr[];
extern char kPanPan1BcNameFr[];
extern char kPanPan1BcTaglineFr[];
extern char kPanPan1BcDescFr[];
extern char kPanPan2BcNameFr[];
extern char kPanPan2BcTaglineFr[];
extern char kPanPan2BcDescFr[];
extern char kPrincessTippi1BcNameFr[];
extern char kPrincessTippi1BcTaglineFr[];
extern char kPrincessTippi1BcDescFr[];
extern char kPrincessTippi2BcNameFr[];
extern char kPrincessTippi2BcTaglineFr[];
extern char kPrincessTippi2BcDescFr[];
extern char kKosmo1BcNameFr[];
extern char kKosmo1BcTaglineFr[];
extern char kKosmo1BcDescFr[];
extern char kKosmo2BcNameFr[];
extern char kKosmo2BcTaglineFr[];
extern char kKosmo2BcDescFr[];
extern char kSirWaddlelot1BcNameFr[];
extern char kSirWaddlelot1BcTaglineFr[];
extern char kSirWaddlelot1BcDescFr[];
extern char kSirWaddlelot2BcNameFr[];
extern char kSirWaddlelot2BcTaglineFr[];
extern char kSirWaddlelot2BcDescFr[];
extern char kSparkyWhoosh1BcNameFr[];
extern char kSparkyWhoosh1BcTaglineFr[];
extern char kSparkyWhoosh1BcDescFr[];
extern char kSparkyWhoosh2BcNameFr[];
extern char kSparkyWhoosh2BcTaglineFr[];
extern char kSparkyWhoosh2BcDescFr[];
extern char kLunk1BcNameFr[];
extern char kLunk1BcTaglineFr[];
extern char kLunk1BcDescFr[];
extern char kLunk2BcNameFr[];
extern char kLunk2BcTaglineFr[];
extern char kLunk2BcDescFr[];
extern char kPappyBcNameFr[];
extern char kPappyBcTaglineFr[];
extern char kPappyBcDescFr[];
extern char kPepePappyPapooBcNameFr[];
extern char kPepePappyPapooBcTaglineFr[];
extern char kPepePappyPapooBcDescFr[];
extern char kGumbahGooBcNameFr[];
extern char kGumbahGooBcTaglineFr[];
extern char kGumbahGooBcDescFr[];
extern char kBubbleBcNameFr[];
extern char kBubbleBcTaglineFr[];
extern char kBubbleBcDescFr[];
extern char kFlyBcNameFr[];
extern char kFlyBcTaglineFr[];
extern char kFlyBcDescFr[];
extern char kSpiderWebBcNameFr[];
extern char kSpiderWebBcTaglineFr[];
extern char kSpiderWebBcDescFr[];
extern char kSnakeBcNameFr[];
extern char kSnakeBcTaglineFr[];
extern char kSnakeBcDescFr[];
extern char kDinoBirdBcNameFr[];
extern char kDinoBirdBcTaglineFr[];
extern char kDinoBirdBcDescFr[];
extern char kFrogLauncherBcNameFr[];
extern char kFrogLauncherBcTaglineFr[];
extern char kFrogLauncherBcDescFr[];
extern char kSalamanderBcNameFr[];
extern char kSalamanderBcTaglineFr[];
extern char kSalamanderBcDescFr[];
extern char kBlizzardMonsterBcNameFr[];
extern char kBlizzardMonsterBcTaglineFr[];
extern char kBlizzardMonsterBcDescFr[];
extern char kTinyTeesBcNameFr[];
extern char kTinyTeesBcTaglineFr[];
extern char kTinyTeesBcDescFr[];
extern char kChompBcNameFr[];
extern char kChompBcTaglineFr[];
extern char kChompBcDescFr[];
extern char kBlackHoleBcNameFr[];
extern char kBlackHoleBcTaglineFr[];
extern char kBlackHoleBcDescFr[];
extern char kWoollyBcNameFr[];
extern char kWoollyBcTaglineFr[];
extern char kWoollyBcDescFr[];
extern char kSlimiesBcNameFr[];
extern char kSlimiesBcTaglineFr[];
extern char kSlimiesBcDescFr[];
extern char kDropsieBcNameFr[];
extern char kDropsieBcTaglineFr[];
extern char kDropsieBcDescFr[];
extern char kBubbleGhostBcNameFr[];
extern char kBubbleGhostBcTaglineFr[];
extern char kBubbleGhostBcDescFr[];
extern char kSmushyBcNameFr[];
extern char kSmushyBcTaglineFr[];
extern char kSmushyBcDescFr[];
extern char kUFOBcNameFr[];
extern char kUFOBcTaglineFr[];
extern char kUFOBcDescFr[];
extern char kBubbleTowerBcNameFr[];
extern char kBubbleTowerBcTaglineFr[];
extern char kBubbleTowerBcDescFr[];
extern char kCloudBcNameFr[];
extern char kCloudBcTaglineFr[];
extern char kCloudBcDescFr[];
extern char kFrozoBcNameFr[];
extern char kFrozoBcTaglineFr[];
extern char kFrozoBcDescFr[];
extern char kFlyingWhaleBcNameFr[];
extern char kFlyingWhaleBcTaglineFr[];
extern char kFlyingWhaleBcDescFr[];
extern char kBombBcNameFr[];
extern char kBombBcTaglineFr[];
extern char kBombBcDescFr[];
extern char kClodBcNameFr[];
extern char kClodBcTaglineFr[];
extern char kClodBcDescFr[];
extern char kSluggyBcNameFr[];
extern char kSluggyBcTaglineFr[];
extern char kSluggyBcDescFr[];
extern char kKingBcNameFr[];
extern char kKingBcTaglineFr[];
extern char kKingBcDescFr[];
extern char kChamberlainsBcNameFr[];
extern char kChamberlainsBcTaglineFr[];
extern char kChamberlainsBcDescFr[];
extern char kCaptainOinkaBcNameFr[];
extern char kCaptainOinkaBcTaglineFr[];
extern char kCaptainOinkaBcDescFr[];
extern char kSnorkBcNameFr[];
extern char kSnorkBcTaglineFr[];
extern char kSnorkBcDescFr[];
extern char kSkitter2BcNameFr[];
extern char kSkitter2BcTaglineFr[];
extern char kSkitter2BcDescFr[];
extern char kBlasterIIBcNameFr[];
extern char kBlasterIIBcTaglineFr[];
extern char kBlasterIIBcDescFr[];
extern char kVendOMaticBcNameFr[];
extern char kVendOMaticBcTaglineFr[];
extern char kVendOMaticBcDescFr[];
extern char kFUVBcNameFr[];
extern char kFUVBcTaglineFr[];
extern char kFUVBcDescFr[];
extern char kTheFrolfCupBcNameFr[];
extern char kTheFrolfCupBcTaglineFr[];
extern char kTheFrolfCupBcDescFr[];
extern char kFrogFuelItemNameIt[];
extern char kFrogFuelItemDescIt[];
extern char kPowerFuelItemNameIt[];
extern char kPowerFuelItemDescIt[];
extern char kBetaRibbotinItemNameIt[];
extern char kBetaRibbotinItemDescIt[];
extern char kJumpPumpItemNameIt[];
extern char kJumpPumpItemDescIt[];
extern char kWingItemNameIt[];
extern char kWingItemDescIt[];
extern char kFlyDarItemNameIt[];
extern char kFlyDarItemDescIt[];
extern char kFrogGuardItemNameIt[];
extern char kFrogGuardItemDescIt[];
extern char kSloMoMakerItemNameIt[];
extern char kSloMoMakerItemDescIt[];
extern char kSuperSpringItemNameIt[];
extern char kSuperSpringItemDescIt[];
extern char kInstaIceItemNameIt[];
extern char kInstaIceItemDescIt[];
extern char kFlyByeItemNameIt[];
extern char kFlyByeItemDescIt[];
extern char kFrocketItemNameIt[];
extern char kScubaFrogItemNameIt[];
extern char kScubaFrogItemDescIt[];
extern char kDeBouncerItemNameIt[];
extern char kDeBouncerItemDescIt[];
extern char kPowerStarItemNameIt[];
extern char kPowerStarItemDescIt[];
extern char kRockItemNameIt[];
extern char kRockItemDescIt[];
extern char kLuckyPlaqueItemNameIt[];
extern char kLuckyPlaqueItemDescIt[];
extern char kBig10BangItemNameIt[];
extern char kBig10BangItemDescIt[];
extern char kSebastianItemNameIt[];
extern char kSebastianItemDescIt[];
extern char kSluggerItemNameIt[];
extern char kSluggerItemDescIt[];
extern char kFrogFuelItemNameDe[];
extern char kFrogFuelItemDescDe[];
extern char kPowerFuelItemNameDe[];
extern char kPowerFuelItemDescDe[];
extern char kBetaRibbotinItemNameDe[];
extern char kBetaRibbotinItemDescDe[];
extern char kJumpPumpItemNameDe[];
extern char kJumpPumpItemDescDe[];
extern char kWingItemNameDe[];
extern char kWingItemDescDe[];
extern char kFlyDarItemNameDe[];
extern char kFlyDarItemDescDe[];
extern char kFrogGuardItemNameDe[];
extern char kFrogGuardItemDescDe[];
extern char kSloMoMakerItemNameDe[];
extern char kSloMoMakerItemDescDe[];
extern char kSuperSpringItemNameDe[];
extern char kSuperSpringItemDescDe[];
extern char kInstaIceItemNameDe[];
extern char kInstaIceItemDescDe[];
extern char kFlyByeItemNameDe[];
extern char kFlyByeItemDescDe[];
extern char kFrocketItemNameDe[];
extern char kFrocketItemDescDe[];
extern char kScubaFrogItemNameDe[];
extern char kScubaFrogItemDescDe[];
extern char kDeBouncerItemNameDe[];
extern char kDeBouncerItemDescDe[];
extern char kPowerStarItemNameDe[];
extern char kPowerStarItemDescDe[];
extern char kRockItemNameDe[];
extern char kRockItemDescDe[];
extern char kLuckyPlaqueItemNameDe[];
extern char kLuckyPlaqueItemDescDe[];
extern char kBig10BangItemNameDe[];
extern char kBig10BangItemDescDe[];
extern char kSebastianItemNameDe[];
extern char kSebastianItemDescDe[];
extern char kSluggerItemNameDe[];
extern char kSluggerItemDescDe[];
extern char kFrogFuelItemNameEn[];
extern char kFrogFuelItemDescEn[];
extern char kPowerFuelItemNameEn[];
extern char kPowerFuelItemDescEn[];
extern char kBetaRibbotinItemNameEn[];
extern char kBetaRibbotinItemDescEn[];
extern char kJumpPumpItemNameEn[];
extern char kJumpPumpItemDescEn[];
extern char kWingItemNameEn[];
extern char kWingItemDescEn[];
extern char kFlyDarItemNameEn[];
extern char kFlyDarItemDescEn[];
extern char kFrogGuardItemNameEn[];
extern char kFrogGuardItemDescEn[];
extern char kSloMoMakerItemNameEn[];
extern char kSloMoMakerItemDescEn[];
extern char kSuperSpringItemNameEn[];
extern char kSuperSpringItemDescEn[];
extern char kInstaIceItemNameEn[];
extern char kInstaIceItemDescEn[];
extern char kFlyByeItemNameEn[];
extern char kFlyByeItemDescEn[];
extern char kFrocketItemNameEn[];
extern char kFrocketItemDescEn[];
extern char kScubaFrogItemNameEn[];
extern char kScubaFrogItemDescEn[];
extern char kDeBouncerItemNameEn[];
extern char kDeBouncerItemDescEn[];
extern char kPowerStarItemNameEn[];
extern char kPowerStarItemDescEn[];
extern char kRockItemNameEn[];
extern char kRockItemDescEn[];
extern char kLuckyPlaqueItemNameEn[];
extern char kLuckyPlaqueItemDescEn[];
extern char kBig10BangItemNameEn[];
extern char kBig10BangItemDescEn[];
extern char kSebastianItemNameEn[];
extern char kSebastianItemDescEn[];
extern char kSluggerItemNameEn[];
extern char kSluggerItemDescEn[];
extern char kFrogFuelItemNameEs[];
extern char kFrogFuelItemDescEs[];
extern char kPowerFuelItemNameEs[];
extern char kPowerFuelItemDescEs[];
extern char kBetaRibbotinItemNameEs[];
extern char kBetaRibbotinItemDescEs[];
extern char kJumpPumpItemNameEs[];
extern char kJumpPumpItemDescEs[];
extern char kWingItemNameEs[];
extern char kWingItemDescEs[];
extern char kFlyDarItemNameEs[];
extern char kFlyDarItemDescEs[];
extern char kFrogGuardItemNameEs[];
extern char kFrogGuardItemDescEs[];
extern char kSloMoMakerItemNameEs[];
extern char kSloMoMakerItemDescEs[];
extern char kSuperSpringItemNameEs[];
extern char kSuperSpringItemDescEs[];
extern char kInstaIceItemNameEs[];
extern char kInstaIceItemDescEs[];
extern char kFlyByeItemNameEs[];
extern char kFlyByeItemDescEs[];
extern char kFrocketItemNameEs[];
extern char kFrocketItemDescEs[];
extern char kScubaFrogItemNameEs[];
extern char kScubaFrogItemDescEs[];
extern char kDeBouncerItemNameEs[];
extern char kDeBouncerItemDescEs[];
extern char kPowerStarItemNameEs[];
extern char kPowerStarItemDescEs[];
extern char kRockItemNameEs[];
extern char kRockItemDescEs[];
extern char kLuckyPlaqueItemNameEs[];
extern char kLuckyPlaqueItemDescEs[];
extern char kBig10BangItemNameEs[];
extern char kBig10BangItemDescEs[];
extern char kSebastianItemNameEs[];
extern char kSebastianItemDescEs[];
extern char kSluggerItemNameEs[];
extern char kSluggerItemDescEs[];
extern char kFrogFuelItemNameFr[];
extern char kFrogFuelItemDescFr[];
extern char kPowerFuelItemNameFr[];
extern char kPowerFuelItemDescFr[];
extern char kBetaRibbotinItemNameFr[];
extern char kBetaRibbotinItemDescFr[];
extern char kJumpPumpItemNameFr[];
extern char kJumpPumpItemDescFr[];
extern char kWingItemNameFr[];
extern char kWingItemDescFr[];
extern char kFlyDarItemNameFr[];
extern char kFlyDarItemDescFr[];
extern char kFrogGuardItemNameFr[];
extern char kFrogGuardItemDescFr[];
extern char kSloMoMakerItemNameFr[];
extern char kSloMoMakerItemDescFr[];
extern char kSuperSpringItemNameFr[];
extern char kSuperSpringItemDescFr[];
extern char kInstaIceItemNameFr[];
extern char kInstaIceItemDescFr[];
extern char kFlyByeItemNameFr[];
extern char kFlyByeItemDescFr[];
extern char kFrocketItemNameFr[];
extern char kFrocketItemDescFr[];
extern char kScubaFrogItemNameFr[];
extern char kScubaFrogItemDescFr[];
extern char kDeBouncerItemNameFr[];
extern char kDeBouncerItemDescFr[];
extern char kPowerStarItemNameFr[];
extern char kPowerStarItemDescFr[];
extern char kRockItemNameFr[];
extern char kRockItemDescFr[];
extern char kLuckyPlaqueItemNameFr[];
extern char kLuckyPlaqueItemDescFr[];
extern char kBig10BangItemNameFr[];
extern char kBig10BangItemDescFr[];
extern char kSebastianItemNameFr[];
extern char kSebastianItemDescFr[];
extern char kSluggerItemNameFr[];
extern char kSluggerItemDescFr[];
extern char kSkitterFrogNameIt[];
extern char kSkitterFrogBioIt[];
extern char kSebastianFrogNameIt[];
extern char kSebastianFrogBioIt[];
extern char kSluggerFrogNameIt[];
extern char kSluggerFrogBioIt[];
extern char kPouncerFrogNameIt[];
extern char kPouncerFrogBioIt[];
extern char kDipsyFrogNameIt[];
extern char kDipsyFrogBioIt[];
extern char kLilLunkFrogNameIt[];
extern char kLilLunkFrogBioIt[];
extern char kBinkyFrogNameIt[];
extern char kBinkyFrogBioIt[];
extern char kWadsworthFrogNameIt[];
extern char kWadsworthFrogBioIt[];
extern char kShakeyFrogNameIt[];
extern char kShakeyFrogBioIt[];
extern char kAtomFrogNameIt[];
extern char kAtomFrogBioIt[];
extern char kFlippyFrogNameIt[];
extern char kFlippyFrogBioIt[];
extern char kFlyGuyFrogNameIt[];
extern char kFlyGuyFrogBioIt[];
extern char kScrappyFrogNameIt[];
extern char kScrappyFrogBioIt[];
extern char kKingCroakyFrogNameIt[];
extern char kKingCroakyFrogBioIt[];
extern char kPigStyFrogNameIt[];
extern char kPigStyFrogBioIt[];
extern char kSkitterFrogNameDe[];
extern char kSkitterFrogBioDe[];
extern char kSebastianFrogNameDe[];
extern char kSebastianFrogBioDe[];
extern char kSluggerFrogNameDe[];
extern char kSluggerFrogBioDe[];
extern char kPouncerFrogNameDe[];
extern char kPouncerFrogBioDe[];
extern char kDipsyFrogNameDe[];
extern char kDipsyFrogBioDe[];
extern char kLilLunkFrogNameDe[];
extern char kLilLunkFrogBioDe[];
extern char kBinkyFrogNameDe[];
extern char kBinkyFrogBioDe[];
extern char kWadsworthFrogNameDe[];
extern char kWadsworthFrogBioDe[];
extern char kShakeyFrogNameDe[];
extern char kShakeyFrogBioDe[];
extern char kAtomFrogNameDe[];
extern char kAtomFrogBioDe[];
extern char kFlippyFrogNameDe[];
extern char kFlippyFrogBioDe[];
extern char kFlyGuyFrogNameDe[];
extern char kFlyGuyFrogBioDe[];
extern char kScrappyFrogNameDe[];
extern char kScrappyFrogBioDe[];
extern char kKingCroakyFrogNameDe[];
extern char kKingCroakyFrogBioDe[];
extern char kPigStyFrogNameDe[];
extern char kPigStyFrogBioDe[];
extern char kSkitterFrogNameEn[];
extern char kSkitterFrogBioEn[];
extern char kSebastianFrogNameEn[];
extern char kSebastianFrogBioEn[];
extern char kSluggerFrogNameEn[];
extern char kSluggerFrogBioEn[];
extern char kPouncerFrogNameEn[];
extern char kPouncerFrogBioEn[];
extern char kDipsyFrogNameEn[];
extern char kDipsyFrogBioEn[];
extern char kLilLunkFrogNameEn[];
extern char kLilLunkFrogBioEn[];
extern char kBinkyFrogNameEn[];
extern char kBinkyFrogBioEn[];
extern char kWadsworthFrogNameEn[];
extern char kWadsworthFrogBioEn[];
extern char kShakeyFrogNameEn[];
extern char kShakeyFrogBioEn[];
extern char kAtomFrogNameEn[];
extern char kAtomFrogBioEn[];
extern char kFlippyFrogNameEn[];
extern char kFlippyFrogBioEn[];
extern char kFlyGuyFrogNameEn[];
extern char kFlyGuyFrogBioEn[];
extern char kScrappyFrogNameEn[];
extern char kScrappyFrogBioEn[];
extern char kKingCroakyFrogNameEn[];
extern char kKingCroakyFrogBioEn[];
extern char kPigStyFrogNameEn[];
extern char kPigStyFrogBioEn[];
extern char kSkitterFrogNameEs[];
extern char kSkitterFrogBioEs[];
extern char kSebastianFrogNameEs[];
extern char kSebastianFrogBioEs[];
extern char kSluggerFrogNameEs[];
extern char kSluggerFrogBioEs[];
extern char kPouncerFrogNameEs[];
extern char kPouncerFrogBioEs[];
extern char kDipsyFrogNameEs[];
extern char kDipsyFrogBioEs[];
extern char kLilLunkFrogNameEs[];
extern char kLilLunkFrogBioEs[];
extern char kBinkyFrogNameEs[];
extern char kBinkyFrogBioEs[];
extern char kWadsworthFrogNameEs[];
extern char kWadsworthFrogBioEs[];
extern char kShakeyFrogNameEs[];
extern char kShakeyFrogBioEs[];
extern char kAtomFrogNameEs[];
extern char kAtomFrogBioEs[];
extern char kFlippyFrogNameEs[];
extern char kFlippyFrogBioEs[];
extern char kFlyGuyFrogNameEs[];
extern char kFlyGuyFrogBioEs[];
extern char kScrappyFrogNameEs[];
extern char kScrappyFrogBioEs[];
extern char kKingCroakyFrogNameEs[];
extern char kKingCroakyFrogBioEs[];
extern char kPigStyFrogNameEs[];
extern char kPigStyFrogBioEs[];
extern char kSkitterFrogNameFr[];
extern char kSkitterFrogBioFr[];
extern char kSebastianFrogNameFr[];
extern char kSebastianFrogBioFr[];
extern char kSluggerFrogNameFr[];
extern char kSluggerFrogBioFr[];
extern char kPouncerFrogNameFr[];
extern char kPouncerFrogBioFr[];
extern char kDipsyFrogNameFr[];
extern char kDipsyFrogBioFr[];
extern char kLilLunkFrogNameFr[];
extern char kLilLunkFrogBioFr[];
extern char kBinkyFrogNameFr[];
extern char kBinkyFrogBioFr[];
extern char kWadsworthFrogNameFr[];
extern char kWadsworthFrogBioFr[];
extern char kShakeyFrogNameFr[];
extern char kShakeyFrogBioFr[];
extern char kAtomFrogNameFr[];
extern char kAtomFrogBioFr[];
extern char kFlippyFrogNameFr[];
extern char kFlippyFrogBioFr[];
extern char kFlyGuyFrogNameFr[];
extern char kFlyGuyFrogBioFr[];
extern char kScrappyFrogNameFr[];
extern char kScrappyFrogBioFr[];
extern char kKingCroakyFrogNameFr[];
extern char kKingCroakyFrogBioFr[];
extern char kPigStyFrogNameFr[];
extern char kPigStyFrogBioFr[];
extern u8 lbl_8029F3F0[];
extern u8 lbl_8029F3F8[];
extern u8 lbl_8029F400[];
extern u8 lbl_8029F408[];
extern u8 lbl_8029F410[];
extern u8 lbl_8029F418[];
extern u8 lbl_8029F420[];
extern u8 lbl_8029F424[];
extern u8 lbl_8029F42C[];
extern u8 lbl_8029F434[];
extern u8 lbl_8029F43C[];
extern u8 lbl_8029F444[];
extern u8 lbl_8029F44C[];
extern u8 lbl_8029F454[];
extern u8 lbl_8029F45C[];
extern u8 lbl_8029F460[];
extern u8 lbl_8029F468[];
extern u8 lbl_8029F470[];
extern u8 lbl_8029F478[];
extern u8 lbl_8029F47C[];
extern u8 lbl_8029F484[];
extern u8 lbl_8029F48C[];
extern u8 lbl_8029F494[];
extern u8 lbl_8029F49C[];
#include "game/Nop_800AA830.h"
#include "game/Message.h"
#include "game/SetScaleRecordType.h"
#include "game/fn_80033380.h"
#include "game/fn_80033378.h"
#include "game/fn_800343F8.h"
#include "game/fn_800343F0.h"
#include "game/DrawWeightBlendedActor.h"
#include "game/fn_8008C654.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/UpdateVsArenaSetupState.h"

/* CONFIRMED (2026-09) real identity: this is the "Bottle Cap"
   collectible encyclopedia/gallery table - a 50-entry array of
   {name, locked-tagline, description} string-pointer triples, one
   entry per collectible "#1".."#50" slot shown in the in-game Bottle
   Cap gallery (internal state name "Bocap", game state 15 - see
   game/BottleCapState.c). Confirmed by: (1) a raw pointer-value scan of
   .data found all 50 of this table's own `str1`/`str4`/`str7`/...
   (every 3rd field, stride 0xC) pointing at the exact 50 "#N  <Name>"
   strings in this same file (e.g. `str1` = kScooterBcNameEn = "#1  Scooter");
   (2) the real gallery-screen code (UpdateBottleCapGallery/DrawBottleCapGalleryPanel, called from
   game/BottleCapState_2.c's UpdateBottleCapState) indexes this exact table
   (via the language-selected pointer below) with a 0xC-byte stride and a
   50-iteration loop (`cmpwi r28/r26, 0x32`) to draw each slot's name (if
   unlocked, table[id].str1) or locked tagline (if locked, table[id].str2,
   offset+4); (3) the real per-cap "unlocked" bit is a 50-bit array at
   g_currentSaveSlot's own +0x32 byte offset, tested by
   game/ActorEventHandlerCluster_80026A30.c's OpTestBottleCapUnlocked and
   set by OpUnlockBottleCapAndAdvanceMilestone (g_actorEventOpcodeTable
   entries 429/427) - see those functions' own comments for the full
   mechanism writeup, including why call sites couldn't be
   cross-referenced (data-driven actor-event script args, not literal
   .text call arguments).

   Full #1-50 identity list (English; #1-17 are playable characters,
   #18-50 are environmental objects/creatures/items unlocked on first
   encounter - ID = displayed number minus 1, e.g. "#1 Scooter" is bit 0):
     1 Scooter            18 Bubble             35 Bubble Tower
     2 Picwick            19 Fly                36 Cloud
     3 Pan-Pan            20 Spider & Web       37 Frozo
     4 Pan-Pan            21 Snake              38 Flying Whale
     5 Princess Tippi     22 Dino-Bird          39 Bomb
     6 Princess Tippi     23 Frog Launcher      40 Clod
     7 Kosmo              24 Salamander         41 Sluggy
     8 Kosmo              25 Blizzard Monster   42 King
     9 Sir Waddlelot      26 Tiny Tees          43 Chamberlains
    10 Sir Waddlelot      27 Chomp              44 Captain Oinka
    11 Sparky & Whoosh    28 Black Hole         45 Snork
    12 Sparky & Whoosh    29 Woolly             46 Skitter
    13 Lunk               30 Slimies            47 Blaster II
    14 Lunk               31 Dropsie            48 Vend-o-matic
    15 Pappy              32 Bubble Ghost       49 FUV
    16 Pepe, Pappy&Papoo  33 Smushy             50 The Frolf Cup
    17 Gumbah-Goo         34 UFO

   Real per-language string table, confirmed via a genuine indexed-load
   switch in SetLanguageStringTables (0x800CE0F0, size 0x16C, real
   function - not yet independently landed/renamed away from its own extern
   site but its own address/body is fully disassembled here): given a
   `language` parameter (0=unhandled/other-blob default, 1..5 = the 5 real
   cases), the function sets a real .sbss global (r13-0x7ed0, i.e.
   g_activeBottleCapTable) to `&g_bottleCapTableEnglish`/`&g_bottleCapTableSpanish`/`&g_bottleCapTableFrench`/
   `&g_bottleCapTableGerman`/`&g_bottleCapTableItalian` for language 1/2/3/4/5 respectively
   (0x800CE158-0x800CE258, one `lis`/`addi` pair per case, each address
   independently confirmed via find_address_taken_refs). CONFIRMED (2026-09,
   via direct string-content read at each table's own base address) which
   real language each slot is: language 1=English(802515E0), 2=Spanish
   (80251838), 3=French(80251A90), 4=German(80251388), 5=Italian(80251130)
   - a separate, un-selected Japanese block also exists earlier in this
   file (kScooterBcNameJp's own "#1" entry) but is NOT one of this table's 5
   language slots; not yet traced to its own selection mechanism.

   UPDATE (2026-09, full disasm of SetLanguageStringTables read):
   the function actually handles a real 6th case too (`language`==0,
   JAPANESE - contra the "0=unhandled/other-blob default" note above),
   and drives FOUR parallel .sbss globals per case, not the 2 previously
   guessed - i.e. 4 parallel per-language table families selected
   together by one language index, not 3:
     - r13-0x7ed0 (g_activeBottleCapTable) = THIS Bottle-Cap family
       (g_bottleCapTableEnglish/80251838/80251A90/80251388/80251130, JP=g_bottleCapTableJapanese)
     - r13-0x7f20 (g_activeStockedItemTable) = the STOCKED-item family, this same
       file's own confirmed `g_stockedItemTableEnglish` cluster below
       (80251E28/80251EC8/80251F68/80251D88/80251CE8, JP=g_stockedItemTableJapanese)
     - r13-0x7ef0 (g_activeFrogRosterTable) = the 15-frog name/bio table (CONFIRMED
       2026-09-05 via game/DrawAttractModeThrowMarkerBoard.c's Attract Mode overlay and
       game/DrawPicwickFrogsTab.c's own FROGS-tab "STOCKED" grid -
       the frog-select roster, user-confirmed against the shipped game)
       (802520F8/80252170/802521E8/80252080/80252008, JP=g_frogRosterTableJapanese)
     - r13-0x7e50 (g_activeVsSetupStringTable) = a 4th family, the 24-entry per-language
       VS-setup UI string table in game/sweep_data/sweep_data_801696EC.c
       (`g_vsSetupStringTableEnglish`/`g_vsSetupStringTableSpanish`/.../`g_vsSetupStringTableItalian` - see that
       array's own top comment) - CONFIRMED genuinely separate (not a
       real 2D array) by this exact same real switch, not just
       address-gap inference.
   All 4 families are set via the identical pattern: one `lis`/`addi`
   pair per family per case (24 total for 6 cases x 4 families),
   0x800CE124-0x800CE258. Fields retyped `const char*` (from `void*`) only where
   dtk's own relocation-based string detector flagged the target symbol
   `data:string` in symbols.txt - a real, mechanical, per-slot check (not
   assumed uniformly); slots that stayed `void*` point at non-string
   objects (dtk did not flag them), a real and meaningful difference, not
   an oversight. The other 4 language instances below (g_bottleCapTableGerman/
   802515E0/80251838/80251A90) share this exact evidence - see this
   comment. */
BottleCapEntry g_bottleCapTableItalian[50] = {
    { kScooterBcNameIt, kScooterBcTaglineIt, kScooterBcDescIt }, /* #1 Scooter */
    { kPicwickBcNameIt, kPicwickBcTaglineIt, kPicwickBcDescIt }, /* #2 Picwick */
    { kPanPan1BcNameIt, kPanPan1BcTaglineIt, kPanPan1BcDescIt }, /* #3 Pan-Pan */
    { kPanPan2BcNameIt, kPanPan2BcTaglineIt, kPanPan2BcDescIt }, /* #4 Pan-Pan */
    { kPrincessTippi1BcNameIt, kPrincessTippi1BcTaglineIt, kPrincessTippi1BcDescIt }, /* #5 Princess Tippi */
    { kPrincessTippi2BcNameIt, kPrincessTippi2BcTaglineIt, kPrincessTippi2BcDescIt }, /* #6 Princess Tippi */
    { kKosmo1BcNameIt, kKosmo1BcTaglineIt, kKosmo1BcDescIt }, /* #7 Kosmo */
    { kKosmo2BcNameIt, kKosmo2BcTaglineIt, kKosmo2BcDescIt }, /* #8 Kosmo */
    { kSirWaddlelot1BcNameIt, kSirWaddlelot1BcTaglineIt, kSirWaddlelot1BcDescIt }, /* #9 Sir Waddlelot */
    { kSirWaddlelot2BcNameIt, kSirWaddlelot2BcTaglineIt, kSirWaddlelot2BcDescIt }, /* #10 Sir Waddlelot */
    { kSparkyWhoosh1BcNameIt, kSparkyWhoosh1BcTaglineIt, kSparkyWhoosh1BcDescIt }, /* #11 Sparky & Whoosh */
    { kSparkyWhoosh2BcNameIt, kSparkyWhoosh2BcTaglineIt, kSparkyWhoosh2BcDescIt }, /* #12 Sparky & Whoosh */
    { kLunk1BcNameIt, kLunk1BcTaglineIt, kLunk1BcDescIt }, /* #13 Lunk */
    { kLunk2BcNameIt, kLunk2BcTaglineIt, kLunk2BcDescIt }, /* #14 Lunk */
    { kPappyBcNameIt, kPappyBcTaglineIt, kPappyBcDescIt }, /* #15 Pappy */
    { kPepePappyPapooBcNameIt, kPepePappyPapooBcTaglineIt, kPepePappyPapooBcDescIt }, /* #16 Pepe, Pappy & Papoo */
    { kGumbahGooBcNameIt, kGumbahGooBcTaglineIt, kGumbahGooBcDescIt }, /* #17 Gumbah-Goo */
    { kBubbleBcNameIt, kBubbleBcTaglineIt, kBubbleBcDescIt }, /* #18 Bubble */
    { kFlyBcNameIt, kFlyBcTaglineIt, kFlyBcDescIt }, /* #19 Fly */
    { kSpiderWebBcNameIt, kSpiderWebBcTaglineIt, kSpiderWebBcDescIt }, /* #20 Spider & Web */
    { kSnakeBcNameIt, kSnakeBcTaglineIt, kSnakeBcDescIt }, /* #21 Snake */
    { kDinoBirdBcNameIt, kDinoBirdBcTaglineIt, kDinoBirdBcDescIt }, /* #22 Dino-Bird */
    { kFrogLauncherBcNameIt, kFrogLauncherBcTaglineIt, kFrogLauncherBcDescIt }, /* #23 Frog Launcher */
    { kSalamanderBcNameIt, kSalamanderBcTaglineIt, kSalamanderBcDescIt }, /* #24 Salamander */
    { kBlizzardMonsterBcNameIt, kBlizzardMonsterBcTaglineIt, kBlizzardMonsterBcDescIt }, /* #25 Blizzard Monster */
    { kTinyTeesBcNameIt, kTinyTeesBcTaglineIt, kTinyTeesBcDescIt }, /* #26 Tiny Tees */
    { kChompBcNameIt, kChompBcTaglineIt, kChompBcDescIt }, /* #27 Chomp */
    { kBlackHoleBcNameIt, kBlackHoleBcTaglineIt, kBlackHoleBcDescIt }, /* #28 Black Hole */
    { kWoollyBcNameIt, kWoollyBcTaglineIt, kWoollyBcDescIt }, /* #29 Woolly */
    { kSlimiesBcNameIt, kSlimiesBcTaglineIt, kSlimiesBcDescIt }, /* #30 Slimies */
    { kDropsieBcNameIt, kDropsieBcTaglineIt, kDropsieBcDescIt }, /* #31 Dropsie */
    { kBubbleGhostBcNameIt, kBubbleGhostBcTaglineIt, kBubbleGhostBcDescIt }, /* #32 Bubble Ghost */
    { kSmushyBcNameIt, kSmushyBcTaglineIt, kSmushyBcDescIt }, /* #33 Smushy */
    { kUFOBcNameIt, kUFOBcTaglineIt, kUFOBcDescIt }, /* #34 UFO */
    { kBubbleTowerBcNameIt, kBubbleTowerBcTaglineIt, kBubbleTowerBcDescIt }, /* #35 Bubble Tower */
    { kCloudBcNameIt, kCloudBcTaglineIt, kCloudBcDescIt }, /* #36 Cloud */
    { kFrozoBcNameIt, kFrozoBcTaglineIt, kFrozoBcDescIt }, /* #37 Frozo */
    { kFlyingWhaleBcNameIt, kFlyingWhaleBcTaglineIt, kFlyingWhaleBcDescIt }, /* #38 Flying Whale */
    { kBombBcNameIt, kBombBcTaglineIt, kBombBcDescIt }, /* #39 Bomb */
    { kClodBcNameIt, kClodBcTaglineIt, kClodBcDescIt }, /* #40 Clod */
    { kSluggyBcNameIt, kSluggyBcTaglineIt, kSluggyBcDescIt }, /* #41 Sluggy */
    { kKingBcNameIt, kKingBcTaglineIt, kKingBcDescIt }, /* #42 King */
    { kChamberlainsBcNameIt, kChamberlainsBcTaglineIt, kChamberlainsBcDescIt }, /* #43 Chamberlains */
    { kCaptainOinkaBcNameIt, kCaptainOinkaBcTaglineIt, kCaptainOinkaBcDescIt }, /* #44 Captain Oinka */
    { kSnorkBcNameIt, kSnorkBcTaglineIt, kSnorkBcDescIt }, /* #45 Snork */
    { kSkitter2BcNameIt, kSkitter2BcTaglineIt, kSkitter2BcDescIt }, /* #46 Skitter */
    { kBlasterIIBcNameIt, kBlasterIIBcTaglineIt, kBlasterIIBcDescIt }, /* #47 Blaster II */
    { kVendOMaticBcNameIt, kVendOMaticBcTaglineIt, kVendOMaticBcDescIt }, /* #48 Vend-o-matic */
    { kFUVBcNameIt, kFUVBcTaglineIt, kFUVBcDescIt }, /* #49 FUV */
    { kTheFrolfCupBcNameIt, kTheFrolfCupBcTaglineIt, kTheFrolfCupBcDescIt }, /* #50 The Frolf Cup */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 4 case, 0x800CE1F4-0x800CE224). Fields retyped const char* using the
   same per-slot dtk data:string check. */
BottleCapEntry g_bottleCapTableGerman[50] = {
    { kScooterBcNameDe, kScooterBcTaglineDe, kScooterBcDescDe }, /* #1 Scooter */
    { kPicwickBcNameDe, kPicwickBcTaglineDe, kPicwickBcDescDe }, /* #2 Picwick */
    { kPanPan1BcNameDe, kPanPan1BcTaglineDe, kPanPan1BcDescDe }, /* #3 Pan-Pan */
    { kPanPan2BcNameDe, kPanPan2BcTaglineDe, kPanPan2BcDescDe }, /* #4 Pan-Pan */
    { kPrincessTippi1BcNameDe, kPrincessTippi1BcTaglineDe, kPrincessTippi1BcDescDe }, /* #5 Princess Tippi */
    { kPrincessTippi2BcNameDe, kPrincessTippi2BcTaglineDe, kPrincessTippi2BcDescDe }, /* #6 Princess Tippi */
    { kKosmo1BcNameDe, kKosmo1BcTaglineDe, kKosmo1BcDescDe }, /* #7 Kosmo */
    { kKosmo2BcNameDe, kKosmo2BcTaglineDe, kKosmo2BcDescDe }, /* #8 Kosmo */
    { kSirWaddlelot1BcNameDe, kSirWaddlelot1BcTaglineDe, kSirWaddlelot1BcDescDe }, /* #9 Sir Waddlelot */
    { kSirWaddlelot2BcNameDe, kSirWaddlelot2BcTaglineDe, kSirWaddlelot2BcDescDe }, /* #10 Sir Waddlelot */
    { kSparkyWhoosh1BcNameDe, kSparkyWhoosh1BcTaglineDe, kSparkyWhoosh1BcDescDe }, /* #11 Sparky & Whoosh */
    { kSparkyWhoosh2BcNameDe, kSparkyWhoosh2BcTaglineDe, kSparkyWhoosh2BcDescDe }, /* #12 Sparky & Whoosh */
    { kLunk1BcNameDe, kLunk1BcTaglineDe, kLunk1BcDescDe }, /* #13 Lunk */
    { kLunk2BcNameDe, kLunk2BcTaglineDe, kLunk2BcDescDe }, /* #14 Lunk */
    { kPappyBcNameDe, kPappyBcTaglineDe, kPappyBcDescDe }, /* #15 Pappy */
    { kPepePappyPapooBcNameDe, kPepePappyPapooBcTaglineDe, kPepePappyPapooBcDescDe }, /* #16 Pepe, Pappy & Papoo */
    { kGumbahGooBcNameDe, kGumbahGooBcTaglineDe, kGumbahGooBcDescDe }, /* #17 Gumbah-Goo */
    { kBubbleBcNameDe, kBubbleBcTaglineDe, kBubbleBcDescDe }, /* #18 Bubble */
    { kFlyBcNameDe, kFlyBcTaglineDe, kFlyBcDescDe }, /* #19 Fly */
    { kSpiderWebBcNameDe, kSpiderWebBcTaglineDe, kSpiderWebBcDescDe }, /* #20 Spider & Web */
    { kSnakeBcNameDe, kSnakeBcTaglineDe, kSnakeBcDescDe }, /* #21 Snake */
    { kDinoBirdBcNameDe, kDinoBirdBcTaglineDe, kDinoBirdBcDescDe }, /* #22 Dino-Bird */
    { kFrogLauncherBcNameDe, kFrogLauncherBcTaglineDe, kFrogLauncherBcDescDe }, /* #23 Frog Launcher */
    { kSalamanderBcNameDe, kSalamanderBcTaglineDe, kSalamanderBcDescDe }, /* #24 Salamander */
    { kBlizzardMonsterBcNameDe, kBlizzardMonsterBcTaglineDe, kBlizzardMonsterBcDescDe }, /* #25 Blizzard Monster */
    { kTinyTeesBcNameDe, kTinyTeesBcTaglineDe, kTinyTeesBcDescDe }, /* #26 Tiny Tees */
    { kChompBcNameDe, kChompBcTaglineDe, kChompBcDescDe }, /* #27 Chomp */
    { kBlackHoleBcNameDe, kBlackHoleBcTaglineDe, kBlackHoleBcDescDe }, /* #28 Black Hole */
    { kWoollyBcNameDe, kWoollyBcTaglineDe, kWoollyBcDescDe }, /* #29 Woolly */
    { kSlimiesBcNameDe, kSlimiesBcTaglineDe, kSlimiesBcDescDe }, /* #30 Slimies */
    { kDropsieBcNameDe, kDropsieBcTaglineDe, kDropsieBcDescDe }, /* #31 Dropsie */
    { kBubbleGhostBcNameDe, kBubbleGhostBcTaglineDe, kBubbleGhostBcDescDe }, /* #32 Bubble Ghost */
    { kSmushyBcNameDe, kSmushyBcTaglineDe, kSmushyBcDescDe }, /* #33 Smushy */
    { kUFOBcNameDe, kUFOBcTaglineDe, kUFOBcDescDe }, /* #34 UFO */
    { kBubbleTowerBcNameDe, kBubbleTowerBcTaglineDe, kBubbleTowerBcDescDe }, /* #35 Bubble Tower */
    { kCloudBcNameDe, kCloudBcTaglineDe, kCloudBcDescDe }, /* #36 Cloud */
    { kFrozoBcNameDe, kFrozoBcTaglineDe, kFrozoBcDescDe }, /* #37 Frozo */
    { kFlyingWhaleBcNameDe, kFlyingWhaleBcTaglineDe, kFlyingWhaleBcDescDe }, /* #38 Flying Whale */
    { kBombBcNameDe, kBombBcTaglineDe, kBombBcDescDe }, /* #39 Bomb */
    { kClodBcNameDe, kClodBcTaglineDe, kClodBcDescDe }, /* #40 Clod */
    { kSluggyBcNameDe, kSluggyBcTaglineDe, kSluggyBcDescDe }, /* #41 Sluggy */
    { kKingBcNameDe, kKingBcTaglineDe, kKingBcDescDe }, /* #42 King */
    { kChamberlainsBcNameDe, kChamberlainsBcTaglineDe, kChamberlainsBcDescDe }, /* #43 Chamberlains */
    { kCaptainOinkaBcNameDe, kCaptainOinkaBcTaglineDe, kCaptainOinkaBcDescDe }, /* #44 Captain Oinka */
    { kSnorkBcNameDe, kSnorkBcTaglineDe, kSnorkBcDescDe }, /* #45 Snork */
    { kSkitter2BcNameDe, kSkitter2BcTaglineDe, kSkitter2BcDescDe }, /* #46 Skitter */
    { kBlasterIIBcNameDe, kBlasterIIBcTaglineDe, kBlasterIIBcDescDe }, /* #47 Blaster II */
    { kVendOMaticBcNameDe, kVendOMaticBcTaglineDe, kVendOMaticBcDescDe }, /* #48 Vend-o-matic */
    { kFUVBcNameDe, kFUVBcTaglineDe, kFUVBcDescDe }, /* #49 FUV */
    { kTheFrolfCupBcNameDe, kTheFrolfCupBcTaglineDe, kTheFrolfCupBcDescDe }, /* #50 The Frolf Cup */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 1 case, 0x800CE158-0x800CE188). Fields retyped const char* using the
   same per-slot dtk data:string check. */
BottleCapEntry g_bottleCapTableEnglish[50] = {
    { kScooterBcNameEn, kScooterBcTaglineEn, kScooterBcDescEn }, /* #1 Scooter */
    { kPicwickBcNameEn, kPicwickBcTaglineEn, kPicwickBcDescEn }, /* #2 Picwick */
    { kPanPan1BcNameEn, kPanPan1BcTaglineEn, kPanPan1BcDescEn }, /* #3 Pan-Pan */
    { kPanPan2BcNameEn, kPanPan2BcTaglineEn, kPanPan2BcDescEn }, /* #4 Pan-Pan */
    { kPrincessTippi1BcNameEn, kPrincessTippi1BcTaglineEn, kPrincessTippi1BcDescEn }, /* #5 Princess Tippi */
    { kPrincessTippi2BcNameEn, kPrincessTippi2BcTaglineEn, kPrincessTippi2BcDescEn }, /* #6 Princess Tippi */
    { kKosmo1BcNameEn, kKosmo1BcTaglineEn, kKosmo1BcDescEn }, /* #7 Kosmo */
    { kKosmo2BcNameEn, kKosmo2BcTaglineEn, kKosmo2BcDescEn }, /* #8 Kosmo */
    { kSirWaddlelot1BcNameEn, kSirWaddlelot1BcTaglineEn, kSirWaddlelot1BcDescEn }, /* #9 Sir Waddlelot */
    { kSirWaddlelot2BcNameEn, kSirWaddlelot2BcTaglineEn, kSirWaddlelot2BcDescEn }, /* #10 Sir Waddlelot */
    { kSparkyWhoosh1BcNameEn, kSparkyWhoosh1BcTaglineEn, kSparkyWhoosh1BcDescEn }, /* #11 Sparky & Whoosh */
    { kSparkyWhoosh2BcNameEn, kSparkyWhoosh2BcTaglineEn, kSparkyWhoosh2BcDescEn }, /* #12 Sparky & Whoosh */
    { kLunk1BcNameEn, kLunk1BcTaglineEn, kLunk1BcDescEn }, /* #13 Lunk */
    { kLunk2BcNameEn, kLunk2BcTaglineEn, kLunk2BcDescEn }, /* #14 Lunk */
    { kPappyBcNameEn, kPappyBcTaglineEn, kPappyBcDescEn }, /* #15 Pappy */
    { kPepePappyPapooBcNameEn, kPepePappyPapooBcTaglineEn, kPepePappyPapooBcDescEn }, /* #16 Pepe, Pappy & Papoo */
    { kGumbahGooBcNameEn, kGumbahGooBcTaglineEn, kGumbahGooBcDescEn }, /* #17 Gumbah-Goo */
    { kBubbleBcNameEn, kBubbleBcTaglineEn, kBubbleBcDescEn }, /* #18 Bubble */
    { kFlyBcNameEn, kFlyBcTaglineEn, kFlyBcDescEn }, /* #19 Fly */
    { kSpiderWebBcNameEn, kSpiderWebBcTaglineEn, kSpiderWebBcDescEn }, /* #20 Spider & Web */
    { kSnakeBcNameEn, kSnakeBcTaglineEn, kSnakeBcDescEn }, /* #21 Snake */
    { kDinoBirdBcNameEn, kDinoBirdBcTaglineEn, kDinoBirdBcDescEn }, /* #22 Dino-Bird */
    { kFrogLauncherBcNameEn, kFrogLauncherBcTaglineEn, kFrogLauncherBcDescEn }, /* #23 Frog Launcher */
    { kSalamanderBcNameEn, kSalamanderBcTaglineEn, kSalamanderBcDescEn }, /* #24 Salamander */
    { kBlizzardMonsterBcNameEn, kBlizzardMonsterBcTaglineEn, kBlizzardMonsterBcDescEn }, /* #25 Blizzard Monster */
    { kTinyTeesBcNameEn, kTinyTeesBcTaglineEn, kTinyTeesBcDescEn }, /* #26 Tiny Tees */
    { kChompBcNameEn, kChompBcTaglineEn, kChompBcDescEn }, /* #27 Chomp */
    { kBlackHoleBcNameEn, kBlackHoleBcTaglineEn, kBlackHoleBcDescEn }, /* #28 Black Hole */
    { kWoollyBcNameEn, kWoollyBcTaglineEn, kWoollyBcDescEn }, /* #29 Woolly */
    { kSlimiesBcNameEn, kSlimiesBcTaglineEn, kSlimiesBcDescEn }, /* #30 Slimies */
    { kDropsieBcNameEn, kDropsieBcTaglineEn, kDropsieBcDescEn }, /* #31 Dropsie */
    { kBubbleGhostBcNameEn, kBubbleGhostBcTaglineEn, kBubbleGhostBcDescEn }, /* #32 Bubble Ghost */
    { kSmushyBcNameEn, kSmushyBcTaglineEn, kSmushyBcDescEn }, /* #33 Smushy */
    { kUFOBcNameEn, kUFOBcTaglineEn, kUFOBcDescEn }, /* #34 UFO */
    { kBubbleTowerBcNameEn, kBubbleTowerBcTaglineEn, kBubbleTowerBcDescEn }, /* #35 Bubble Tower */
    { kCloudBcNameEn, kCloudBcTaglineEn, kCloudBcDescEn }, /* #36 Cloud */
    { kFrozoBcNameEn, kFrozoBcTaglineEn, kFrozoBcDescEn }, /* #37 Frozo */
    { kFlyingWhaleBcNameEn, kFlyingWhaleBcTaglineEn, kFlyingWhaleBcDescEn }, /* #38 Flying Whale */
    { kBombBcNameEn, kBombBcTaglineEn, kBombBcDescEn }, /* #39 Bomb */
    { kClodBcNameEn, kClodBcTaglineEn, kClodBcDescEn }, /* #40 Clod */
    { kSluggyBcNameEn, kSluggyBcTaglineEn, kSluggyBcDescEn }, /* #41 Sluggy */
    { kKingBcNameEn, kKingBcTaglineEn, kKingBcDescEn }, /* #42 King */
    { kChamberlainsBcNameEn, kChamberlainsBcTaglineEn, kChamberlainsBcDescEn }, /* #43 Chamberlains */
    { kCaptainOinkaBcNameEn, kCaptainOinkaBcTaglineEn, kCaptainOinkaBcDescEn }, /* #44 Captain Oinka */
    { kSnorkBcNameEn, kSnorkBcTaglineEn, kSnorkBcDescEn }, /* #45 Snork */
    { kSkitter2BcNameEn, kSkitter2BcTaglineEn, kSkitter2BcDescEn }, /* #46 Skitter */
    { kBlasterIIBcNameEn, kBlasterIIBcTaglineEn, kBlasterIIBcDescEn }, /* #47 Blaster II */
    { kVendOMaticBcNameEn, kVendOMaticBcTaglineEn, kVendOMaticBcDescEn }, /* #48 Vend-o-matic */
    { kFUVBcNameEn, kFUVBcTaglineEn, kFUVBcDescEn }, /* #49 FUV */
    { kTheFrolfCupBcNameEn, kTheFrolfCupBcTaglineEn, kTheFrolfCupBcDescEn }, /* #50 The Frolf Cup */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 2 case, 0x800CE18C-0x800CE1BC). Fields retyped const char* using the
   same per-slot dtk data:string check. */
BottleCapEntry g_bottleCapTableSpanish[50] = {
    { kScooterBcNameEs, kScooterBcTaglineEs, kScooterBcDescEs }, /* #1 Scooter */
    { kPicwickBcNameEs, kPicwickBcTaglineEs, kPicwickBcDescEs }, /* #2 Picwick */
    { kPanPan1BcNameEs, kPanPan1BcTaglineEs, kPanPan1BcDescEs }, /* #3 Pan-Pan */
    { kPanPan2BcNameEs, kPanPan2BcTaglineEs, kPanPan2BcDescEs }, /* #4 Pan-Pan */
    { kPrincessTippi1BcNameEs, kPrincessTippi1BcTaglineEs, kPrincessTippi1BcDescEs }, /* #5 Princess Tippi */
    { kPrincessTippi2BcNameEs, kPrincessTippi2BcTaglineEs, kPrincessTippi2BcDescEs }, /* #6 Princess Tippi */
    { kKosmo1BcNameEs, kKosmo1BcTaglineEs, kKosmo1BcDescEs }, /* #7 Kosmo */
    { kKosmo2BcNameEs, kKosmo2BcTaglineEs, kKosmo2BcDescEs }, /* #8 Kosmo */
    { kSirWaddlelot1BcNameEs, kSirWaddlelot1BcTaglineEs, kSirWaddlelot1BcDescEs }, /* #9 Sir Waddlelot */
    { kSirWaddlelot2BcNameEs, kSirWaddlelot2BcTaglineEs, kSirWaddlelot2BcDescEs }, /* #10 Sir Waddlelot */
    { kSparkyWhoosh1BcNameEs, kSparkyWhoosh1BcTaglineEs, kSparkyWhoosh1BcDescEs }, /* #11 Sparky & Whoosh */
    { kSparkyWhoosh2BcNameEs, kSparkyWhoosh2BcTaglineEs, kSparkyWhoosh2BcDescEs }, /* #12 Sparky & Whoosh */
    { kLunk1BcNameEs, kLunk1BcTaglineEs, kLunk1BcDescEs }, /* #13 Lunk */
    { kLunk2BcNameEs, kLunk2BcTaglineEs, kLunk2BcDescEs }, /* #14 Lunk */
    { kPappyBcNameEs, kPappyBcTaglineEs, kPappyBcDescEs }, /* #15 Pappy */
    { kPepePappyPapooBcNameEs, kPepePappyPapooBcTaglineEs, kPepePappyPapooBcDescEs }, /* #16 Pepe, Pappy & Papoo */
    { kGumbahGooBcNameEs, kGumbahGooBcTaglineEs, kGumbahGooBcDescEs }, /* #17 Gumbah-Goo */
    { kBubbleBcNameEs, kBubbleBcTaglineEs, kBubbleBcDescEs }, /* #18 Bubble */
    { kFlyBcNameEs, kFlyBcTaglineEs, kFlyBcDescEs }, /* #19 Fly */
    { kSpiderWebBcNameEs, kSpiderWebBcTaglineEs, kSpiderWebBcDescEs }, /* #20 Spider & Web */
    { kSnakeBcNameEs, kSnakeBcTaglineEs, kSnakeBcDescEs }, /* #21 Snake */
    { kDinoBirdBcNameEs, kDinoBirdBcTaglineEs, kDinoBirdBcDescEs }, /* #22 Dino-Bird */
    { kFrogLauncherBcNameEs, kFrogLauncherBcTaglineEs, kFrogLauncherBcDescEs }, /* #23 Frog Launcher */
    { kSalamanderBcNameEs, kSalamanderBcTaglineEs, kSalamanderBcDescEs }, /* #24 Salamander */
    { kBlizzardMonsterBcNameEs, kBlizzardMonsterBcTaglineEs, kBlizzardMonsterBcDescEs }, /* #25 Blizzard Monster */
    { kTinyTeesBcNameEs, kTinyTeesBcTaglineEs, kTinyTeesBcDescEs }, /* #26 Tiny Tees */
    { kChompBcNameEs, kChompBcTaglineEs, kChompBcDescEs }, /* #27 Chomp */
    { kBlackHoleBcNameEs, kBlackHoleBcTaglineEs, kBlackHoleBcDescEs }, /* #28 Black Hole */
    { kWoollyBcNameEs, kWoollyBcTaglineEs, kWoollyBcDescEs }, /* #29 Woolly */
    { kSlimiesBcNameEs, kSlimiesBcTaglineEs, kSlimiesBcDescEs }, /* #30 Slimies */
    { kDropsieBcNameEs, kDropsieBcTaglineEs, kDropsieBcDescEs }, /* #31 Dropsie */
    { kBubbleGhostBcNameEs, kBubbleGhostBcTaglineEs, kBubbleGhostBcDescEs }, /* #32 Bubble Ghost */
    { kSmushyBcNameEs, kSmushyBcTaglineEs, kSmushyBcDescEs }, /* #33 Smushy */
    { kUFOBcNameEs, kUFOBcTaglineEs, kUFOBcDescEs }, /* #34 UFO */
    { kBubbleTowerBcNameEs, kBubbleTowerBcTaglineEs, kBubbleTowerBcDescEs }, /* #35 Bubble Tower */
    { kCloudBcNameEs, kCloudBcTaglineEs, kCloudBcDescEs }, /* #36 Cloud */
    { kFrozoBcNameEs, kFrozoBcTaglineEs, kFrozoBcDescEs }, /* #37 Frozo */
    { kFlyingWhaleBcNameEs, kFlyingWhaleBcTaglineEs, kFlyingWhaleBcDescEs }, /* #38 Flying Whale */
    { kBombBcNameEs, kBombBcTaglineEs, kBombBcDescEs }, /* #39 Bomb */
    { kClodBcNameEs, kClodBcTaglineEs, kClodBcDescEs }, /* #40 Clod */
    { kSluggyBcNameEs, kSluggyBcTaglineEs, kSluggyBcDescEs }, /* #41 Sluggy */
    { kKingBcNameEs, kKingBcTaglineEs, kKingBcDescEs }, /* #42 King */
    { kChamberlainsBcNameEs, kChamberlainsBcTaglineEs, kChamberlainsBcDescEs }, /* #43 Chamberlains */
    { kCaptainOinkaBcNameEs, kCaptainOinkaBcTaglineEs, kCaptainOinkaBcDescEs }, /* #44 Captain Oinka */
    { kSnorkBcNameEs, kSnorkBcTaglineEs, kSnorkBcDescEs }, /* #45 Snork */
    { kSkitter2BcNameEs, kSkitter2BcTaglineEs, kSkitter2BcDescEs }, /* #46 Skitter */
    { kBlasterIIBcNameEs, kBlasterIIBcTaglineEs, kBlasterIIBcDescEs }, /* #47 Blaster II */
    { kVendOMaticBcNameEs, kVendOMaticBcTaglineEs, kVendOMaticBcDescEs }, /* #48 Vend-o-matic */
    { kFUVBcNameEs, kFUVBcTaglineEs, kFUVBcDescEs }, /* #49 FUV */
    { kTheFrolfCupBcNameEs, kTheFrolfCupBcTaglineEs, kTheFrolfCupBcDescEs }, /* #50 The Frolf Cup */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 3 case, 0x800CE1C0-0x800CE1F0). Fields retyped const char* using the
   same per-slot dtk data:string check. */
BottleCapEntry g_bottleCapTableFrench[50] = {
    { kScooterBcNameFr, kScooterBcTaglineFr, kScooterBcDescFr }, /* #1 Scooter */
    { kPicwickBcNameFr, kPicwickBcTaglineFr, kPicwickBcDescFr }, /* #2 Picwick */
    { kPanPan1BcNameFr, kPanPan1BcTaglineFr, kPanPan1BcDescFr }, /* #3 Pan-Pan */
    { kPanPan2BcNameFr, kPanPan2BcTaglineFr, kPanPan2BcDescFr }, /* #4 Pan-Pan */
    { kPrincessTippi1BcNameFr, kPrincessTippi1BcTaglineFr, kPrincessTippi1BcDescFr }, /* #5 Princess Tippi */
    { kPrincessTippi2BcNameFr, kPrincessTippi2BcTaglineFr, kPrincessTippi2BcDescFr }, /* #6 Princess Tippi */
    { kKosmo1BcNameFr, kKosmo1BcTaglineFr, kKosmo1BcDescFr }, /* #7 Kosmo */
    { kKosmo2BcNameFr, kKosmo2BcTaglineFr, kKosmo2BcDescFr }, /* #8 Kosmo */
    { kSirWaddlelot1BcNameFr, kSirWaddlelot1BcTaglineFr, kSirWaddlelot1BcDescFr }, /* #9 Sir Waddlelot */
    { kSirWaddlelot2BcNameFr, kSirWaddlelot2BcTaglineFr, kSirWaddlelot2BcDescFr }, /* #10 Sir Waddlelot */
    { kSparkyWhoosh1BcNameFr, kSparkyWhoosh1BcTaglineFr, kSparkyWhoosh1BcDescFr }, /* #11 Sparky & Whoosh */
    { kSparkyWhoosh2BcNameFr, kSparkyWhoosh2BcTaglineFr, kSparkyWhoosh2BcDescFr }, /* #12 Sparky & Whoosh */
    { kLunk1BcNameFr, kLunk1BcTaglineFr, kLunk1BcDescFr }, /* #13 Lunk */
    { kLunk2BcNameFr, kLunk2BcTaglineFr, kLunk2BcDescFr }, /* #14 Lunk */
    { kPappyBcNameFr, kPappyBcTaglineFr, kPappyBcDescFr }, /* #15 Pappy */
    { kPepePappyPapooBcNameFr, kPepePappyPapooBcTaglineFr, kPepePappyPapooBcDescFr }, /* #16 Pepe, Pappy & Papoo */
    { kGumbahGooBcNameFr, kGumbahGooBcTaglineFr, kGumbahGooBcDescFr }, /* #17 Gumbah-Goo */
    { kBubbleBcNameFr, kBubbleBcTaglineFr, kBubbleBcDescFr }, /* #18 Bubble */
    { kFlyBcNameFr, kFlyBcTaglineFr, kFlyBcDescFr }, /* #19 Fly */
    { kSpiderWebBcNameFr, kSpiderWebBcTaglineFr, kSpiderWebBcDescFr }, /* #20 Spider & Web */
    { kSnakeBcNameFr, kSnakeBcTaglineFr, kSnakeBcDescFr }, /* #21 Snake */
    { kDinoBirdBcNameFr, kDinoBirdBcTaglineFr, kDinoBirdBcDescFr }, /* #22 Dino-Bird */
    { kFrogLauncherBcNameFr, kFrogLauncherBcTaglineFr, kFrogLauncherBcDescFr }, /* #23 Frog Launcher */
    { kSalamanderBcNameFr, kSalamanderBcTaglineFr, kSalamanderBcDescFr }, /* #24 Salamander */
    { kBlizzardMonsterBcNameFr, kBlizzardMonsterBcTaglineFr, kBlizzardMonsterBcDescFr }, /* #25 Blizzard Monster */
    { kTinyTeesBcNameFr, kTinyTeesBcTaglineFr, kTinyTeesBcDescFr }, /* #26 Tiny Tees */
    { kChompBcNameFr, kChompBcTaglineFr, kChompBcDescFr }, /* #27 Chomp */
    { kBlackHoleBcNameFr, kBlackHoleBcTaglineFr, kBlackHoleBcDescFr }, /* #28 Black Hole */
    { kWoollyBcNameFr, kWoollyBcTaglineFr, kWoollyBcDescFr }, /* #29 Woolly */
    { kSlimiesBcNameFr, kSlimiesBcTaglineFr, kSlimiesBcDescFr }, /* #30 Slimies */
    { kDropsieBcNameFr, kDropsieBcTaglineFr, kDropsieBcDescFr }, /* #31 Dropsie */
    { kBubbleGhostBcNameFr, kBubbleGhostBcTaglineFr, kBubbleGhostBcDescFr }, /* #32 Bubble Ghost */
    { kSmushyBcNameFr, kSmushyBcTaglineFr, kSmushyBcDescFr }, /* #33 Smushy */
    { kUFOBcNameFr, kUFOBcTaglineFr, kUFOBcDescFr }, /* #34 UFO */
    { kBubbleTowerBcNameFr, kBubbleTowerBcTaglineFr, kBubbleTowerBcDescFr }, /* #35 Bubble Tower */
    { kCloudBcNameFr, kCloudBcTaglineFr, kCloudBcDescFr }, /* #36 Cloud */
    { kFrozoBcNameFr, kFrozoBcTaglineFr, kFrozoBcDescFr }, /* #37 Frozo */
    { kFlyingWhaleBcNameFr, kFlyingWhaleBcTaglineFr, kFlyingWhaleBcDescFr }, /* #38 Flying Whale */
    { kBombBcNameFr, kBombBcTaglineFr, kBombBcDescFr }, /* #39 Bomb */
    { kClodBcNameFr, kClodBcTaglineFr, kClodBcDescFr }, /* #40 Clod */
    { kSluggyBcNameFr, kSluggyBcTaglineFr, kSluggyBcDescFr }, /* #41 Sluggy */
    { kKingBcNameFr, kKingBcTaglineFr, kKingBcDescFr }, /* #42 King */
    { kChamberlainsBcNameFr, kChamberlainsBcTaglineFr, kChamberlainsBcDescFr }, /* #43 Chamberlains */
    { kCaptainOinkaBcNameFr, kCaptainOinkaBcTaglineFr, kCaptainOinkaBcDescFr }, /* #44 Captain Oinka */
    { kSnorkBcNameFr, kSnorkBcTaglineFr, kSnorkBcDescFr }, /* #45 Snork */
    { kSkitter2BcNameFr, kSkitter2BcTaglineFr, kSkitter2BcDescFr }, /* #46 Skitter */
    { kBlasterIIBcNameFr, kBlasterIIBcTaglineFr, kBlasterIIBcDescFr }, /* #47 Blaster II */
    { kVendOMaticBcNameFr, kVendOMaticBcTaglineFr, kVendOMaticBcDescFr }, /* #48 Vend-o-matic */
    { kFUVBcNameFr, kFUVBcTaglineFr, kFUVBcDescFr }, /* #49 FUV */
    { kTheFrolfCupBcNameFr, kTheFrolfCupBcTaglineFr, kTheFrolfCupBcDescFr }, /* #50 The Frolf Cup */
};

/* Real per-language string table, sibling of the g_bottleCapTableItalian family
   (selected together by the same SetLanguageStringTables call, into
   the r13-0x7f20/g_activeStockedItemTable global) - see g_bottleCapTableItalian's own top comment
   for the full evidence. This is the language-5 case
   (0x800CE228-0x800CE258 sets this exact address). Fields retyped
   const char* using the same per-slot dtk data:string check. The other 4
   language instances below (g_stockedItemTableGerman/80251E28/80251EC8/80251F68)
   share this exact evidence - see this comment. */
StockedItemEntry g_stockedItemTableItalian[20] = {
    { kFrogFuelItemNameIt, kFrogFuelItemDescIt }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameIt, kPowerFuelItemDescIt }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameIt, kBetaRibbotinItemDescIt }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameIt, kJumpPumpItemDescIt }, /* #4  Jump-Pump */
    { kWingItemNameIt, kWingItemDescIt }, /* #5  Wing */
    { kFlyDarItemNameIt, kFlyDarItemDescIt }, /* #6  FlyDar */
    { kFrogGuardItemNameIt, kFrogGuardItemDescIt }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameIt, kSloMoMakerItemDescIt }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameIt, kSuperSpringItemDescIt }, /* #9  Super-Spring */
    { kInstaIceItemNameIt, kInstaIceItemDescIt }, /* #10 Insta-Ice */
    { kFlyByeItemNameIt, kFlyByeItemDescIt }, /* #11 Fly-Bye */
    { kFrocketItemNameIt, kJumpPumpItemDescIt }, /* #12 Frocket */
    { kScubaFrogItemNameIt, kScubaFrogItemDescIt }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameIt, kDeBouncerItemDescIt }, /* #14 De-Bouncer */
    { kPowerStarItemNameIt, kPowerStarItemDescIt }, /* #15 Power-Star */
    { kRockItemNameIt, kRockItemDescIt }, /* #16 Rock */
    { kLuckyPlaqueItemNameIt, kLuckyPlaqueItemDescIt }, /* #17 Lucky Plaque */
    { kBig10BangItemNameIt, kBig10BangItemDescIt }, /* #18 Big 10 Bang */
    { kSebastianItemNameIt, kSebastianItemDescIt }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameIt, kSluggerItemDescIt }, /* Slugger - Sluggy's frog */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0), sibling of the g_bottleCapTableItalian/g_stockedItemTableItalian families - see
   g_bottleCapTableItalian's own top comment for the full evidence (this is the
   4 case, 0x800CE1F4-0x800CE224). Fields retyped const char* using the same
   per-slot dtk data:string check. */
StockedItemEntry g_stockedItemTableGerman[20] = {
    { kFrogFuelItemNameDe, kFrogFuelItemDescDe }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameDe, kPowerFuelItemDescDe }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameDe, kBetaRibbotinItemDescDe }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameDe, kJumpPumpItemDescDe }, /* #4  Jump-Pump */
    { kWingItemNameDe, kWingItemDescDe }, /* #5  Wing */
    { kFlyDarItemNameDe, kFlyDarItemDescDe }, /* #6  FlyDar */
    { kFrogGuardItemNameDe, kFrogGuardItemDescDe }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameDe, kSloMoMakerItemDescDe }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameDe, kSuperSpringItemDescDe }, /* #9  Super-Spring */
    { kInstaIceItemNameDe, kInstaIceItemDescDe }, /* #10 Insta-Ice */
    { kFlyByeItemNameDe, kFlyByeItemDescDe }, /* #11 Fly-Bye */
    { kFrocketItemNameDe, kFrocketItemDescDe }, /* #12 Frocket */
    { kScubaFrogItemNameDe, kScubaFrogItemDescDe }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameDe, kDeBouncerItemDescDe }, /* #14 De-Bouncer */
    { kPowerStarItemNameDe, kPowerStarItemDescDe }, /* #15 Power-Star */
    { kRockItemNameDe, kRockItemDescDe }, /* #16 Rock */
    { kLuckyPlaqueItemNameDe, kLuckyPlaqueItemDescDe }, /* #17 Lucky Plaque */
    { kBig10BangItemNameDe, kBig10BangItemDescDe }, /* #18 Big 10 Bang */
    { kSebastianItemNameDe, kSebastianItemDescDe }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameDe, kSluggerItemDescDe }, /* Slugger - Sluggy's frog */
};

/* CONFIRMED (2026-09) real identity: this is the "STOCKED" item
   name+description table for the per-player item-loadout picker shown on
   the VS Mode "GET READY" screen (GAME_STATE_VS_SETUP's wizard, see
   include/game/GameState.h's state-13 comment and
   include/game/UpdateVsSetupWizard.h) - the grid a user screenshot
   this session showed with ~13 owned items + quantity badges and a
   one-line description of whichever item is highlighted (confirmed
   example seen on-screen: "Heals frogs and makes them fly farther.",
   which is exactly this table's own English item #1 description below).

   One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0), sibling of the g_bottleCapTableItalian/g_stockedItemTableItalian families - see
   g_bottleCapTableItalian's own top comment for the full evidence (this is the
   1 case, 0x800CE158-0x800CE188). Fields retyped const char* using the same
   per-slot dtk data:string check. Confirmed real accessor:
   game/ShopStateUpdate.c's UpdateShopState reads the language-selected
   copy of this exact table through the .sbss global g_activeStockedItemTable (see that
   file's own comment on g_activeStockedItemTable), indexing it `itemTabByte * 8`
   (8 bytes/entry = {name ptr, desc ptr}) to draw the highlighted item's
   name and description at 2 fixed screen positions on the Shop menu - the
   same {name, desc} pair layout confirmed here field-by-field.

   20 entries (40 fields, 2 each): entries 1-18 are real stocked items,
   entries 19-20 are a pair of named-character "pet frog" bios (not items -
   paired as {frog name, "<Rival>'s frog"} exactly matching the Bottle Cap
   roster's Picwick/#2 and Sluggy/#41, see this file's own Bottle Cap
   comment above). 5 of the 18 item names live in a separate small
   .sdata2 pool (lbl_8029F1xx, cross-language-confirmed via direct DOL
   string reads, e.g. German kFrocketItemNameDe="Frakete" wortplay confirms
   English item #12 "Frocket" = Frog+Rocket) rather than in this file's own
   big string blob - both pools are still the same real, already
   byte-matched .rodata (this Object's own byte-exact claim covers both).

   Full #1-18 identity list (English names + descriptions, address =
   the *name* pointer's own label; each is immediately followed in this
   struct by its description pointer):
     1  Frog-Fuel     (kFrogFuelItemNameEn) "Heals frogs and makes them fly farther."
     2  Power-Fuel    (kPowerFuelItemNameEn) "Doubles the energy frogs get from Frog-Fuel."
     3  Beta-Ribbotin (kBetaRibbotinItemNameEn) "Returns tired frogs to normal."
     4  Jump-Pump     (kJumpPumpItemNameEn) "Makes frogs fly further but feel tired afterward."
     5  Wing          (kWingItemNameEn) "Makes a curve tighter than usual."
     6  FlyDar        (kFlyDarItemNameEn) "Allows frogs to eat a faraway fly."
     7  Frog-Guard    (kFrogGuardItemNameEn) "Protects frogs from impact shock."
     8  Slo-Mo Maker  (kSloMoMakerItemNameEn) "Slows down the speed gauge."
     9  Super-Spring  (kSuperSpringItemNameEn) "Makes frogs hop further after landing."
     10 Insta-Ice     (kInstaIceItemNameEn) "Allows frogs to swim in lava."
     11 Fly-Bye       (kFlyByeItemNameEn) "Keeps frogs from eating flies."
     12 Frocket       (kFrocketItemNameEn) "Makes frogs fly further but feel dizzy afterward."
     13 Scuba-Frog    (kScubaFrogItemNameEn) "Allows frogs to dive in rivers and lakes."
     14 De-Bouncer    (kDeBouncerItemNameEn) "Makes frogs hop less after landing."
     15 Power-Star    (kPowerStarItemNameEn) "Makes frogs invincible."
     16 Rock          (kRockItemNameEn) "Makes frogs so heavy they don't slip."
     17 Lucky Plaque  (kLuckyPlaqueItemNameEn) "Makes frogs luckier."
     18 Big 10 Bang   (kBig10BangItemNameEn) "Makes items 10 times bigger."
     19 Sebastian     (kSebastianItemNameEn) - "Picwick's frog" (kSebastianItemDescEn), a bio not a desc
     20 Slugger       (kSluggerItemNameEn) - "Sluggy's frog" (kSluggerItemDescEn), a bio not a desc

   CONFIRMED 2026-09-05 via a real user screenshot + direct gameplay
   knowledge: item #18 "Big 10 Bang" is NOT a per-match STOCKED/consumable
   slot - the user's save has every other item stocked with a real count,
   but Big 10 Bang shows no stock count at all. Per the user: it unlocks
   after a specific story beat and is "just a story only gimmick" (all 17
   others are normal stockable/usable items) - a one-time story-progression
   unlock, not something bought/restocked like the other 17. This exactly
   matches `game/UpdateVsArenaSetupState.c`'s
   `state->stockedItemCounts[0x11]` (17 bytes, copied from lbl_802502B0+0x28,
   see that file's own struct comment) being one short of this table's 18
   real entries - the 17-slot count array covers items #1-17 only; Big 10
   Bang is real, confirmed, real-item content, just never a stockpileable
   consumable. No evidence found (in current source) of the 5 shop-counter
   "categories" this session's task described mapping onto groups of these
   18 items - `stockedItemCounts` is a single flat 17-slot count array,
   not visibly split into 5 sub-ranges; that specific claim is NOT
   confirmed and may not exist. */
StockedItemEntry g_stockedItemTableEnglish[20] = {
    { kFrogFuelItemNameEn, kFrogFuelItemDescEn }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameEn, kPowerFuelItemDescEn }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameEn, kBetaRibbotinItemDescEn }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameEn, kJumpPumpItemDescEn }, /* #4  Jump-Pump */
    { kWingItemNameEn, kWingItemDescEn }, /* #5  Wing */
    { kFlyDarItemNameEn, kFlyDarItemDescEn }, /* #6  FlyDar */
    { kFrogGuardItemNameEn, kFrogGuardItemDescEn }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameEn, kSloMoMakerItemDescEn }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameEn, kSuperSpringItemDescEn }, /* #9  Super-Spring */
    { kInstaIceItemNameEn, kInstaIceItemDescEn }, /* #10 Insta-Ice */
    { kFlyByeItemNameEn, kFlyByeItemDescEn }, /* #11 Fly-Bye */
    { kFrocketItemNameEn, kFrocketItemDescEn }, /* #12 Frocket */
    { kScubaFrogItemNameEn, kScubaFrogItemDescEn }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameEn, kDeBouncerItemDescEn }, /* #14 De-Bouncer */
    { kPowerStarItemNameEn, kPowerStarItemDescEn }, /* #15 Power-Star */
    { kRockItemNameEn, kRockItemDescEn }, /* #16 Rock */
    { kLuckyPlaqueItemNameEn, kLuckyPlaqueItemDescEn }, /* #17 Lucky Plaque */
    { kBig10BangItemNameEn, kBig10BangItemDescEn }, /* #18 Big 10 Bang */
    { kSebastianItemNameEn, kSebastianItemDescEn }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameEn, kSluggerItemDescEn }, /* Slugger - Sluggy's frog */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0), sibling of the g_bottleCapTableItalian/g_stockedItemTableItalian families - see
   g_bottleCapTableItalian's own top comment for the full evidence (this is the
   2 case, 0x800CE18C-0x800CE1BC). Fields retyped const char* using the same
   per-slot dtk data:string check. */
StockedItemEntry g_stockedItemTableSpanish[20] = {
    { kFrogFuelItemNameEs, kFrogFuelItemDescEs }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameEs, kPowerFuelItemDescEs }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameEs, kBetaRibbotinItemDescEs }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameEs, kJumpPumpItemDescEs }, /* #4  Jump-Pump */
    { kWingItemNameEs, kWingItemDescEs }, /* #5  Wing */
    { kFlyDarItemNameEs, kFlyDarItemDescEs }, /* #6  FlyDar */
    { kFrogGuardItemNameEs, kFrogGuardItemDescEs }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameEs, kSloMoMakerItemDescEs }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameEs, kSuperSpringItemDescEs }, /* #9  Super-Spring */
    { kInstaIceItemNameEs, kInstaIceItemDescEs }, /* #10 Insta-Ice */
    { kFlyByeItemNameEs, kFlyByeItemDescEs }, /* #11 Fly-Bye */
    { kFrocketItemNameEs, kFrocketItemDescEs }, /* #12 Frocket */
    { kScubaFrogItemNameEs, kScubaFrogItemDescEs }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameEs, kDeBouncerItemDescEs }, /* #14 De-Bouncer */
    { kPowerStarItemNameEs, kPowerStarItemDescEs }, /* #15 Power-Star */
    { kRockItemNameEs, kRockItemDescEs }, /* #16 Rock */
    { kLuckyPlaqueItemNameEs, kLuckyPlaqueItemDescEs }, /* #17 Lucky Plaque */
    { kBig10BangItemNameEs, kBig10BangItemDescEs }, /* #18 Big 10 Bang */
    { kSebastianItemNameEs, kSebastianItemDescEs }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameEs, kSluggerItemDescEs }, /* Slugger - Sluggy's frog */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0), sibling of the g_bottleCapTableItalian/g_stockedItemTableItalian families - see
   g_bottleCapTableItalian's own top comment for the full evidence (this is the
   3 case, 0x800CE1C0-0x800CE1F0). Fields retyped const char* using the same
   per-slot dtk data:string check. */
StockedItemEntry g_stockedItemTableFrench[20] = {
    { kFrogFuelItemNameFr, kFrogFuelItemDescFr }, /* #1  Frog-Fuel */
    { kPowerFuelItemNameFr, kPowerFuelItemDescFr }, /* #2  Power-Fuel */
    { kBetaRibbotinItemNameFr, kBetaRibbotinItemDescFr }, /* #3  Beta-Ribbotin */
    { kJumpPumpItemNameFr, kJumpPumpItemDescFr }, /* #4  Jump-Pump */
    { kWingItemNameFr, kWingItemDescFr }, /* #5  Wing */
    { kFlyDarItemNameFr, kFlyDarItemDescFr }, /* #6  FlyDar */
    { kFrogGuardItemNameFr, kFrogGuardItemDescFr }, /* #7  Frog-Guard */
    { kSloMoMakerItemNameFr, kSloMoMakerItemDescFr }, /* #8  Slo-Mo Maker */
    { kSuperSpringItemNameFr, kSuperSpringItemDescFr }, /* #9  Super-Spring */
    { kInstaIceItemNameFr, kInstaIceItemDescFr }, /* #10 Insta-Ice */
    { kFlyByeItemNameFr, kFlyByeItemDescFr }, /* #11 Fly-Bye */
    { kFrocketItemNameFr, kFrocketItemDescFr }, /* #12 Frocket */
    { kScubaFrogItemNameFr, kScubaFrogItemDescFr }, /* #13 Scuba-Frog */
    { kDeBouncerItemNameFr, kDeBouncerItemDescFr }, /* #14 De-Bouncer */
    { kPowerStarItemNameFr, kPowerStarItemDescFr }, /* #15 Power-Star */
    { kRockItemNameFr, kRockItemDescFr }, /* #16 Rock */
    { kLuckyPlaqueItemNameFr, kLuckyPlaqueItemDescFr }, /* #17 Lucky Plaque */
    { kBig10BangItemNameFr, kBig10BangItemDescFr }, /* #18 Big 10 Bang */
    { kSebastianItemNameFr, kSebastianItemDescFr }, /* Sebastian - Picwick's frog */
    { kSluggerItemNameFr, kSluggerItemDescFr }, /* Slugger - Sluggy's frog */
};

/* CONFIRMED (2026-09) real identity: this is the "select a frog" roster
   (15 playable frogs, name + one-line ability bio each) backing VS
   Arena's per-player frog-select screen - game/UpdateVsArenaSetupState.c's
   own `frogCursor[4]`/`availableFrogMask` fields cycle a per-player frog
   ID with `% 15` arithmetic (that file's own comment), exactly this
   table's real entry count. Real confirmed accessor: game/DrawAttractModeThrowMarkerBoard.c's
   Attract Mode "throw marker board" draw helper reads the
   language-selected copy of this exact table through the .sbss global
   g_activeFrogRosterTable (its `ctx->unkA == 2` case), indexing it `frogId * 8`
   (8 bytes/entry = {name ptr, desc ptr}, frogId bounds-checked to 0-14)
   to draw a per-throw-slot frog's name/description as an overlay caption
   - the same {name, desc} pair layout confirmed here field-by-field, and
   the same per-language-table convention as the sibling item table
   (g_stockedItemTableEnglish family, this file's own comment above) whose analogous
   `ctx->unkA == 1` case reads g_activeStockedItemTable the same way. The VS Arena
   frog-select screen's OWN draw call (presumably showing the same info
   while the cursor cycles) has NOT been traced to a specific caller.
   RULED OUT: GetConnectedPadSlot/GetPrevPadSlot/GetNextPadSlot (game/
   GetNextPadSlot.c, formerly fn_800C2E80/fn_800C2F00/fn_800C2F80) are
   real, now decompiled - they are plain ENTRY-screen controller/COM
   pad-slot cursor cyclers (state->pads[0..3] connectivity checks), with
   no connection to the character/frog roster or its draw calls.
   RULED OUT (2026-09-18): `fn_8007D718` is NOT an open candidate - it's
   already landed as game/DrawVsSetupWizard.c's own
   DrawVsSetupWizard (59.38%, well documented), and its own content
   (VS SETTINGS ruleset picker, ASSIGN PLAYERS join icons, 4 GET READY
   item-shop panels) confirms it is NOT the VS Arena frog-select screen's
   draw caller - a stale note here had claimed it was still open without
   checking whether that address was already resolved elsewhere. The
   real frog-select screen draw caller remains unfound.

   11 of the 15 names live in a separate small .sdata2 pool (this file's
   own extern block above, kSkitterFrogNameEn.. for the English instance) rather
   than in the big string blob - same real, already byte-matched .rodata
   split as the item table's own 5-name .sdata2 pool. Direct DOL string
   reads confirm each language's pool mirrors the same untranslated
   English proper nouns for most slots (Skitter/Slugger/Pouncer/Dipsy/
   Binky/Shakey/Atom/Flippy/Scrappy), except slot 12 ("Fly Guy") and
   slot 15 ("Pig Sty") which German/Spanish/French instead spell out as
   ordinary in-blob text for at least one of those 2 slots (e.g. German
   "Fliegentyp" for Fly Guy, German "Koben" replacing Pig Sty, Spanish
   "Chico mosca" for Fly Guy) - a real per-language difference, not a
   read error.

   Full #1-15 identity list (English names + descriptions, address = the
   *name* pointer's own label; each is immediately followed in this
   struct by its description pointer):
     1  Skitter      (kSkitterFrogNameEn) "Scooter's frog purchased during a bargain sale by the king."
     2  Sebastian    (kSebastianFrogNameEn) "A hand-crafted frog made of wicker."
     3  Slugger      (kSluggerFrogNameEn) "Sluggy's frog hates water for some reason."
     4  Pouncer      (kPouncerFrogNameEn) "Born in China, this frog loves bamboo leaves!"
     5  Dipsy        (kDipsyFrogNameEn) "Don't be fooled by this frog. She'll swim laps around you!"
     6  Li'l Lunk    (kLilLunkFrogNameEn) "This frog can handle lava with its tough exterior!"
     7  Binky        (kBinkyFrogNameEn) "This frog is small, but it does wonders in the water."
     8  Wadsworth    (kWadsworthFrogNameEn) "This mechanical frog loves oil and electricity!"
     9  Shakey       (kShakeyFrogNameEn) "This frog is a ghost, so lava won't affect it at all!"
     10 Atom         (kAtomFrogNameEn) "His antennas supposedly emit beams, but I have yet to see it."
     11 Flippy       (kFlippyFrogNameEn) "A capsule frog! Find anything good inside?!"
     12 Fly Guy      (kFlyGuyFrogNameEn) "A super frog! Better not run out of energy too fast!"
     13 Scrappy      (kScrappyFrogNameEn) "A creepy looking frog... not very pleasing to look at."
     14 King Croaky  (kKingCroakyFrogNameEn) "The king of frogs. 'Nuff said."
     15 Pig Sty      (kPigStyFrogNameEn) "It's not a pig, it's not Oinka... What is it???"

   NOT the same string instances as the item table's own #19-20 "pet frog"
   pair (Sebastian/kSebastianItemNameEn paired with "Picwick's frog"/kSebastianItemDescEn,
   and Slugger/kSluggerItemNameEn paired with "Sluggy's frog"/kSluggerItemDescEn, 2
   rows above in this file) - those describe the SAME 2 frog identities
   (#1 Skitter is Scooter's frog too, #3 Slugger is Sluggy's frog) but via
   independent, shorter owner-bio strings reused as items 19-20 of the
   STOCKED item picker, not this roster's own longer ability-bio text.

   Real per-language string table, sibling of the g_bottleCapTableItalian/g_stockedItemTableItalian
   families (selected together by the same SetLanguageStringTables
   call, into the r13-0x7ef0/g_activeFrogRosterTable global) - see g_bottleCapTableItalian's own
   top comment for the full mechanism evidence. This is the language-5
   case (0x800CE228-0x800CE258 sets this exact address). Fields retyped
   const char* using the same per-slot dtk data:string check. The other 4
   language instances below (g_frogRosterTableGerman/802520F8/80252170/802521E8)
   share this exact evidence - see this comment. */
FrogRosterEntry g_frogRosterTableItalian[15] = {
    { kSkitterFrogNameIt, kSkitterFrogBioIt }, /* Skitter */
    { kSebastianFrogNameIt, kSebastianFrogBioIt }, /* Sebastian */
    { kSluggerFrogNameIt, kSluggerFrogBioIt }, /* Slugger */
    { kPouncerFrogNameIt, kPouncerFrogBioIt }, /* Pouncer */
    { kDipsyFrogNameIt, kDipsyFrogBioIt }, /* Dipsy */
    { kLilLunkFrogNameIt, kLilLunkFrogBioIt }, /* Li'l Lunk */
    { kBinkyFrogNameIt, kBinkyFrogBioIt }, /* Binky */
    { kWadsworthFrogNameIt, kWadsworthFrogBioIt }, /* Wadsworth */
    { kShakeyFrogNameIt, kShakeyFrogBioIt }, /* Shakey */
    { kAtomFrogNameIt, kAtomFrogBioIt }, /* Atom */
    { kFlippyFrogNameIt, kFlippyFrogBioIt }, /* Flippy */
    { kFlyGuyFrogNameIt, kFlyGuyFrogBioIt }, /* Fly Guy */
    { kScrappyFrogNameIt, kScrappyFrogBioIt }, /* Scrappy */
    { kKingCroakyFrogNameIt, kKingCroakyFrogBioIt }, /* King Croaky */
    { kPigStyFrogNameIt, kPigStyFrogBioIt }, /* Pig Sty */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 4 case, 0x800CE1F4-0x800CE224). Fields retyped const char* using the
   same per-slot dtk data:string check. */
FrogRosterEntry g_frogRosterTableGerman[15] = {
    { kSkitterFrogNameDe, kSkitterFrogBioDe }, /* Skitter */
    { kSebastianFrogNameDe, kSebastianFrogBioDe }, /* Sebastian */
    { kSluggerFrogNameDe, kSluggerFrogBioDe }, /* Slugger */
    { kPouncerFrogNameDe, kPouncerFrogBioDe }, /* Pouncer */
    { kDipsyFrogNameDe, kDipsyFrogBioDe }, /* Dipsy */
    { kLilLunkFrogNameDe, kLilLunkFrogBioDe }, /* Li'l Lunk */
    { kBinkyFrogNameDe, kBinkyFrogBioDe }, /* Binky */
    { kWadsworthFrogNameDe, kWadsworthFrogBioDe }, /* Wadsworth */
    { kShakeyFrogNameDe, kShakeyFrogBioDe }, /* Shakey */
    { kAtomFrogNameDe, kAtomFrogBioDe }, /* Atom */
    { kFlippyFrogNameDe, kFlippyFrogBioDe }, /* Flippy */
    { kFlyGuyFrogNameDe, kFlyGuyFrogBioDe }, /* Fly Guy */
    { kScrappyFrogNameDe, kScrappyFrogBioDe }, /* Scrappy */
    { kKingCroakyFrogNameDe, kKingCroakyFrogBioDe }, /* King Croaky */
    { kPigStyFrogNameDe, kPigStyFrogBioDe }, /* Pig Sty */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 1 case, 0x800CE158-0x800CE188). Fields retyped const char* using the
   same per-slot dtk data:string check. */
FrogRosterEntry g_frogRosterTableEnglish[15] = {
    { kSkitterFrogNameEn, kSkitterFrogBioEn }, /* Skitter */
    { kSebastianFrogNameEn, kSebastianFrogBioEn }, /* Sebastian */
    { kSluggerFrogNameEn, kSluggerFrogBioEn }, /* Slugger */
    { kPouncerFrogNameEn, kPouncerFrogBioEn }, /* Pouncer */
    { kDipsyFrogNameEn, kDipsyFrogBioEn }, /* Dipsy */
    { kLilLunkFrogNameEn, kLilLunkFrogBioEn }, /* Li'l Lunk */
    { kBinkyFrogNameEn, kBinkyFrogBioEn }, /* Binky */
    { kWadsworthFrogNameEn, kWadsworthFrogBioEn }, /* Wadsworth */
    { kShakeyFrogNameEn, kShakeyFrogBioEn }, /* Shakey */
    { kAtomFrogNameEn, kAtomFrogBioEn }, /* Atom */
    { kFlippyFrogNameEn, kFlippyFrogBioEn }, /* Flippy */
    { kFlyGuyFrogNameEn, kFlyGuyFrogBioEn }, /* Fly Guy */
    { kScrappyFrogNameEn, kScrappyFrogBioEn }, /* Scrappy */
    { kKingCroakyFrogNameEn, kKingCroakyFrogBioEn }, /* King Croaky */
    { kPigStyFrogNameEn, kPigStyFrogBioEn }, /* Pig Sty */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 2 case, 0x800CE18C-0x800CE1BC). Fields retyped const char* using the
   same per-slot dtk data:string check. */
FrogRosterEntry g_frogRosterTableSpanish[15] = {
    { kSkitterFrogNameEs, kSkitterFrogBioEs }, /* Skitter */
    { kSebastianFrogNameEs, kSebastianFrogBioEs }, /* Sebastian */
    { kSluggerFrogNameEs, kSluggerFrogBioEs }, /* Slugger */
    { kPouncerFrogNameEs, kPouncerFrogBioEs }, /* Pouncer */
    { kDipsyFrogNameEs, kDipsyFrogBioEs }, /* Dipsy */
    { kLilLunkFrogNameEs, kLilLunkFrogBioEs }, /* Li'l Lunk */
    { kBinkyFrogNameEs, kBinkyFrogBioEs }, /* Binky */
    { kWadsworthFrogNameEs, kWadsworthFrogBioEs }, /* Wadsworth */
    { kShakeyFrogNameEs, kShakeyFrogBioEs }, /* Shakey */
    { kAtomFrogNameEs, kAtomFrogBioEs }, /* Atom */
    { kFlippyFrogNameEs, kFlippyFrogBioEs }, /* Flippy */
    { kFlyGuyFrogNameEs, kFlyGuyFrogBioEs }, /* Fly Guy */
    { kScrappyFrogNameEs, kScrappyFrogBioEs }, /* Scrappy */
    { kKingCroakyFrogNameEs, kKingCroakyFrogBioEs }, /* King Croaky */
    { kPigStyFrogNameEs, kPigStyFrogBioEs }, /* Pig Sty */
};

/* One of the 5 language instances selected by SetLanguageStringTables
   (0x800CE0F0) - see g_bottleCapTableItalian's own top comment for the full evidence
   (this is the 3 case, 0x800CE1C0-0x800CE1F0). Fields retyped const char* using the
   same per-slot dtk data:string check. */
FrogRosterEntry g_frogRosterTableFrench[15] = {
    { kSkitterFrogNameFr, kSkitterFrogBioFr }, /* Skitter */
    { kSebastianFrogNameFr, kSebastianFrogBioFr }, /* Sebastian */
    { kSluggerFrogNameFr, kSluggerFrogBioFr }, /* Slugger */
    { kPouncerFrogNameFr, kPouncerFrogBioFr }, /* Pouncer */
    { kDipsyFrogNameFr, kDipsyFrogBioFr }, /* Dipsy */
    { kLilLunkFrogNameFr, kLilLunkFrogBioFr }, /* Li'l Lunk */
    { kBinkyFrogNameFr, kBinkyFrogBioFr }, /* Binky */
    { kWadsworthFrogNameFr, kWadsworthFrogBioFr }, /* Wadsworth */
    { kShakeyFrogNameFr, kShakeyFrogBioFr }, /* Shakey */
    { kAtomFrogNameFr, kAtomFrogBioFr }, /* Atom */
    { kFlippyFrogNameFr, kFlippyFrogBioFr }, /* Flippy */
    { kFlyGuyFrogNameFr, kFlyGuyFrogBioFr }, /* Fly Guy */
    { kScrappyFrogNameFr, kScrappyFrogBioFr }, /* Scrappy */
    { kKingCroakyFrogNameFr, kKingCroakyFrogBioFr }, /* King Croaky */
    { kPigStyFrogNameFr, kPigStyFrogBioFr }, /* Pig Sty */
};
