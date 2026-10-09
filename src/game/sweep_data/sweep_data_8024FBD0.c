/* Animation curve data: CurveKey arrays (game/CurveKey.h) and the tables
 * that point at them. Structs whose entries read `{ keys, { count, last } }`
 * are CurveChannel arrays ({ keyCount, lastFrame, keys }) parsed four bytes
 * out of phase; they are not remodelled yet. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/ActorTreeOps.h"
#include "game/Octree.h"
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"
#include "game/DrawPrimitiveStreams.h"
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
#include "game/DrawParticleLines.h"
#include "game/QuadParticleEmitters.h"
#include "game/ParticlePools.h"
#include "game/ActorCode09.h"
#include "game/DinoBird.h"
#include "game/DrawQuadBatchNode.h"
#include "game/Fly.h"
#include "game/SparkParticles.h"
#include "game/FrogTeleporter.h"
#include "game/ParticleQuads.h"
#include "game/ElectricBall.h"
#include "game/DrawShapePrimitiveListed.h"
#include "game/DrawShapeAfterLinkedBillboard.h"
#include "game/BillboardNumber.h"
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
#include "game/VsArenaSetupState.h"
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
