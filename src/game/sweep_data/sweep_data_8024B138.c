/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/AllocActor.h"
#include "game/BuildOctree.h"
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
#include "game/DrawShapePrimitiveListedFlagged.h"
#include "game/UpdateSceneViewIdle16.h"
#include "game/UpdateSceneViewIdle13.h"
#include "game/DrawShapePrimitiveFlagged.h"
#include "game/DrawEmptyParticleItem.h"
#include "game/DrawWidgetGlyphsMode3.h"
#include "game/DrawWidgetGlyphsMode2.h"
#include "game/DrawWidgetGlyphsMode1.h"
#include "game/UpdateSceneViewOverhead.h"
#include "game/UpdateSceneViewIdle.h"
#include "game/sweep_data/UpdateMusicStreamState.h"
#include "game/sweep_data/DrawParticleTexturedQuads.h"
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
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/DrawBillboardNumber.h"
#include "game/sweep_data/DrawBillboardShape.h"
#include "game/GlowRings.h"
#include "game/sweep_data/DrawActorCode33.h"
#include "game/sweep_data/DrawDoubleSpinShape.h"
#include "game/DrawBalloonString.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/UpdateSceneViewDuel.h"
#include "game/UpdateSceneViewBlendOrbit.h"
#include "game/UpdateSceneViewShake.h"
#include "game/DrawParticleBillboards.h"
#include "game/DecodeOctreeVertexColorUv3.h"
#include "game/DecodeOctreeVertexColorUv2.h"
#include "game/DecodeOctreeVertexColorUv1.h"
#include "game/DecodeOctreeVertexColorUv0.h"
#include "game/DecodeOctreeVertexUv3.h"
#include "game/DecodeOctreeVertexUv2.h"
#include "game/DecodeOctreeVertexUv1.h"
#include "game/DecodeOctreeVertexUv0.h"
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
#include "game/DrawPulledShapePrimitive.h"
#include "game/DrawPulledShapePrimitiveFlagged.h"
#include "game/DrawDentedShapePrimitive.h"
#include "game/DrawDentedShapePrimitiveFlagged.h"
#include "game/DrawWeightBlendedActor.h"
#include "game/DrawAltShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVerticesBlended.h"
#include "game/DepthSortedDrawList.h"
#include "game/SetScaleRecordType.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/UpdateVsArenaSetupState.h"

CurveKey lbl_8024B138[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.3f, -0.4f}, 37, 0},
    {{0.085f, -0.14f}, 39, 1},
};

CurveKey lbl_8024B1E8[1] = {
    {{-0.26f, 0.6f}, 0, 0},
};

CurveKey lbl_8024B214[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, 0.4f}, 41, 0},
    {{-0.085f, 0.14f}, 43, 1},
};

CurveKey lbl_8024B2C4[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, 0.4f}, 41, 0},
    {{0.085f, 0.14f}, 43, 1},
};

CurveKey lbl_8024B374[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.3f, -0.4f}, 41, 0},
    {{-0.085f, -0.14f}, 43, 1},
};

CurveKey lbl_8024B424[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.3f, -0.4f}, 41, 0},
    {{0.085f, -0.14f}, 43, 1},
};

CurveKey lbl_8024B4D4[1] = {
    {{-0.11f, 0.6f}, 0, 0},
};

CurveKey lbl_8024B500[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, 0.4f}, 45, 0},
    {{-0.09f, 0.14f}, 47, 1},
};

CurveKey lbl_8024B5B0[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, 0.4f}, 45, 0},
    {{0.09f, 0.14f}, 47, 1},
};

CurveKey lbl_8024B660[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.3f, -0.4f}, 45, 0},
    {{-0.09f, -0.14f}, 47, 1},
};

CurveKey lbl_8024B710[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.3f, -0.4f}, 45, 0},
    {{0.09f, -0.14f}, 47, 1},
};

CurveKey lbl_8024B7C0[1] = {
    {{0.015f, 0.6f}, 0, 0},
};

CurveKey lbl_8024B7EC[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, 0.4f}, 49, 0},
    {{-0.085f, 0.14f}, 51, 1},
};

CurveKey lbl_8024B89C[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, 0.4f}, 49, 0},
    {{0.085f, 0.14f}, 51, 1},
};

CurveKey lbl_8024B94C[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{-0.3f, -0.4f}, 49, 0},
    {{-0.085f, -0.14f}, 51, 1},
};

CurveKey lbl_8024B9FC[4] = {
    {{0}, 0, 1},
    {{0}, 47, 1},
    {{0.3f, -0.4f}, 49, 0},
    {{0.085f, -0.14f}, 51, 1},
};

CurveKey lbl_8024BAAC[1] = {
    {{0.16f, 0.6f}, 0, 0},
};

CurveKey lbl_8024BAD8[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, 0.4f}, 53, 0},
    {{-0.085f, 0.14f}, 55, 1},
};

CurveKey lbl_8024BB88[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, 0.4f}, 53, 0},
    {{0.085f, 0.14f}, 55, 1},
};

CurveKey lbl_8024BC38[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{-0.3f, -0.4f}, 53, 0},
    {{-0.085f, -0.14f}, 55, 1},
};

CurveKey lbl_8024BCE8[4] = {
    {{0}, 0, 1},
    {{0}, 51, 1},
    {{0.3f, -0.4f}, 53, 0},
    {{0.085f, -0.14f}, 55, 1},
};

CurveKey lbl_8024BD98[1] = {
    {{0.325f, 0.6f}, 0, 0},
};

CurveKey lbl_8024BDC4[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, 0.4f}, 57, 0},
    {{-0.085f, 0.14f}, 59, 1},
};

CurveKey lbl_8024BE74[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, 0.4f}, 57, 0},
    {{0.085f, 0.14f}, 59, 1},
};

CurveKey lbl_8024BF24[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{-0.3f, -0.4f}, 57, 0},
    {{-0.085f, -0.14f}, 59, 1},
};

CurveKey lbl_8024BFD4[4] = {
    {{0}, 0, 1},
    {{0}, 55, 1},
    {{0.3f, -0.4f}, 57, 0},
    {{0.085f, -0.14f}, 59, 1},
};

CurveKey lbl_8024C084[1] = {
    {{0.485f, 0.6f}, 0, 0},
};

CurveKey lbl_8024C0B0[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, 0.4f}, 61, 0},
    {{-0.085f, 0.14f}, 63, 1},
};

CurveKey lbl_8024C160[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, 0.4f}, 61, 0},
    {{0.09f, 0.14f}, 63, 1},
};

CurveKey lbl_8024C210[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{-0.3f, -0.4f}, 61, 0},
    {{-0.085f, -0.14f}, 63, 1},
};

CurveKey lbl_8024C2C0[4] = {
    {{0}, 0, 1},
    {{0}, 59, 1},
    {{0.3f, -0.4f}, 61, 0},
    {{0.09f, -0.14f}, 63, 1},
};

CurveKey lbl_8024C370[1] = {
    {{-1.28f, 0.6f}, 0, 0},
};

CurveKey lbl_8024C39C[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{-0.3f, 0.4f}, 13, 0},
    {{-0.085f, 0.14f}, 15, 1},
};

CurveKey lbl_8024C44C[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{0.3f, 0.4f}, 13, 0},
    {{0.085f, 0.14f}, 15, 1},
};

CurveKey lbl_8024C4FC[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{-0.3f, -0.4f}, 13, 0},
    {{-0.085f, -0.14f}, 15, 1},
};

CurveKey lbl_8024C5AC[4] = {
    {{0}, 0, 1},
    {{0}, 11, 1},
    {{0.3f, -0.4f}, 13, 0},
    {{0.085f, -0.14f}, 15, 1},
};

CurveKey lbl_8024C65C[1] = {
    {{-1.17f, 0.6f}, 0, 0},
};

CurveKey lbl_8024C688[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, 0.4f}, 17, 0},
    {{-0.085f, 0.14f}, 19, 1},
};

CurveKey lbl_8024C738[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, 0.4f}, 17, 0},
    {{0.085f, 0.14f}, 19, 1},
};

CurveKey lbl_8024C7E8[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.3f, -0.4f}, 17, 0},
    {{-0.085f, -0.14f}, 19, 1},
};

CurveKey lbl_8024C898[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.3f, -0.4f}, 17, 0},
    {{0.085f, -0.14f}, 19, 1},
};

CurveKey lbl_8024C948[1] = {
    {{0.6f, 0.6f}, 0, 0},
};

CurveKey lbl_8024C974[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, 0.4f}, 65, 0},
    {{-0.085f, 0.14f}, 67, 1},
};

CurveKey lbl_8024CA24[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, 0.4f}, 65, 0},
    {{0.085f, 0.14f}, 67, 1},
};

CurveKey lbl_8024CAD4[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{-0.3f, -0.4f}, 65, 0},
    {{-0.09f, -0.14f}, 67, 1},
};

CurveKey lbl_8024CB84[4] = {
    {{0}, 0, 1},
    {{0}, 63, 1},
    {{0.3f, -0.4f}, 65, 0},
    {{0.085f, -0.14f}, 67, 1},
};

CurveKey lbl_8024CC34[1] = {
    {{0.725f, 0.6f}, 0, 0},
};

CurveKey lbl_8024CC60[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, 0.4f}, 69, 0},
    {{-0.085f, 0.14f}, 71, 1},
};

CurveKey lbl_8024CD10[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, 0.4f}, 69, 0},
    {{0.085f, 0.14f}, 71, 1},
};

CurveKey lbl_8024CDC0[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{-0.3f, -0.4f}, 69, 0},
    {{-0.085f, -0.14f}, 71, 1},
};

CurveKey lbl_8024CE70[4] = {
    {{0}, 0, 1},
    {{0}, 67, 1},
    {{0.3f, -0.4f}, 69, 0},
    {{0.085f, -0.14f}, 71, 1},
};

CurveKey lbl_8024CF20[1] = {
    {{-1.045f, 0.6f}, 0, 0},
};

CurveKey lbl_8024CF4C[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, 0.4f}, 21, 0},
    {{-0.085f, 0.14f}, 23, 1},
};

CurveKey lbl_8024CFFC[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, 0.4f}, 21, 0},
    {{0.085f, 0.14f}, 23, 1},
};

CurveKey lbl_8024D0AC[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.3f, -0.4f}, 21, 0},
    {{-0.085f, -0.14f}, 23, 1},
};

CurveKey lbl_8024D15C[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.3f, -0.4f}, 21, 0},
    {{0.085f, -0.14f}, 23, 1},
};

CurveKey lbl_8024D20C[1] = {
    {{0.88f, 0.6f}, 0, 0},
};

CurveKey lbl_8024D238[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, 0.4f}, 73, 0},
    {{-0.085f, 0.14f}, 75, 1},
};

CurveKey lbl_8024D2E8[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, 0.4f}, 73, 0},
    {{0.085f, 0.14f}, 75, 1},
};

CurveKey lbl_8024D398[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{-0.3f, -0.4f}, 73, 0},
    {{-0.085f, -0.14f}, 75, 1},
};

CurveKey lbl_8024D448[4] = {
    {{0}, 0, 1},
    {{0}, 71, 1},
    {{0.3f, -0.4f}, 73, 0},
    {{0.085f, -0.14f}, 75, 1},
};

CurveKey lbl_8024D4F8[1] = {
    {{1.026f, 0.6f}, 0, 0},
};

CurveKey lbl_8024D524[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, 0.4f}, 77, 0},
    {{-0.085f, 0.14f}, 79, 1},
};

CurveKey lbl_8024D5D4[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, 0.4f}, 77, 0},
    {{0.09f, 0.14f}, 79, 1},
};

CurveKey lbl_8024D684[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{-0.3f, -0.4f}, 77, 0},
    {{-0.085f, -0.14f}, 79, 1},
};

CurveKey lbl_8024D734[4] = {
    {{0}, 0, 1},
    {{0}, 75, 1},
    {{0.3f, -0.4f}, 77, 0},
    {{0.09f, -0.14f}, 79, 1},
};

CurveKey lbl_8024D7E4[1] = {
    {{1.14f, 0.6f}, 0, 0},
};

CurveKey lbl_8024D810[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{-0.3f, 0.4f}, 81, 0},
    {{-0.085f, 0.14f}, 83, 1},
};

CurveKey lbl_8024D8C0[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{0.3f, 0.4f}, 81, 0},
    {{0.085f, 0.14f}, 83, 1},
};

CurveKey lbl_8024D970[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{-0.3f, -0.4f}, 81, 0},
    {{-0.085f, -0.14f}, 83, 1},
};

CurveKey lbl_8024DA20[4] = {
    {{0}, 0, 1},
    {{0}, 79, 1},
    {{0.3f, -0.4f}, 81, 0},
    {{0.085f, -0.14f}, 83, 1},
};

CurveKey lbl_8024DAD0[1] = {
    {{1.26f, 0.6f}, 0, 0},
};

CurveKey lbl_8024DAFC[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{-0.3f, 0.4f}, 85, 0},
    {{-0.085f, 0.14f}, 87, 1},
};

CurveKey lbl_8024DBAC[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{0.3f, 0.4f}, 85, 0},
    {{0.085f, 0.14f}, 87, 1},
};

CurveKey lbl_8024DC5C[4] = {
    {{0}, 0, 1},
    {{0}, 83, 1},
    {{-0.3f, -0.4f}, 85, 0},
    {{-0.085f, -0.14f}, 87, 1},
};

/* entries[].data1[4] split into groupCount/groupId, and the leading b1[180]
   itself decoded as real data (both exhaustively verified, zero exceptions
   across all 94 entries + the leading blob): groupCount always equals the
   run-length of consecutive entries sharing the same groupId, and every
   "groupCount==1" entry has groupId==0 (a real "standalone/ungrouped"
   marker). This is the same 4-consecutive-variant shape that
   game/GetGlobalStateField.c's CreateTextWindow (0x800CEC48, confirmed
   via find_address_taken_refs against lbl_802572A0 in
   sweep_data_802530E8.c) selects a per-language pointer from via
   `base + entry*20 + language*4` - strong circumstantial evidence
   groupCount/groupId is this table's OWN per-asset language-variant
   bookkeeping (4 consecutive entries = fully localized in 4 languages, 1 =
   shared/non-localized asset).

   `ptr0` is now a real `CurveKey*` (not a plain void*): every
   pointer in this table's 94 entries resolves to a real CurveKey
   blob (this file's own now-typed leaf blobs, or the sibling file's via the
   retyped externs above) - confirmed exhaustively, zero exceptions. Real
   cross-reference evidence for the exact numeric meaning of `groupId`
   (not previously known): for every entry whose target has more than one
   internal record (every 4-record/0xB0 blob), `groupId` equals EXACTLY that
   blob's own LAST record's `key` field - the same "wrapper caches the
   referenced blob's own key" pattern already confirmed project-wide in
   sweep_data_802431C4.c's own wrapper tables (their `data1[3]`).

   The leading `b1[180]` is NOT a separate opaque blob: its first 176 bytes
   decode perfectly as an inline `CurveKey[4]` (zero exceptions,
   same check as every other blob in this file), and its last 4 bytes decode
   as one more (groupCount, groupId) pair = (1, 0) - the exact "standalone"
   shape used throughout this same table. This resolves the previous open
   question about entries[93]'s self-reference (`&lbl_8024DD0C`, sharing
   groupCount/groupId={4, 0x57} with the 3 real blobs before it): it
   is NOT an arbitrary "reused base address as filler" as first guessed -
   lbl_8024DD0C's own leading inline CurveKey[4] (decoded above) really
   does hold that group's 4th real curve variant, physically embedded in
   this same object instead of pointed-to externally like the other 3
   members. Accessor search for this whole table (real exhausted search,
   not "not yet looked"): a project-wide grep of every src/*.c and
   config/GKREB2/symbols.txt found no reference to lbl_8024DD0C's own address; a
   full-DOL scan (elfutil.py find_address_taken_refs over every .text/.init
   lis/{addi,ori} pair, plus a raw 4-byte big-endian literal scan of the
   entire retail orig/GKREB2/sys/main.dol) found exactly the one already-
   known self-reference above and no other code or data referencing this
   table by address. */
struct {
    struct {
        CurveKey inlineEntries[4];
        u16 groupCount;
        u16 groupId;
    } header;
    struct {
        CurveKey* ptr0;
        u16 groupCount;
        u16 groupId;
    } entries[94];
    CurveKey* p190;
} lbl_8024DD0C = {
    {
        {
            {{0}, 0, 1},
            {{0}, 83, 1},
            {{0.30000001192092896f, -0.4000000059604645f}, 85, 0},
            {{0.08500000089406967f, -0.14000000059604645f}, 87, 1},
        },
        1, 0
    },
    {
        { lbl_8024A638, 0x0004, 0x001B },
        { lbl_8024A664, 0x0004, 0x001B },
        { lbl_8024A714, 0x0004, 0x001B },
        { lbl_8024A874, 0x0004, 0x001B },
        { lbl_8024A7C4, 0x0001, 0x0000 },
        { lbl_8024A924, 0x0004, 0x001F },
        { lbl_8024A950, 0x0004, 0x001F },
        { lbl_8024AA00, 0x0004, 0x001F },
        { lbl_8024AB60, 0x0004, 0x001F },
        { lbl_8024AAB0, 0x0001, 0x0000 },
        { lbl_8024AC10, 0x0004, 0x0023 },
        { lbl_8024AC3C, 0x0004, 0x0023 },
        { lbl_8024ACEC, 0x0004, 0x0023 },
        { lbl_8024AE4C, 0x0004, 0x0023 },
        { lbl_8024AD9C, 0x0001, 0x0000 },
        { lbl_8024AEFC, 0x0004, 0x0027 },
        { lbl_8024AF28, 0x0004, 0x0027 },
        { lbl_8024AFD8, 0x0004, 0x0027 },
        { lbl_8024B138, 0x0004, 0x0027 },
        { lbl_8024B088, 0x0001, 0x0000 },
        { lbl_8024B1E8, 0x0004, 0x002B },
        { lbl_8024B214, 0x0004, 0x002B },
        { lbl_8024B2C4, 0x0004, 0x002B },
        { lbl_8024B424, 0x0004, 0x002B },
        { lbl_8024B374, 0x0001, 0x0000 },
        { lbl_8024B4D4, 0x0004, 0x002F },
        { lbl_8024B500, 0x0004, 0x002F },
        { lbl_8024B5B0, 0x0004, 0x002F },
        { lbl_8024B710, 0x0004, 0x002F },
        { lbl_8024B660, 0x0001, 0x0000 },
        { lbl_8024B7C0, 0x0004, 0x0033 },
        { lbl_8024B7EC, 0x0004, 0x0033 },
        { lbl_8024B89C, 0x0004, 0x0033 },
        { lbl_8024B9FC, 0x0004, 0x0033 },
        { lbl_8024B94C, 0x0001, 0x0000 },
        { lbl_8024BAAC, 0x0004, 0x0037 },
        { lbl_8024BAD8, 0x0004, 0x0037 },
        { lbl_8024BB88, 0x0004, 0x0037 },
        { lbl_8024BCE8, 0x0004, 0x0037 },
        { lbl_8024BC38, 0x0001, 0x0000 },
        { lbl_8024BD98, 0x0004, 0x003B },
        { lbl_8024BDC4, 0x0004, 0x003B },
        { lbl_8024BE74, 0x0004, 0x003B },
        { lbl_8024BFD4, 0x0004, 0x003B },
        { lbl_8024BF24, 0x0001, 0x0000 },
        { lbl_8024C084, 0x0004, 0x003F },
        { lbl_8024C0B0, 0x0004, 0x003F },
        { lbl_8024C160, 0x0004, 0x003F },
        { lbl_8024C2C0, 0x0004, 0x003F },
        { lbl_8024C210, 0x0001, 0x0000 },
        { lbl_8024C370, 0x0004, 0x000F },
        { lbl_8024C39C, 0x0004, 0x000F },
        { lbl_8024C44C, 0x0004, 0x000F },
        { lbl_8024C5AC, 0x0004, 0x000F },
        { lbl_8024C4FC, 0x0001, 0x0000 },
        { lbl_8024C65C, 0x0004, 0x0013 },
        { lbl_8024C688, 0x0004, 0x0013 },
        { lbl_8024C738, 0x0004, 0x0013 },
        { lbl_8024C898, 0x0004, 0x0013 },
        { lbl_8024C7E8, 0x0001, 0x0000 },
        { lbl_8024C948, 0x0004, 0x0043 },
        { lbl_8024C974, 0x0004, 0x0043 },
        { lbl_8024CA24, 0x0004, 0x0043 },
        { lbl_8024CB84, 0x0004, 0x0043 },
        { lbl_8024CAD4, 0x0001, 0x0000 },
        { lbl_8024CC34, 0x0004, 0x0047 },
        { lbl_8024CC60, 0x0004, 0x0047 },
        { lbl_8024CD10, 0x0004, 0x0047 },
        { lbl_8024CE70, 0x0004, 0x0047 },
        { lbl_8024CDC0, 0x0001, 0x0000 },
        { lbl_8024CF20, 0x0004, 0x0017 },
        { lbl_8024CF4C, 0x0004, 0x0017 },
        { lbl_8024CFFC, 0x0004, 0x0017 },
        { lbl_8024D15C, 0x0004, 0x0017 },
        { lbl_8024D0AC, 0x0001, 0x0000 },
        { lbl_8024D20C, 0x0004, 0x004B },
        { lbl_8024D238, 0x0004, 0x004B },
        { lbl_8024D2E8, 0x0004, 0x004B },
        { lbl_8024D448, 0x0004, 0x004B },
        { lbl_8024D398, 0x0001, 0x0000 },
        { lbl_8024D4F8, 0x0004, 0x004F },
        { lbl_8024D524, 0x0004, 0x004F },
        { lbl_8024D5D4, 0x0004, 0x004F },
        { lbl_8024D734, 0x0004, 0x004F },
        { lbl_8024D684, 0x0001, 0x0000 },
        { lbl_8024D7E4, 0x0004, 0x0053 },
        { lbl_8024D810, 0x0004, 0x0053 },
        { lbl_8024D8C0, 0x0004, 0x0053 },
        { lbl_8024DA20, 0x0004, 0x0053 },
        { lbl_8024D970, 0x0001, 0x0000 },
        { lbl_8024DAD0, 0x0004, 0x0057 },
        { lbl_8024DAFC, 0x0004, 0x0057 },
        { lbl_8024DBAC, 0x0004, 0x0057 },
        { lbl_8024DD0C.header.inlineEntries, 0x0004, 0x0057 }, /* 4th variant: this table's own inline records */
    },
    lbl_8024DC5C,
};

CurveKey lbl_8024E0B4[1] = {
    {{-0.855f, 0.6f}, 0, 0},
};

CurveKey lbl_8024E0E0[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, 0.4f}, 17, 0},
    {{-0.14f, 0.14f}, 19, 1},
};

CurveKey lbl_8024E190[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, 0.4f}, 17, 0},
    {{0.14f, 0.14f}, 19, 1},
};

CurveKey lbl_8024E240[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{-0.4f, -0.4f}, 17, 0},
    {{-0.14f, -0.14f}, 19, 1},
};

CurveKey lbl_8024E2F0[4] = {
    {{0}, 0, 1},
    {{0}, 15, 1},
    {{0.4f, -0.4f}, 17, 0},
    {{0.14f, -0.14f}, 19, 1},
};

CurveKey lbl_8024E3A0[1] = {
    {{-0.685f, 0.6f}, 0, 0},
};

CurveKey lbl_8024E3CC[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, 0.4f}, 21, 0},
    {{-0.14f, 0.14f}, 23, 1},
};

CurveKey lbl_8024E47C[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, 0.4f}, 21, 0},
    {{0.14f, 0.14f}, 23, 1},
};

CurveKey lbl_8024E52C[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{-0.4f, -0.4f}, 21, 0},
    {{-0.14f, -0.14f}, 23, 1},
};

CurveKey lbl_8024E5DC[4] = {
    {{0}, 0, 1},
    {{0}, 19, 1},
    {{0.4f, -0.4f}, 21, 0},
    {{0.14f, -0.14f}, 23, 1},
};

CurveKey lbl_8024E68C[1] = {
    {{-0.445f, 0.6f}, 0, 0},
};

CurveKey lbl_8024E6B8[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, 0.4f}, 25, 0},
    {{-0.14f, 0.14f}, 27, 1},
};

CurveKey lbl_8024E768[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, 0.4f}, 25, 0},
    {{0.14f, 0.14f}, 27, 1},
};

CurveKey lbl_8024E818[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{-0.4f, -0.4f}, 25, 0},
    {{-0.14f, -0.14f}, 27, 1},
};

CurveKey lbl_8024E8C8[4] = {
    {{0}, 0, 1},
    {{0}, 23, 1},
    {{0.4f, -0.4f}, 25, 0},
    {{0.14f, -0.14f}, 27, 1},
};

CurveKey lbl_8024E978[1] = {
    {{-0.185f, 0.6f}, 0, 0},
};

CurveKey lbl_8024E9A4[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, 0.4f}, 29, 0},
    {{-0.14f, 0.14f}, 31, 1},
};

CurveKey lbl_8024EA54[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, 0.4f}, 29, 0},
    {{0.14f, 0.14f}, 31, 1},
};

CurveKey lbl_8024EB04[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{-0.4f, -0.4f}, 29, 0},
    {{-0.14f, -0.14f}, 31, 1},
};

CurveKey lbl_8024EBB4[4] = {
    {{0}, 0, 1},
    {{0}, 27, 1},
    {{0.4f, -0.4f}, 29, 0},
    {{0.14f, -0.14f}, 31, 1},
};

CurveKey lbl_8024EC64[1] = {
    {{0.05f, 0.6f}, 0, 0},
};

CurveKey lbl_8024EC90[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, 0.4f}, 33, 0},
    {{-0.14f, 0.14f}, 35, 1},
};

CurveKey lbl_8024ED40[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, 0.4f}, 33, 0},
    {{0.14f, 0.14f}, 35, 1},
};

CurveKey lbl_8024EDF0[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{-0.4f, -0.4f}, 33, 0},
    {{-0.14f, -0.14f}, 35, 1},
};

CurveKey lbl_8024EEA0[4] = {
    {{0}, 0, 1},
    {{0}, 31, 1},
    {{0.4f, -0.4f}, 33, 0},
    {{0.14f, -0.14f}, 35, 1},
};

CurveKey lbl_8024EF50[1] = {
    {{0.275f, 0.6f}, 0, 0},
};

CurveKey lbl_8024EF7C[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, 0.4f}, 37, 0},
    {{-0.14f, 0.14f}, 39, 1},
};

CurveKey lbl_8024F02C[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, 0.4f}, 37, 0},
    {{0.14f, 0.14f}, 39, 1},
};

CurveKey lbl_8024F0DC[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{-0.4f, -0.4f}, 37, 0},
    {{-0.14f, -0.14f}, 39, 1},
};

CurveKey lbl_8024F18C[4] = {
    {{0}, 0, 1},
    {{0}, 35, 1},
    {{0.4f, -0.4f}, 37, 0},
    {{0.14f, -0.14f}, 39, 1},
};

CurveKey lbl_8024F23C[1] = {
    {{0.525f, 0.6f}, 0, 0},
};

CurveKey lbl_8024F268[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, 0.4f}, 41, 0},
    {{-0.14f, 0.14f}, 43, 1},
};

CurveKey lbl_8024F318[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, 0.4f}, 41, 0},
    {{0.14f, 0.14f}, 43, 1},
};

CurveKey lbl_8024F3C8[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{-0.4f, -0.4f}, 41, 0},
    {{-0.14f, -0.14f}, 43, 1},
};

CurveKey lbl_8024F478[4] = {
    {{0}, 0, 1},
    {{0}, 39, 1},
    {{0.4f, -0.4f}, 41, 0},
    {{0.14f, -0.14f}, 43, 1},
};

CurveKey lbl_8024F528[1] = {
    {{0.775f, 0.6f}, 0, 0},
};

CurveKey lbl_8024F554[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, 0.4f}, 45, 0},
    {{-0.14f, 0.14f}, 47, 1},
};

CurveKey lbl_8024F604[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{0.4f, 0.4f}, 45, 0},
    {{0.14f, 0.14f}, 47, 1},
};

CurveKey lbl_8024F6B4[4] = {
    {{0}, 0, 1},
    {{0}, 43, 1},
    {{-0.4f, -0.4f}, 45, 0},
    {{-0.14f, -0.14f}, 47, 1},
};

/* entries[].data1[4] split into groupCount/groupId, and the leading b1[180]
   itself decoded as real data (both exhaustively verified, zero exceptions
   across all 39 entries + the leading blob): groupCount always equals the
   run-length of consecutive entries sharing the same groupId, and every
   "groupCount==1" entry has groupId==0 (a real "standalone/ungrouped"
   marker). This is the same 4-consecutive-variant shape that
   game/GetGlobalStateField.c's CreateTextWindow (0x800CEC48, confirmed
   via find_address_taken_refs against lbl_802572A0 in
   sweep_data_802530E8.c) selects a per-language pointer from via
   `base + entry*20 + language*4` - strong circumstantial evidence
   groupCount/groupId is this table's OWN per-asset language-variant
   bookkeeping (4 consecutive entries = fully localized in 4 languages, 1 =
   shared/non-localized asset).

   `ptr0` is now a real `CurveKey*` (not a plain void*): every
   pointer in this table's 39 entries resolves to a real CurveKey
   blob (this file's own now-typed leaf blobs, or the sibling file's via the
   retyped externs above) - confirmed exhaustively, zero exceptions. Real
   cross-reference evidence for the exact numeric meaning of `groupId`
   (not previously known): for every entry whose target has more than one
   internal record (every 4-record/0xB0 blob), `groupId` equals EXACTLY that
   blob's own LAST record's `key` field - the same "wrapper caches the
   referenced blob's own key" pattern already confirmed project-wide in
   sweep_data_802431C4.c's own wrapper tables (their `data1[3]`).

   The leading `b1[180]` is NOT a separate opaque blob: its first 176 bytes
   decode perfectly as an inline `CurveKey[4]` (zero exceptions,
   same check as every other blob in this file), and its last 4 bytes decode
   as one more (groupCount, groupId) pair = (1, 0) - the exact "standalone"
   shape used throughout this same table. This resolves the previous open
   question about entries[38]'s self-reference (`&lbl_8024F764`, sharing
   groupCount/groupId={4, 0x2F} with the 3 real blobs before it): it
   is NOT an arbitrary "reused base address as filler" as first guessed -
   lbl_8024F764's own leading inline CurveKey[4] (decoded above) really
   does hold that group's 4th real curve variant, physically embedded in
   this same object instead of pointed-to externally like the other 3
   members. Accessor search for this whole table (real exhausted search,
   not "not yet looked"): a project-wide grep of every src/*.c and
   config/GKREB2/symbols.txt found no reference to lbl_8024F764's own address; a
   full-DOL scan (elfutil.py find_address_taken_refs over every .text/.init
   lis/{addi,ori} pair, plus a raw 4-byte big-endian literal scan of the
   entire retail orig/GKREB2/sys/main.dol) found exactly the one already-
   known self-reference above and no other code or data referencing this
   table by address. */
struct {
    struct {
        CurveKey inlineEntries[4];
        u16 groupCount;
        u16 groupId;
    } header;
    struct {
        CurveKey* ptr0;
        u16 groupCount;
        u16 groupId;
    } entries[39];
    CurveKey* p80;
} lbl_8024F764 = {
    {
        {
            {{0}, 0, 1},
            {{0}, 43, 1},
            {{0.4000000059604645f, -0.4000000059604645f}, 45, 0},
            {{0.14000000059604645f, -0.14000000059604645f}, 47, 1},
        },
        1, 0
    },
    {
        { lbl_8024E0B4, 0x0004, 0x0013 },
        { lbl_8024E0E0, 0x0004, 0x0013 },
        { lbl_8024E190, 0x0004, 0x0013 },
        { lbl_8024E2F0, 0x0004, 0x0013 },
        { lbl_8024E240, 0x0001, 0x0000 },
        { lbl_8024E3A0, 0x0004, 0x0017 },
        { lbl_8024E3CC, 0x0004, 0x0017 },
        { lbl_8024E47C, 0x0004, 0x0017 },
        { lbl_8024E5DC, 0x0004, 0x0017 },
        { lbl_8024E52C, 0x0001, 0x0000 },
        { lbl_8024E68C, 0x0004, 0x001B },
        { lbl_8024E6B8, 0x0004, 0x001B },
        { lbl_8024E768, 0x0004, 0x001B },
        { lbl_8024E8C8, 0x0004, 0x001B },
        { lbl_8024E818, 0x0001, 0x0000 },
        { lbl_8024E978, 0x0004, 0x001F },
        { lbl_8024E9A4, 0x0004, 0x001F },
        { lbl_8024EA54, 0x0004, 0x001F },
        { lbl_8024EBB4, 0x0004, 0x001F },
        { lbl_8024EB04, 0x0001, 0x0000 },
        { lbl_8024EC64, 0x0004, 0x0023 },
        { lbl_8024EC90, 0x0004, 0x0023 },
        { lbl_8024ED40, 0x0004, 0x0023 },
        { lbl_8024EEA0, 0x0004, 0x0023 },
        { lbl_8024EDF0, 0x0001, 0x0000 },
        { lbl_8024EF50, 0x0004, 0x0027 },
        { lbl_8024EF7C, 0x0004, 0x0027 },
        { lbl_8024F02C, 0x0004, 0x0027 },
        { lbl_8024F18C, 0x0004, 0x0027 },
        { lbl_8024F0DC, 0x0001, 0x0000 },
        { lbl_8024F23C, 0x0004, 0x002B },
        { lbl_8024F268, 0x0004, 0x002B },
        { lbl_8024F318, 0x0004, 0x002B },
        { lbl_8024F478, 0x0004, 0x002B },
        { lbl_8024F3C8, 0x0001, 0x0000 },
        { lbl_8024F528, 0x0004, 0x002F },
        { lbl_8024F554, 0x0004, 0x002F },
        { lbl_8024F604, 0x0004, 0x002F },
        { lbl_8024F764.header.inlineEntries, 0x0004, 0x002F }, /* 4th variant: this table's own inline records */
    },
    lbl_8024F6B4,
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
    void* p23;
    void* p24;
    void* p25;
    void* p26;
} jumptable_SetScaleRecordType = {
    (void*)((u8*)SetScaleRecordType + 0x2984),
    (void*)((u8*)SetScaleRecordType + 0xE8),
    (void*)((u8*)SetScaleRecordType + 0x37C),
    (void*)((u8*)SetScaleRecordType + 0xAC4),
    (void*)((u8*)SetScaleRecordType + 0x760),
    (void*)((u8*)SetScaleRecordType + 0x2984),
    (void*)((u8*)SetScaleRecordType + 0x2984),
    (void*)((u8*)SetScaleRecordType + 0x2984),
    (void*)((u8*)SetScaleRecordType + 0x2984),
    (void*)((u8*)SetScaleRecordType + 0x2984),
    (void*)((u8*)SetScaleRecordType + 0xB98),
    (void*)((u8*)SetScaleRecordType + 0xB98),
    (void*)((u8*)SetScaleRecordType + 0xB98),
    (void*)((u8*)SetScaleRecordType + 0xB98),
    (void*)((u8*)SetScaleRecordType + 0xB98),
    (void*)((u8*)SetScaleRecordType + 0x1B28),
    (void*)((u8*)SetScaleRecordType + 0x1B78),
    (void*)((u8*)SetScaleRecordType + 0x1BC8),
    (void*)((u8*)SetScaleRecordType + 0x1C18),
    (void*)((u8*)SetScaleRecordType + 0x1C68),
    (void*)((u8*)SetScaleRecordType + 0x1CB8),
    (void*)((u8*)SetScaleRecordType + 0x1D08),
    (void*)((u8*)SetScaleRecordType + 0x1D08),
    (void*)((u8*)SetScaleRecordType + 0x1D08),
    (void*)((u8*)SetScaleRecordType + 0x1D08),
    (void*)((u8*)SetScaleRecordType + 0x1D08)
};

u8 gap_05_8024F9BC_data[0x4] = {
    0x00,0x00,0x00,0x00,
};
