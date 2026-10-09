/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/ActorTreeOps.h"
#include "game/BuildOctree.h"
#include "game/Octree.h"
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"
#include "game/DrawTripledQuadStream.h"
#include "game/DrawTripledTriStream.h"
#include "game/DrawAscendingQuadStream.h"
#include "game/DrawAscendingTriStream.h"
#include "game/QuadrupledQuadStream.h"
#include "game/QuadrupledQuadStream2.h"
#include "game/QuadrupledTriStream.h"
#include "game/QuintupledTriStream2.h"
#include "game/QuintupledQuadStream.h"
#include "game/QuintupledQuadStream2.h"
#include "game/QuintupledTriStream.h"
#include "game/SextupledQuadStream.h"
#include "game/SextupledTriStream.h"
#include "game/TripledSmallQuadStream.h"
#include "game/TripledSmallQuadStream2.h"
#include "game/DrawUnrolledDoubledQuadStream.h"
#include "game/DrawUnrolledTripledSmallTriStream.h"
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
#include "game/SetCornerShotSpread.h"
#include "game/SceneViewModes.h"
#include "game/DrawShapePrimitiveFlagged.h"
#include "game/DrawEmptyParticleItem.h"
#include "game/NopCluster_800B9C20.h"
#include "game/SceneViewCameras.h"
#include "game/UpdateSceneViewIdle.h"
#include "game/SoundSystem.h"
#include "game/Slimy.h"
#include "game/sweep_data/DrawParticleLines.h"
#include "game/QuadParticleEmitters.h"
#include "game/ParticlePools.h"
#include "game/ActorCode09.h"
#include "game/DinoBird.h"
#include "game/sweep_data/DrawQuadBatchNode.h"
#include "game/Fly.h"
#include "game/SparkParticles.h"
#include "game/FrogTeleporter.h"
#include "game/ParticleQuads.h"
#include "game/ElectricBall.h"
#include "game/DrawShapePrimitiveListed.h"
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/DrawBillboardNumber.h"
#include "game/BillboardNumberActor.h"
#include "game/GlowRings.h"
#include "game/MeteorCrater.h"
#include "game/Ufo.h"
#include "game/MysterySpace.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/DirtClod.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVertices.h"
#include "game/ParticleBlades.h"
#include "game/CardWorkerThread.h"
#include "game/WidgetRecords.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/LoadLevelThread.h"
#include "game/main.h"

#pragma force_active on

#include "game/DrawWeightBlendedActor.h"
#include "game/DrawAltShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVerticesBlended.h"
#include "game/DepthSortedDrawList.h"
#include "game/TextBanner.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/VsArena.h"

/* DrawDepthSortedDraws' default handlers for render-kind nodes (kind in
 * the node's drawKind): [kind * 2 + 0] draws an item, [kind * 2 + 1]
 * draws it with item flag bit 3 set; NULL means the kind has no flagged
 * variant. The flagged handlers of kinds 1 and 2 return 0 (retail mixed
 * return types in this table), hence their casts. */
NodeItemDrawFn g_nodeItemDrawFns[32] = {
    DrawShapePrimitive, DrawShapePrimitiveFlagged,
    DrawPulledShapePrimitive, (NodeItemDrawFn) DrawPulledShapePrimitiveFlagged,
    DrawDentedShapePrimitive, (NodeItemDrawFn) DrawDentedShapePrimitiveFlagged,
    DrawFlySprite, NULL,
    DrawWeightBlendedActor, NULL,
    DrawJitteredShapePrimitive, NULL,
    DrawShimmerShapePrimitive, NULL,
    DrawShapePrimitiveListed, DrawShapePrimitiveListedFlagged,
    DrawActorCode0FCurveStrip, DrawActorCode0FCurveStrip,
    DrawBonusBubble, NULL,
    DrawBillboardNodePrimitive, NULL,
    NULL, NULL,
    DrawQuadBatchNode, NULL,
    DrawBalloonString, NULL,
    DrawDoubleSpinShape, NULL,
    DrawExplosion, NULL,
};

/* Per-item-kind draw handlers for particle node items (DrawParticleNode,
 * DrawDepthSortedDraws, DrawLevelEffectActors). */
ParticleItemDrawFn g_particleItemDrawFns[20] = {
    DrawParticleChannelQuads,
    DrawParticleLines,
    DrawParticleBlades,
    NULL,
    DrawNoisePool,
    DrawRibbonPool,
    DrawTrailPool,
    DrawParticleGlintQuads,
    DrawEmptyParticleItem,
    DrawParticleFlipbookQuads,
    DrawParticleFacingQuads,
    DrawGlowRings,
    DrawFadingParticleItem,
    DrawParticleColorQuads,
    DrawParticleTexturedQuads,
    DrawParticleTaskQuads,
    DrawParticleQuads,
    DrawParticleBillboards,
    DrawWavePool,
    DrawParticleSpinQuads
};

/* g_nodeItemDrawFns's counterpart for nodes with flags bit 0x04000000, which
 * also pass the draw handle. */
NodeHandleDrawFn g_nodeHandleDrawFns[6] = {
    DrawShapePrimitiveWithVertices, DrawAltShapePrimitive,
    DrawShapeAfterLinkedBillboard, NULL,
    DrawShapePrimitiveWithVerticesBlended, NULL,
};
