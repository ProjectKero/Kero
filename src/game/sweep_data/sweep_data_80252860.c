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

/* Real "text window content, language 0" record - confirmed via a genuine
   DATA-to-data cross-reference (not code): this exact address is the
   `ptr0` field of one entry in `lbl_802572A0`'s `entries[21]` array
   (sweep_data_802530E8.c, a sibling file - different agent's territory,
   not edited here), whose shape is `{void* ptr0..ptr3; u8 data4[4];}` and
   which IS walked by real code: game/GetGlobalStateField.c's
   CreateTextWindow (0x800CEC48) computes
   `&lbl_802572A0 + entry*20 + language*4` (0x800CE90-0x800CECA8) to fetch
   one of 4 per-language content pointers for a text-window resource,
   confirming the real 20-byte stride and the "4 pointers = 4 language
   variants" shape. This struct is entry lbl_802572A0[0].ptr0 (language
   0/English) - the other 3 language variants for this same text-window
   slot live in the sibling sweep_data files (a separate ptr1/ptr2/ptr3 per
   entry), not here.

   Accessor search for this struct's OWN internal fields (real, exhausted,
   not "not yet looked"): full-DOL find_address_taken_refs across every
   .text/.init lis/{addi,ori} pair found no code that takes this specific
   struct's address directly - only the lbl_802572A0 data-reference above.
   No code was found walking INTO its entries[]/data[] sub-fields either
   (CreateTextWindow treats the whole resource as an opaque pointer,
   never dereferencing past it). The individual `ptr0`/`data1[N]`/`pN`/
   `bN` fields below are internally consistent (monotonically increasing
   u16 pairs suggestive of sub-item display-time or script-offset ranges,
   terminated by a shared {0x270F,0x270F}=9999,9999 sentinel plus a shared
   zero-valued `lbl_8029F420` filler pointer - same pattern repeats across
   all 9 sibling structs below) but have NO independently confirmed
   semantic meaning beyond that pattern, so they are kept generic rather
   than guessed at. The same real accessor-search result and reasoning
   applies to the 8 sibling structs below (lbl_80252AA0/80252B6C/80252D7C/
   80252DF4/80252E78/80252F20/80252FB0/80253028) - see this comment. */
struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    void* p26;
    u8 b27[4];
    void* p28;
    void* p29;
    u8 b30[4];
    void* p31;
    u8 b32[8];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    void* p42;
    u8 b43[4];
    void* p44;
    u8 b45[8];
    void* p46;
    u8 b47[8];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    void* p66;
    u8 b67[4];
    void* p68;
    u8 b69[8];
    void* p70;
    void* p71;
    u8 b72[4];
    void* p73;
    u8 b74[8];
    void* p75;
    void* p76;
    u8 b77[4];
    void* p78;
    u8 b79[8];
    void* p80;
    void* p81;
    u8 b82[4];
    void* p83;
    void* p84;
    u8 b85[4];
    void* p86;
    u8 b87[8];
    void* p88;
    u8 b89[8];
    void* p90;
    u8 b91[8];
    void* p92;
    void* p93;
    u8 b94[4];
    void* p95;
    u8 b96[8];
    void* p97;
    u8 b98[8];
    void* p99;
    void* p100;
    u8 b101[4];
    void* p102;
    u8 b103[8];
    void* p104;
    u8 b105[8];
    void* p106;
    void* p107;
    u8 b108[4];
    void* p109;
    u8 b110[8];
    void* p111;
    u8 b112[8];
    void* p113;
    void* p114;
    u8 b115[4];
    void* p116;
    void* p117;
} lbl_80252860 = {
    {0x01,0x39,0x01,0x74},
    (void*)((u8*)lbl_80158178),
    {0x00,0x00,0x00,0x00,0x01,0x7F,0x01,0xB3},
    (void*)((u8*)lbl_8015818C),
    {0x00,0x00,0x00,0x00,0x01,0xBD,0x01,0xEF},
    (void*)((u8*)lbl_801581A0),
    (void*)((u8*)lbl_801581C0),
    {0x01,0xF5,0x02,0x58},
    (void*)((u8*)lbl_801581CC),
    (void*)((u8*)lbl_801581E8),
    {0x02,0x6D,0x02,0xAA},
    (void*)((u8*)lbl_801581F8),
    {0x00,0x00,0x00,0x00,0x02,0xB9,0x03,0x13},
    (void*)((u8*)lbl_80158210),
    (void*)((u8*)lbl_8015822C),
    {0x03,0x16,0x03,0x4D},
    (void*)((u8*)lbl_80158240),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x74},
    (void*)((u8*)lbl_80158260),
    {0x00,0x00,0x00,0x00,0x03,0x76,0x03,0x90},
    (void*)((u8*)lbl_8015827C),
    {0x00,0x00,0x00,0x00,0x03,0xA3,0x03,0xCB},
    (void*)((u8*)lbl_80158288),
    {0x00,0x00,0x00,0x00,0x03,0xE2,0x04,0x1F},
    (void*)((u8*)lbl_8015829C),
    (void*)((u8*)lbl_801582B4),
    {0x04,0x25,0x04,0x71},
    (void*)((u8*)lbl_801582C8),
    (void*)((u8*)lbl_801582E8),
    {0x04,0x7C,0x04,0x8F},
    (void*)((u8*)lbl_8029F3F0),
    {0x00,0x00,0x00,0x00,0x04,0x94,0x04,0xE5},
    (void*)((u8*)lbl_801582F4),
    (void*)((u8*)lbl_80158310),
    {0x05,0x21,0x05,0x3A},
    (void*)((u8*)lbl_8029F3F8),
    {0x00,0x00,0x00,0x00,0x05,0x4B,0x05,0x98},
    (void*)((u8*)lbl_80158324),
    (void*)((u8*)lbl_80158344),
    {0x05,0xA9,0x06,0x15},
    (void*)((u8*)lbl_80158360),
    (void*)((u8*)lbl_80158380),
    {0x06,0x39,0x06,0x4B},
    (void*)((u8*)lbl_80158398),
    {0x00,0x00,0x00,0x00,0x06,0x4E,0x06,0x89},
    (void*)((u8*)lbl_801583A4),
    {0x00,0x00,0x00,0x00,0x07,0x3B,0x07,0x95},
    (void*)((u8*)lbl_801583C0),
    (void*)((u8*)lbl_801583DC),
    {0x07,0x9C,0x07,0xB3},
    (void*)((u8*)lbl_801583FC),
    {0x00,0x00,0x00,0x00,0x07,0xC5,0x08,0x03},
    (void*)((u8*)lbl_8015840C),
    {0x00,0x00,0x00,0x00,0x08,0x5E,0x08,0xBA},
    (void*)((u8*)lbl_80158424),
    (void*)((u8*)lbl_80158448),
    {0x08,0xC8,0x09,0x09},
    (void*)((u8*)lbl_80158458),
    (void*)((u8*)lbl_80158478),
    {0x09,0x11,0x09,0x5A},
    (void*)((u8*)lbl_80158484),
    {0x00,0x00,0x00,0x00,0x09,0x6D,0x09,0xA2},
    (void*)((u8*)lbl_80158498),
    {0x00,0x00,0x00,0x00,0x09,0xA5,0x09,0xD8},
    (void*)((u8*)lbl_801584B4),
    (void*)((u8*)lbl_801584D4),
    {0x09,0xDD,0x0A,0x28},
    (void*)((u8*)lbl_801584E4),
    {0x00,0x00,0x00,0x00,0x0A,0x3F,0x0A,0x91},
    (void*)((u8*)lbl_80158504),
    (void*)((u8*)lbl_80158524),
    {0x0A,0xB1,0x0B,0x1D},
    (void*)((u8*)lbl_80158538),
    {0x00,0x00,0x00,0x00,0x0B,0x1D,0x0B,0x3F},
    (void*)((u8*)lbl_8015855C),
    (void*)((u8*)lbl_80158580),
    {0x0B,0x47,0x0B,0x5C},
    (void*)((u8*)lbl_8029F400),
    {0x00,0x00,0x00,0x00,0x0B,0xEC,0x0C,0x40},
    (void*)((u8*)lbl_80158594),
    (void*)((u8*)lbl_801585A8),
    {0x0C,0x4C,0x0C,0x85},
    (void*)((u8*)lbl_8029F408),
    (void*)((u8*)lbl_801585B8),
    {0x0C,0xB7,0x0D,0x02},
    (void*)((u8*)lbl_801585D8),
    {0x00,0x00,0x00,0x00,0x0D,0x14,0x0D,0x38},
    (void*)((u8*)lbl_801585F4),
    {0x00,0x00,0x00,0x00,0x0D,0x4E,0x0D,0x98},
    (void*)((u8*)lbl_80158604),
    {0x00,0x00,0x00,0x00,0x0D,0xA1,0x0D,0xFA},
    (void*)((u8*)lbl_80158620),
    (void*)((u8*)lbl_80158640),
    {0x0E,0x08,0x0E,0x4D},
    (void*)((u8*)lbl_80158650),
    {0x00,0x00,0x00,0x00,0x0E,0x60,0x0E,0x81},
    (void*)((u8*)lbl_8015866C),
    {0x00,0x00,0x00,0x00,0x0E,0x86,0x0E,0xFB},
    (void*)((u8*)lbl_80158680),
    (void*)((u8*)lbl_801586A0),
    {0x0E,0xFF,0x0F,0x23},
    (void*)((u8*)lbl_801586BC),
    {0x00,0x00,0x00,0x00,0x0F,0x3A,0x0F,0x50},
    (void*)((u8*)lbl_8029F410),
    {0x00,0x00,0x00,0x00,0x10,0xDB,0x11,0x29},
    (void*)((u8*)lbl_801586CC),
    (void*)((u8*)lbl_801586EC),
    {0x11,0x62,0x11,0x80},
    (void*)((u8*)lbl_8029F418),
    {0x00,0x00,0x00,0x00,0x11,0xD4,0x11,0xEF},
    (void*)((u8*)lbl_801586F8),
    {0x00,0x00,0x00,0x00,0x11,0xF7,0x12,0x32},
    (void*)((u8*)lbl_80158708),
    (void*)((u8*)lbl_80158724),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[2].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
} lbl_80252AA0 = {
    {0x00,0x2C,0x00,0x51},
    (void*)((u8*)lbl_80158740),
    {0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x8D},
    (void*)((u8*)lbl_80158750),
    (void*)((u8*)lbl_80158764),
    {0x00,0x94,0x00,0xF0},
    (void*)((u8*)lbl_80158778),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x3D},
    (void*)((u8*)lbl_80158794),
    (void*)((u8*)lbl_801587B4),
    {0x01,0x50,0x01,0xA0},
    (void*)((u8*)lbl_801587C8),
    {0x00,0x00,0x00,0x00,0x01,0xA4,0x01,0xC5},
    (void*)((u8*)lbl_801587E8),
    {0x00,0x00,0x00,0x00,0x01,0xCB,0x01,0xFD},
    (void*)((u8*)lbl_801587F8),
    {0x00,0x00,0x00,0x00,0x02,0x07,0x02,0x28},
    (void*)((u8*)lbl_80158814),
    {0x00,0x00,0x00,0x00,0x02,0x32,0x02,0x4A},
    (void*)((u8*)lbl_80158828),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0xA6},
    (void*)((u8*)lbl_80158838),
    {0x00,0x00,0x00,0x00,0x02,0xAA,0x02,0xCF},
    (void*)((u8*)lbl_80158850),
    {0x00,0x00,0x00,0x00,0x02,0xCF,0x02,0xEA},
    (void*)((u8*)lbl_8029F424),
    {0x00,0x00,0x00,0x00,0x02,0xEE,0x03,0x18},
    (void*)((u8*)lbl_80158864),
    {0x00,0x00,0x00,0x00,0x03,0x28,0x03,0x46},
    (void*)((u8*)lbl_8015887C),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x85},
    (void*)((u8*)lbl_80158890),
    (void*)((u8*)lbl_801588AC),
    {0x03,0x8D,0x03,0xA3},
    (void*)((u8*)lbl_8029F42C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[1].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    u8 b49[8];
    void* p50;
    u8 b51[8];
    void* p52;
    u8 b53[8];
    void* p54;
    u8 b55[8];
    void* p56;
    u8 b57[8];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    u8 b66[8];
    void* p67;
    u8 b68[8];
    void* p69;
    u8 b70[8];
    void* p71;
    u8 b72[8];
    void* p73;
    u8 b74[8];
    void* p75;
    u8 b76[8];
    void* p77;
    u8 b78[8];
    void* p79;
    void* p80;
    u8 b81[4];
    void* p82;
    u8 b83[8];
    void* p84;
    u8 b85[8];
    void* p86;
    u8 b87[8];
    void* p88;
    u8 b89[8];
    void* p90;
    u8 b91[8];
    void* p92;
    u8 b93[8];
    void* p94;
    u8 b95[8];
    void* p96;
    u8 b97[8];
    void* p98;
    void* p99;
} lbl_80252B6C = {
    {0x00,0x23,0x00,0x5A},
    (void*)((u8*)lbl_801588C0),
    {0x00,0x00,0x00,0x00,0x00,0x62,0x00,0x7F},
    (void*)((u8*)lbl_801588D4),
    {0x00,0x00,0x00,0x00,0x00,0x84,0x00,0xD8},
    (void*)((u8*)lbl_801588E0),
    (void*)((u8*)lbl_80158900),
    {0x00,0xE8,0x01,0x0C},
    (void*)((u8*)lbl_80158918),
    (void*)((u8*)lbl_8029F434),
    {0x01,0x25,0x01,0x8F},
    (void*)((u8*)lbl_80158928),
    (void*)((u8*)lbl_80158944),
    {0x01,0x93,0x01,0xB1},
    (void*)((u8*)lbl_8015895C),
    {0x00,0x00,0x00,0x00,0x01,0xD0,0x02,0x14},
    (void*)((u8*)lbl_80158968),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x45},
    (void*)((u8*)lbl_80158988),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0xB2},
    (void*)((u8*)lbl_80158998),
    (void*)((u8*)lbl_801589B8),
    {0x02,0xD2,0x02,0xFC},
    (void*)((u8*)lbl_801589E0),
    {0x00,0x00,0x00,0x00,0x03,0x02,0x03,0x22},
    (void*)((u8*)lbl_801589F4),
    {0x00,0x00,0x00,0x00,0x03,0x9F,0x03,0xCC},
    (void*)((u8*)lbl_8029F43C),
    {0x00,0x00,0x00,0x00,0x04,0x4E,0x04,0x86},
    (void*)((u8*)lbl_80158A00),
    {0x00,0x00,0x00,0x00,0x04,0x95,0x05,0x04},
    (void*)((u8*)lbl_80158A14),
    (void*)((u8*)lbl_80158A2C),
    {0x05,0x13,0x05,0x34},
    (void*)((u8*)lbl_80158A4C),
    {0x00,0x00,0x00,0x00,0x05,0x46,0x05,0xB6},
    (void*)((u8*)lbl_80158A5C),
    (void*)((u8*)lbl_80158A84),
    {0x06,0x15,0x06,0x5F},
    (void*)((u8*)lbl_8029F444),
    (void*)((u8*)lbl_80158AA8),
    {0x06,0x69,0x06,0xFD},
    (void*)((u8*)lbl_80158AC4),
    {0x00,0x00,0x00,0x00,0x07,0xCC,0x08,0x08},
    (void*)((u8*)lbl_80158AD4),
    (void*)((u8*)lbl_8029F44C),
    {0x08,0x1F,0x08,0x39},
    (void*)((u8*)lbl_80158AF4),
    {0x00,0x00,0x00,0x00,0x08,0x4F,0x08,0x85},
    (void*)((u8*)lbl_80158B00),
    {0x00,0x00,0x00,0x00,0x08,0x9C,0x08,0xD5},
    (void*)((u8*)lbl_80158B20),
    {0x00,0x00,0x00,0x00,0x08,0xE0,0x09,0x1E},
    (void*)((u8*)lbl_80158B44),
    {0x00,0x00,0x00,0x00,0x09,0x1E,0x09,0x69},
    (void*)((u8*)lbl_80158B70),
    {0x00,0x00,0x00,0x00,0x09,0x85,0x09,0xF3},
    (void*)((u8*)lbl_80158B94),
    (void*)((u8*)lbl_80158BB4),
    {0x0A,0x00,0x0A,0x38},
    (void*)((u8*)lbl_80158BD4),
    {0x00,0x00,0x00,0x00,0x0A,0x3E,0x0A,0x70},
    (void*)((u8*)lbl_80158BF0),
    {0x00,0x00,0x00,0x00,0x0A,0xA5,0x0A,0xCA},
    (void*)((u8*)lbl_80158C04),
    {0x00,0x00,0x00,0x00,0x0A,0xD0,0x0A,0xEE},
    (void*)((u8*)lbl_80158C14),
    {0x00,0x00,0x00,0x00,0x0A,0xF1,0x0B,0x1B},
    (void*)((u8*)lbl_80158C20),
    {0x00,0x00,0x00,0x00,0x0B,0x22,0x0B,0x4F},
    (void*)((u8*)lbl_80158C34),
    {0x00,0x00,0x00,0x00,0x0B,0x82,0x0B,0x9D},
    (void*)((u8*)lbl_80158C50),
    {0x00,0x00,0x00,0x00,0x0B,0xAF,0x0B,0xD4},
    (void*)((u8*)lbl_80158C5C),
    {0x00,0x00,0x00,0x00,0x0B,0xDC,0x0B,0xFE},
    (void*)((u8*)lbl_80158C78),
    {0x00,0x00,0x00,0x00,0x0C,0x0D,0x0C,0x42},
    (void*)((u8*)lbl_80158C94),
    (void*)((u8*)lbl_80158CA8),
    {0x0C,0x48,0x0C,0x76},
    (void*)((u8*)lbl_80158CC4),
    {0x00,0x00,0x00,0x00,0x0C,0x8A,0x0C,0xAC},
    (void*)((u8*)lbl_80158CE0),
    {0x00,0x00,0x00,0x00,0x0C,0xB2,0x0C,0xDF},
    (void*)((u8*)lbl_8029F454),
    {0x00,0x00,0x00,0x00,0x0D,0x11,0x0D,0x4C},
    (void*)((u8*)lbl_80158CF4),
    {0x00,0x00,0x00,0x00,0x0D,0x50,0x0D,0x91},
    (void*)((u8*)lbl_80158D18),
    {0x00,0x00,0x00,0x00,0x0D,0x99,0x0D,0xD1},
    (void*)((u8*)lbl_80158D30),
    {0x00,0x00,0x00,0x00,0x0D,0xE6,0x0E,0x16},
    (void*)((u8*)lbl_80158D4C),
    {0x00,0x00,0x00,0x00,0x0E,0x32,0x0E,0x63},
    (void*)((u8*)lbl_80158D5C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[3].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
    struct {
        void* ptr0;
        u8 data1[8];
    } entries[9];
    void* p20;
    void* p21;
} lbl_80252D7C = {
    {0x01,0x39,0x01,0x4D},
    {
        { (void*)((u8*)lbl_8029F45C), {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xB1} },
        { (void*)((u8*)lbl_8029F460), {0x00,0x00,0x00,0x00,0x01,0xC8,0x01,0xF7} },
        { (void*)((u8*)lbl_80158D74), {0x00,0x00,0x00,0x00,0x02,0x17,0x02,0x28} },
        { (void*)((u8*)lbl_8029F468), {0x00,0x00,0x00,0x00,0x02,0x3F,0x02,0x90} },
        { (void*)((u8*)lbl_80158D90), {0x00,0x00,0x00,0x00,0x02,0xB0,0x02,0xCA} },
        { (void*)((u8*)lbl_8029F470), {0x00,0x00,0x00,0x00,0x02,0xE8,0x03,0x1B} },
        { (void*)((u8*)lbl_80158DA8), {0x00,0x00,0x00,0x00,0x03,0x53,0x03,0x70} },
        { (void*)((u8*)lbl_80158DC8), {0x00,0x00,0x00,0x00,0x03,0x99,0x03,0xCC} },
        { (void*)((u8*)lbl_80158DD8), {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F} },
    },
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420),
};

struct {
    u8 b1[4];
/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[4].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
    struct {
        void* ptr0;
        u8 data1[8];
    } entries[10];
    void* p22;
    void* p23;
} lbl_80252DF4 = {
    {0x01,0x3D,0x01,0x54},
    {
        { (void*)((u8*)lbl_8029F45C), {0x00,0x00,0x00,0x00,0x01,0xA3,0x01,0xF7} },
        { (void*)((u8*)lbl_80158DE8), {0x00,0x00,0x00,0x00,0x02,0x70,0x02,0xA5} },
        { (void*)((u8*)lbl_80158E04), {0x00,0x00,0x00,0x00,0x02,0xB4,0x02,0xD1} },
        { (void*)((u8*)lbl_80158E1C), {0x00,0x00,0x00,0x00,0x02,0xE1,0x03,0x08} },
        { (void*)((u8*)lbl_80158E30), {0x00,0x00,0x00,0x00,0x03,0xC8,0x03,0xDE} },
        { (void*)((u8*)lbl_8029F478), {0x00,0x00,0x00,0x00,0x04,0x07,0x04,0x26} },
        { (void*)((u8*)lbl_80158E44), {0x00,0x00,0x00,0x00,0x04,0x4A,0x04,0x77} },
        { (void*)((u8*)lbl_80158E5C), {0x00,0x00,0x00,0x00,0x04,0x87,0x04,0xA6} },
        { (void*)((u8*)lbl_80158E6C), {0x00,0x00,0x00,0x00,0x04,0xCF,0x04,0xED} },
        { (void*)((u8*)lbl_80158E7C), {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F} },
    },
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420),
};

struct {
    u8 b1[4];
/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[9].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
    struct {
        void* ptr0;
        u8 data1[8];
    } entries[3];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    u8 b18[8];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
} lbl_80252E78 = {
    {0x01,0x89,0x01,0xBD},
    {
        { (void*)((u8*)lbl_80158E88), {0x00,0x00,0x00,0x00,0x01,0xDE,0x01,0xFE} },
        { (void*)((u8*)lbl_80158EA0), {0x00,0x00,0x00,0x00,0x02,0x20,0x02,0x39} },
        { (void*)((u8*)lbl_8029F47C), {0x00,0x00,0x00,0x00,0x02,0x85,0x02,0xC2} },
    },
    (void*)((u8*)lbl_80158EC0),
    (void*)((u8*)lbl_80158ED8),
    {0x02,0xDD,0x03,0x11},
    (void*)((u8*)lbl_80158EEC),
    (void*)((u8*)lbl_80158F08),
    {0x03,0x1B,0x03,0x90},
    (void*)((u8*)lbl_80158F14),
    (void*)((u8*)lbl_80158F34),
    {0x03,0xA3,0x03,0xD3},
    (void*)((u8*)lbl_80158F58),
    {0x00,0x00,0x00,0x00,0x03,0xE4,0x04,0x1B},
    (void*)((u8*)lbl_80158F68),
    (void*)((u8*)lbl_80158F84),
    {0x04,0x1B,0x04,0x43},
    (void*)((u8*)lbl_80158FA0),
    {0x00,0x00,0x00,0x00,0x04,0x58,0x04,0x8B},
    (void*)((u8*)lbl_80158FB4),
    {0x00,0x00,0x00,0x00,0x04,0x8F,0x04,0xC6},
    (void*)((u8*)lbl_80158FD4),
    {0x00,0x00,0x00,0x00,0x04,0xF6,0x05,0x38},
    (void*)((u8*)lbl_80158FF4),
    {0x00,0x00,0x00,0x00,0x05,0x87,0x05,0xD0},
    (void*)((u8*)lbl_80159000),
    (void*)((u8*)lbl_8015900C),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420),
};

struct {
    u8 b1[4];
/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[10].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
    struct {
        void* ptr0;
        u8 data1[8];
    } entries[3];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    void* p27;
} lbl_80252F20 = {
    {0x01,0x43,0x01,0x62},
    {
        { (void*)((u8*)lbl_80159020), {0x00,0x00,0x00,0x00,0x01,0x7B,0x01,0x98} },
        { (void*)((u8*)lbl_8015902C), {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xCB} },
        { (void*)((u8*)lbl_80159044), {0x00,0x00,0x00,0x00,0x02,0x13,0x02,0x59} },
    },
    (void*)((u8*)lbl_8015905C),
    (void*)((u8*)lbl_8015907C),
    {0x02,0x67,0x02,0xA4},
    (void*)((u8*)lbl_80159088),
    {0x00,0x00,0x00,0x00,0x02,0xAF,0x02,0xE5},
    (void*)((u8*)lbl_8015909C),
    {0x00,0x00,0x00,0x00,0x03,0x00,0x03,0x45},
    (void*)((u8*)lbl_801590B4),
    {0x00,0x00,0x00,0x00,0x03,0x4C,0x03,0x9D},
    (void*)((u8*)lbl_801590C8),
    (void*)((u8*)lbl_801590E4),
    {0x03,0xBC,0x03,0xE1},
    (void*)((u8*)lbl_801590F8),
    {0x00,0x00,0x00,0x00,0x04,0x1F,0x04,0x45},
    (void*)((u8*)lbl_80159110),
    {0x00,0x00,0x00,0x00,0x04,0x48,0x04,0x88},
    (void*)((u8*)lbl_80159124),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420),
};

struct {
    u8 b1[4];
/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[5].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
    struct {
        void* ptr0;
        u8 data1[8];
    } entries[3];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
} lbl_80252FB0 = {
    {0x01,0x36,0x01,0x4F},
    {
        { (void*)((u8*)lbl_8029F45C), {0x00,0x00,0x00,0x00,0x01,0x68,0x01,0xA0} },
        { (void*)((u8*)lbl_80159140), {0x00,0x00,0x00,0x00,0x01,0xB3,0x01,0xCF} },
        { (void*)((u8*)lbl_8029F484), {0x00,0x00,0x00,0x00,0x01,0xD8,0x02,0x1D} },
    },
    (void*)((u8*)lbl_80159154),
    (void*)((u8*)lbl_80159174),
    {0x02,0x39,0x02,0x73},
    (void*)((u8*)lbl_80159188),
    {0x00,0x00,0x00,0x00,0x02,0x95,0x02,0xAD},
    (void*)((u8*)lbl_8029F48C),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x02,0xF8},
    (void*)((u8*)lbl_801591A4),
    {0x00,0x00,0x00,0x00,0x03,0x4A,0x03,0x8A},
    (void*)((u8*)lbl_801591B8),
    {0x00,0x00,0x00,0x00,0x04,0x54,0x04,0x84},
    (void*)((u8*)lbl_801591C8),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420),
};

/* Same "text window content, language 0" role and same exhausted accessor
   search as lbl_80252860's own top comment above - real DATA cross-
   reference confirmed via lbl_802572A0[6].ptr0 in sweep_data_802530E8.c,
   itself walked by the code-confirmed CreateTextWindow
   (0x800CEC48, game/GetGlobalStateField.c). No code found accessing this
   struct's own fields directly. */
struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    u8 b34[8];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
} lbl_80253028 = {
    {0x01,0x39,0x01,0x51},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0x74,0x01,0x99},
    (void*)((u8*)lbl_801591E8),
    {0x00,0x00,0x00,0x00,0x01,0xAB,0x01,0xEF},
    (void*)((u8*)lbl_801591FC),
    (void*)((u8*)lbl_80159218),
    {0x01,0xF9,0x02,0x10},
    (void*)((u8*)lbl_8029F3F0),
    {0x00,0x00,0x00,0x00,0x02,0x21,0x02,0x3C},
    (void*)((u8*)lbl_80159228),
    {0x00,0x00,0x00,0x00,0x02,0x3F,0x02,0x54},
    (void*)((u8*)lbl_8029F48C),
    {0x00,0x00,0x00,0x00,0x02,0x57,0x02,0x90},
    (void*)((u8*)lbl_80159238),
    {0x00,0x00,0x00,0x00,0x02,0x90,0x02,0xED},
    (void*)((u8*)lbl_8015925C),
    (void*)((u8*)lbl_8015927C),
    {0x02,0xF0,0x03,0x5C},
    (void*)((u8*)lbl_80159294),
    (void*)((u8*)lbl_801592B0),
    {0x03,0x65,0x03,0xBA},
    (void*)((u8*)lbl_801592D4),
    (void*)((u8*)lbl_8029F494),
    {0x03,0xCE,0x04,0x0C},
    (void*)((u8*)lbl_801592F4),
    {0x00,0x00,0x00,0x00,0x04,0x17,0x04,0x39},
    (void*)((u8*)lbl_80159314),
    {0x00,0x00,0x00,0x00,0x04,0x51,0x04,0x70},
    (void*)((u8*)lbl_8029F49C),
    (void*)((u8*)lbl_80159330),
    {0x04,0x9B,0x04,0xBB},
    (void*)((u8*)lbl_80159340),
    {0x00,0x00,0x00,0x00,0x04,0xBE,0x04,0xE6},
    (void*)((u8*)lbl_8015934C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};
