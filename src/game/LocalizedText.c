/* The game's localized menu and system text: the per-language string
 * tables (character names, VS setup, options help, bottle caps), the
 * two-string prompt pairs in .sdata, the language preview lines and the
 * disc/system messages. Every string is a literal: the unit's .rodata and
 * .sdata2 pools are those strings, in the order the tables use them.
 * Japanese text is Shift-JIS, written as \x escapes with the text in a
 * comment. */

#include "game/ModelAnimMarkerTimes.h"
#include <dolphin/types.h>
#include "game/CharacterStats.h"
#include "game/LocalizedText.h"
#include "game/SongBank.h"
#include "game/AmbientSoundChannel.h"
#include "game/SoundSystem.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/DrawQuad.h"
#include "game/Motion.h"
#include "game/DispatchActorHit.h"
#include "game/Smushy.h"
#include "game/DinoBird.h"
#include "game/TickMammothEvent.h"
#include "game/KeroNatives.h"
#include "game/GimmickNatives.h"
#include "game/RenderSlotPose.h"
#include "game/WorldHub.h"
#include "game/LanguageStringTables.h"
#include "game/AssetTables.h"
#include "game/ComboScoreTable.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/MovementKindParams.h"
#include "game/ChampionLevel.h"
#include "game/LevelTransitionParams.h"
#include "game/TextLinePair.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/ChampionDraw.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotSelect.h"
#include "game/Slimy.h"
#include "game/Snake.h"
#include "game/FrogLauncher.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"

PlayerKindPreset g_playerKindPresets[15] = {
    {{0.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 3, 0, 0},
    {{0.2f, 1.1f, 1.0f, 1.05f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 0, 0},
    {{0.2f, 0.9f, 1.0f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 0, 0},
    {{0.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 0, 0},
    {{0.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 1, 0},
    {{0.2f, 1.0f, 1.0f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 2, 0},
    {{0.2f, 1.1f, 1.0f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 4, 0, 0},
    {{0.2f, 1.0f, 1.0f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 1, 0},
    {{0.2f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 2, 0},
    {{0.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 0, 0},
    {{0.2f, 1.1f, 1.0f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 0, 0},
    {{0.2f, 1.1f, 1.0f, 1.1f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 3, 0},
    {{0.2f, 0.9f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 2, 0},
    {{0.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 1, 0},
    {{0.2f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f}, 0, 2, 0, 0},
};

CharacterStats g_characterStats[20] = {
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f7ae148, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f7d70a4, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f7d70a4, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f828f5c, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f828f5c, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f7ae148, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f7ae148, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
    { { 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x00000000, 0x00000000, 0x00000000 } },
};

ModelAnimMarkerTimes g_modelAnimMarkerTimes[20] = {
    { { 0x07C7, 0x07F3, 0x07D3, 0x051E, 0x0345 } },
    { { 0x02CC, 0x07BA, 0x0514, 0x02CC, 0x051F } },
    { { 0x03EA, 0x066A, 0x07FA, 0x0573, 0x032E } },
    { { 0x06A0, 0x07F6, 0x0838, 0x0512, 0x0343 } },
    { { 0x06A0, 0x07F6, 0x0838, 0x0512, 0x0343 } },
    { { 0x07D7, 0x07B9, 0x07DE, 0x058B, 0x02D0 } },
    { { 0x07D7, 0x07B9, 0x07DE, 0x058B, 0x02D0 } },
    { { 0x05D0, 0x05CD, 0x07D3, 0x0411, 0x0064 } },
    { { 0x05D0, 0x05CD, 0x07D3, 0x0411, 0x0064 } },
    { { 0x04A1, 0x04A1, 0x04A1, 0x0460, 0x0064 } },
    { { 0x0488, 0x0480, 0x07D4, 0x045F, 0x0064 } },
    { { 0x05F4, 0x0729, 0x07ED, 0x07D9, 0x0064 } },
    { { 0x0602, 0x0756, 0x07EF, 0x07DA, 0x0064 } },
    { { 0x07D6, 0x07DA, 0x0771, 0x0505, 0x0064 } },
    { { 0x07D6, 0x07DA, 0x0771, 0x0505, 0x0064 } },
    { { 0x0809, 0x0827, 0x085B, 0x0610, 0x0064 } },
    { { 0x07DE, 0x07E3, 0x07C3, 0x0623, 0x0064 } },
    { { 0x0778, 0x07C9, 0x07D0, 0x04FD, 0x0064 } },
    { { 0x070A, 0x071E, 0x0A0C, 0x05DB, 0x012C } },
    { { 0x0565, 0x0505, 0x07AC, 0x04FD, 0x015D } },
};

MovementKindParams g_frogKindMovementParams[15] = {
    {1.278f, 1.252f, 0.709f, 0x0320, 0xFFFF, 0x0258, 0x0279},
    {1.278f, 1.252f, 0.709f, 0x0320, 0xFFFF, 0x0258, 0x0279},
    {1.28f, 1.252f, 0.7f, 0x0295, 0xFFFF, 0x0258, 0x0279},
    {1.278f, 1.252f, 0.709f, 0x0320, 0xFFFF, 0x0258, 0x0279},
    {1.716f, 1.535f, 0.709f, 0x00FA, 0x03F8, 0x0279, 0x0279},
    {1.318f, 1.29f, 0.711f, 0x0320, 0xFFFF, 0x0258, 0x0279},
    {1.033f, 1.252f, 0.709f, 0x0146, 0xFFFF, 0x0258, 0x00F1},
    {1.033f, 1.389f, 0.709f, 0x0141, 0xFFFF, 0x0258, 0x00F1},
    {1.033f, 1.252f, 0.716f, 0x010A, 0xFFFF, 0x0258, 0x00F1},
    {1.033f, 1.898f, 0.709f, 0x0406, 0xFFFF, 0x0258, 0x00F1},
    {1.033f, 1.252f, 0.709f, 0x012C, 0xFFFF, 0x0258, 0x00F1},
    {1.716f, 1.535f, 0.709f, 0x00FA, 0x03F8, 0x0279, 0x0279},
    {1.033f, 1.389f, 0.709f, 0x0141, 0xFFFF, 0x0258, 0x00F1},
    {1.716f, 1.535f, 0.709f, 0x00FA, 0x03F8, 0x0279, 0x0279},
    {1.278f, 1.252f, 0.709f, 0x0320, 0xFFFF, 0x0258, 0x0279},
};

f32 g_throwSpeedScales[8] = {
    1.2f, 1.1f, 1.05f, 1.0f, 0.9f, 0.8f, 0.75f, 0.7f,
};

ComboScoreEntry g_comboScoreTable[48] = {
    {0x00, 0x00, {0, 0, 0, 0, 0, 0}},
    {0x07, 0x00, {30, 50, 10, 0, 0, 0}},
    {0x00, 0x00, {100, 50, 10, 0, 0, 0}},
    {0x03, 0x00, {30, 60, 0, 0, 0, 0}},
    {0x01, 0x00, {30, 0, 0, 0, 0, 0}},
    {0x03, 0x00, {30, 10, 0, 0, 0, 0}},
    {0x03, 0x00, {30, 30, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {1, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {30, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {30, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {30, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {50, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {2, -5, 0, 0, 0, 0}},
    {0x18, 0x07, {-50, -30, -10, 5, 10, 0}},
    {0x0C, 0x03, {-30, -10, 5, 10, 0, 0}},
    {0x1C, 0x03, {-10, -5, 10, 30, 50, 0}},
    {0x00, 0x01, {-30, 0, 0, 0, 0, 0}},
    {0x00, 0x01, {-30, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {30, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {50, 0, 0, 0, 0, 0}},
    {0x01, 0x00, {30, 0, 0, 0, 0, 0}},
    {0x3C, 0x03, {-30, -10, 10, 30, 50, 70}},
    {0x01, 0x00, {0, 0, 0, 0, 0, 0}},
    {0x00, 0x01, {-30, 0, 0, 0, 0, 0}},
    {0x00, 0x02, {50, -30, 0, 0, 0, 0}},
    {0x1E, 0x01, {-30, 30, 50, 70, 100, 0}},
    {0x00, 0x01, {-30, 0, 0, 0, 0, 0}},
    {0x03, 0x00, {50, 100, 0, 0, 0, 0}},
    {0x00, 0x01, {-50, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {5, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {-5, -10, 0, 0, 0, 0}},
    {0x00, 0x00, {10, 30, 50, 0, 0, 0}},
    {0x03, 0x00, {70, 30, 0, 0, 0, 0}},
    {0x00, 0x01, {-30, 0, 0, 0, 0, 0}},
    {0x1F, 0x00, {10, 30, 50, 100, 200, 0}},
    {0x00, 0x00, {1, 20, 0, 0, 0, 0}},
    {0x00, 0x00, {1, 0, 0, 0, 0, 0}},
    {0x00, 0x01, {-5, 0, 0, 0, 0, 0}},
    {0x3E, 0x01, {-30, 30, 50, 70, 100, 150}},
    {0x00, 0x00, {10, 0, 0, 0, 0, 0}},
    {0x00, 0x00, {10, 50, 100, 0, 0, 0}},
    {0x00, 0x01, {-50, 0, 0, 0, 0, 0}},
};

WorldHubCourse g_worldHubCourses[WORLD_HUB_COURSE_COUNT] = {
    {3, 0x03, 0, 0, 0, {0x08, 0x00, 0x0A, 0x02, 0x09, 0x01, 0x0B, 0x02}},
    {5, 0x05, 1, 3, 1, {0x15, 0x04, 0x16, 0x02, 0x14, 0x04, 0x17, 0x03}},
    {7, 0x07, 1, 1, 2, {0x0C, 0x01, 0x0E, 0x00, 0x0D, 0x03, 0x0F, 0x03}},
    {9, 0x09, 2, 0, 3, {0x0B, 0x05, 0x08, 0x04, 0x0A, 0x03, 0x09, 0x00}},
    {11, 0x0B, 3, 2, 4, {0x10, 0x05, 0x13, 0x00, 0x11, 0x02, 0x12, 0x02}},
    {4, 0x04, 5, 4, 5, {0x19, 0x00, 0x18, 0x00, 0x1A, 0x00, 0x1B, 0x03}},
    {13, 0x0D, 6, 3, 6, {0x14, 0x05, 0x17, 0x01, 0x16, 0x01, 0x15, 0x00}},
    {10, 0x0A, 6, 1, 7, {0x0F, 0x00, 0x0D, 0x01, 0x0E, 0x04, 0x0C, 0x02}},
    {8, 0x08, 6, 0, 8, {0x0A, 0x01, 0x09, 0x04, 0x0B, 0x03, 0x08, 0x05}},
    {15, 0x0F, 7, 4, 9, {0x19, 0x03, 0x18, 0x04, 0x1A, 0x01, 0x1B, 0x02}},
    {6, 0x06, 10, 2, 10, {0x13, 0x05, 0x12, 0x04, 0x11, 0x01, 0x10, 0x03}},
    {12, 0x0C, 11, 3, 11, {0x17, 0x04, 0x14, 0x00, 0x15, 0x05, 0x16, 0x05}},
    {14, 0x0E, 11, 1, 12, {0x0D, 0x00, 0x0F, 0x02, 0x0C, 0x05, 0x0E, 0x03}},
    {16, 0x10, 11, 2, 13, {0x13, 0x03, 0x12, 0x03, 0x10, 0x01, 0x11, 0x05}},
    {17, 0xFF, 14, 4, 14, {0x19, 0x05, 0x18, 0x03, 0x1A, 0x05, 0x1B, 0x01}},
    {4, 0xFF, 15, 1, 15, {0x0F, 0x05, 0x0E, 0x01, 0x0C, 0x00, 0x0D, 0x04}},
    {10, 0xFF, 16, 3, 16, {0x14, 0x02, 0x15, 0x03, 0x16, 0x00, 0x17, 0x00}},
    {12, 0xFF, 16, 4, 17, {0x18, 0x00, 0x1B, 0x05, 0x1A, 0x02, 0x19, 0x04}},
    {17, 0xFF, 18, 2, 18, {0x13, 0x02, 0x10, 0x04, 0x11, 0x00, 0x12, 0x01}},
    {16, 0xFF, 19, 1, 19, {0x0D, 0x02, 0x0F, 0x04, 0x0E, 0x05, 0x0C, 0x04}},
    {6, 0xFF, 19, 4, 20, {0x1B, 0x04, 0x18, 0x02, 0x19, 0x02, 0x1A, 0x04}},
    {8, 0xFF, 19, 3, 21, {0x16, 0x04, 0x14, 0x03, 0x17, 0x05, 0x15, 0x01}},
    {14, 0xFF, 22, 0, 22, {0x0B, 0x04, 0x0A, 0x05, 0x09, 0x03, 0x08, 0x01}},
};

u8 g_rivalPresetIds[20] = {
    0x00, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06,
    0x06, 0x07, 0x07, 0x08, 0x08, 0x09, 0x09, 0x0A, 0x0D, 0x0E,
};

s16 g_characterAimReactions[20][8] = {
    {0x00C0, 0x0000, 0x00C1, 0x0000, 0x00C2, 0x0000, 0x00C3, 0x0000},
    {0x00B2, 0x0000, 0x00B3, 0x0000, 0x00B4, 0x0000, 0x00B5, 0x0000},
    {0x0050, 0x0000, 0x0051, 0x0000, 0x0052, 0x0000, 0x0053, 0x0000},
    {0x00A9, 0x0003, 0x00AA, 0x0009, 0x00AB, 0x00FA, 0x00AC, 0x0005},
    {0x00A9, 0x0003, 0x00AA, 0x0009, 0x00AB, 0x00FA, 0x00AC, 0x0005},
    {0x009F, 0x0258, 0x00A0, 0x0002, 0x00A1, 0x0007, 0x00A2, 0x0514},
    {0x009F, 0x0258, 0x00A0, 0x0002, 0x00A1, 0x0007, 0x00A2, 0x0514},
    {0x0083, 0x0001, 0x0084, 0x0009, 0x0085, 0x0258, 0x0086, 0x03E8},
    {0x0083, 0x0001, 0x0084, 0x0009, 0x0085, 0x0258, 0x0086, 0x03E8},
    {0x0096, 0x0006, 0x0097, 0x0008, 0x0098, 0x0190, 0x0099, 0x044C},
    {0x008D, 0x0007, 0x008E, 0x0000, 0x008F, 0x0028, 0x0090, 0x04B0},
    {0x0070, 0x001E, 0x0071, 0x0000, 0x0072, 0x055A, 0x0079, 0x0000},
    {0x0070, 0x001E, 0x0071, 0x0000, 0x0072, 0x055A, 0x0079, 0x0000},
    {0x0063, 0x0000, 0x0064, 0x0000, 0x0065, 0x0000, 0x0066, 0x0000},
    {0x0063, 0x0000, 0x0064, 0x0000, 0x0065, 0x0000, 0x0066, 0x0000},
    {0x007A, 0x0000, 0x007B, 0x0000, 0x007C, 0x0000, 0x007D, 0x0000},
    {0x007A, 0x0000, 0x007B, 0x0000, 0x007C, 0x0000, 0x007D, 0x0000},
    {0x0059, 0x0000, 0x005A, 0x0010, 0x005B, 0x0000, 0x005C, 0x0000},
    {0x0008, 0x0000, 0x0009, 0x0010, 0x000A, 0x0000, 0x000B, 0x0000},
    {0x0000, 0x0000, 0x0001, 0x0010, 0x0002, 0x0000, 0x0003, 0x0000},
};

s16 g_landingSurfaceSfxIds[3][5] = {
    {0x0116, 0x00F2, 0x0101, 0x00E1, 0x00CA},
    {0x0117, 0x00F2, 0x0101, 0x00E1, 0x00CA},
    {0x0118, 0x00F3, 0x0103, 0x017C, 0x017C},
};

s16 g_frogInSfxIds[5] = {
    0x0119, 0x0100, 0x0108, 0x00E3, 0x00DB,
};

u8 g_holeModePairs[6][2] = {
    {0, 1}, {0, 2}, {1, 0}, {1, 2}, {2, 0}, {2, 1},
};

char g_saveFileCommentsJp[64] =
    "\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93"
    "\x83\x4F\x82\x63\x82\x77\x81\x40\x81\x40\x81\x40"
    "\x81\x40\x81\x40\x81\x40\x81\x40\x83\x4A\x83\x47"
    "\x83\x8B\x82\xC6\x82\xCE\x82\xB5\x82\xC4\x83\x4A"
    "\x83\x47\x83\x8B\x83\x43\x83\x93\x81\x49\x81\x40"
    "\x81\x40\x81\x40" /* ケロケロキングＤＸ　　　　　　　カエルとばしてカエルイン！ */ ;

char kStrRibbitKingDidYouFrolfToday[64] =
    "Ribbit King                     Did you Frolf today?            ";

char g_saveFileCommentsEs[64] =
    "Ribbit King                     \xbfHas jugado hoy al Frolf?       ";

char kStrRibbitKingShotAFrogToFrogIn[64] =
    "Ribbit King                     Shot a frog to Frog-In!         ";

char kStrRibbitKingShotAFrogToFrogIn2[64] =
    "Ribbit King                     Shot a frog to Frog-In!         ";

char kStrRibbitKingShotAFrogToFrogIn3[64] =
    "Ribbit King                     Shot a frog to Frog-In!         ";

void *g_saveFileComments[6] = {
    (void*)g_saveFileCommentsJp,
    (void*)kStrRibbitKingDidYouFrolfToday,
    (void*)g_saveFileCommentsEs,
    (void*)kStrRibbitKingShotAFrogToFrogIn,
    (void*)kStrRibbitKingShotAFrogToFrogIn2,
    (void*)kStrRibbitKingShotAFrogToFrogIn3,
};

char *g_selectionDescriptionsJp[5] = {
    "\x83\x50\x83\x8B\x83\x50\x83\x8D\x83\x93\x0D\x0D\x83\x84\x83\x56\x82\xCC\x82\xB5\x82\xB0\x82\xC1\x82\xBD\x81\x40\x82\xE0\x82\xE8\x82\xCC\x82\xD9\x82\xB5\x0D\x82\xA2\x82\xEB\x82\xF1\x82\xC8\x82\xC7\x82\xA4\x82\xD4\x82\xC2\x82\xAD\x82\xE7\x82\xB5\x82\xC4\x82\xE9" /* ケルケロン  ヤシのしげった　もりのほし いろんなどうぶつくらしてる */,
    "\x83\x4B\x83\x7D\x83\x68\x83\x89\x83\x68\x0D\x0D\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x83\x68\x83\x8D\x83\x68\x83\x8D\x82\xA2\x82\xED\x82\xCC\x82\xD9\x82\xB5\x0D\x82\xA8\x82\xCE\x82\xAF\x82\xC5\x82\xE9\x82\xA9\x82\xE0\x81\x40\x82\xB1\x82\xED\x82\xA2\x82\xA9\x82\xE0" /* ガマドラド  ようがんドロドロいわのほし おばけでるかも　こわいかも */,
    "\x83\x70\x83\x62\x83\x73\x83\x93\x83\x79\x83\x62\x83\x67\x83\x93\x0D\x0D\x83\x72\x83\x8B\x82\xE2\x82\xB1\x82\xA4\x82\xB6\x82\xE5\x82\xA4\x82\xC8\x82\xE7\x82\xF1\x82\xC5\x82\xE9\x0D\x82\xAB\x82\xA9\x82\xA2\x82\xB6\x82\xA9\x82\xAF\x82\xCC\x81\x40\x83\x81\x83\x4A\x82\xCC\x82\xD9\x82\xB5" /* パッピンペットン  ビルやこうじょうならんでる きかいじかけの　メカのほし */,
    "\x83\x58\x83\x8B\x83\x58\x83\x6D\x81\x5B\x83\x58\x0D\x0D\x82\xE4\x82\xAB\x82\xC6\x82\xB1\x82\xA8\x82\xE8\x82\xCC\x81\x40\x82\xB3\x82\xDE\x82\xA2\x82\xD9\x82\xB5\x0D\x82\xC2\x82\xE9\x82\xC2\x82\xE9\x82\xB7\x82\xD7\x82\xC1\x82\xC4\x82\xBD\x82\xA2\x82\xD6\x82\xF1\x82\xBE" /* スルスノース  ゆきとこおりの　さむいほし つるつるすべってたいへんだ */,
    "\x83\x71\x83\x76\x83\x6D\x83\x82\x83\x58\x82\xB9\x82\xA2\x82\xBE\x82\xF1\x0D\x0D\x82\xA2\x82\xEB\x82\xF1\x82\xC8\x82\xD9\x82\xB5\x82\xAA\x81\x40\x82\xA0\x82\xC2\x82\xDC\x82\xC1\x82\xC4\x0D\x82\xD3\x82\xB5\x82\xAC\x82\xC8\x82\xB1\x82\xC6\x82\xAA\x81\x40\x82\xA8\x82\xAB\x82\xE9\x82\xA9\x82\xE0" /* ヒプノモスせいだん  いろんなほしが　あつまって ふしぎなことが　おきるかも */,
};

char *g_selectionDescriptionsEn[5] = {
    "Ribbetopia\015\015A planet covered with \015a forest of palms. Home\015to many animal species.",
    "Planet Lavatron\015\015A rocky planet with lots of\015hot lava. It can be scary. \015You might run into a ghost.",
    "Planet Techtron\015\015A planet run by machines.\015It's full of buildings and\015factories.",
    "Planet Frosticle\015\015A snowy, icy planet.\015It's very slippery - a tough\015place to get around.",
    "Hypnotron\015\015A galaxy of stars. You may\015encounter something\015amazing here.",
};

char *g_selectionDescriptionsEs[5] = {
    "Ribbetopia\015\015Planeta cubierto de \015palmeras y habitado por \015muchos animales.",
    "Planeta Lavatron\015\015Planeta rocoso, lleno de\015lava caliente. Da un poco\015de miedo por sus fantasmas.",
    "Planeta Techtron\015\015Gobernado por m\341quinas.\015Lleno de edificios y\015f\341bricas.",
    "Planeta Frosticle\015\015Planeta de nieve y hielo.\015Cuesta andar por aqu\355 \015porque resbala mucho.",
    "Hypnotron\015\015Galaxia de estrellas. Te\015encontrar\341s cosas\015alucinantes por aqu\355.",
};

char *g_selectionDescriptionsFr[5] = {
    "Ribbetopia\015\015Une plan\350te recouverte de\015palmiers. Elle abrite de\015nombreuses esp\350ces animales.",
    "Lavatron\015\015Une plan\350te rocheuse pleine\015de lave br\373lante. On peut y\015rencontrer des fant\364mes.",
    "Techtron\015\015Une plan\350te dirig\351e par les\015machines. Elle est remplie\015d'immeubles et d'usines.",
    "Frosticle\015\015C'est une plan\350te tout en\015neige et en glace, tr\350s\015glissante.",
    "Hypnotron\015\015Une galaxie d'\351toiles. Tu y\015rencontreras peut-\352tre\015quelque chose d'incroyable.",
};

char *g_selectionDescriptionsDe[5] = {
    "Ribbetopia\015\015Ein Planet, der von einem\015Palmenwald bedeckt ist.\015Heimat vieler Tierarten. ",
    "Planet Lavatron\015\015Ein steiniger Planet voller\015hei\337er Lava. Hier kann man\015gruselige Geister treffen.",
    "Planet Techtron\015\015Ein Planet der Maschinen.\015Er ist voller Geb\344ude\015und Fabriken.",
    "Planet Frostikel\015\015Ein Schnee- und Eis-Planet.\015Es ist sehr rutschig hier,\015man kommt nur schwer voran.",
    "Hypnotron\015\015Eine Galaxie voller Sterne.\015Hier kannst du vielleicht\015etwas Besonderes entdecken.",
};

char *g_selectionDescriptionsIt[5] = {
    "Ribbetopia\015\015Un pianeta ricoperto da\015foreste di palme, con\015molte specie animali.",
    "Planeta Lavatron\015\015Un pianeta roccioso ricco\015di lava fusa. Pu\362 far paura.\015Puoi incontrare un fantasma.",
    "Planeta Techtron\015\015Un pianeta governato da\015macchine e ricco di\015edifici e fabbriche.",
    "Pianeta Geloghiaccio\015\015Un pianeta gelido, innevato.\015Si scivola facilmente,\015muoversi \350 difficile.",
    "Ipnotron\015\015Una galassia di stelle.\015Qui potrai trovare qualcosa\015di straordinario.",
};

char **g_selectionDescriptions[6] = {
    g_selectionDescriptionsJp,
    g_selectionDescriptionsEn,
    g_selectionDescriptionsEs,
    g_selectionDescriptionsFr,
    g_selectionDescriptionsDe,
    g_selectionDescriptionsIt,
};

void *g_characterNameTableJapanese[20] = {
    "\x83\x76\x83\x8A\x83\x76\x83\x8A" /* プリプリ */,
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xAD\x82\xF1" /* バスケットくん */,
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1" /* ぬるぽん */,
    "\x83\x79\x83\x43\x83\x79\x83\x43" /* ペイペイ */,
    "\x83\x79\x83\x43\x83\x79\x83\x43\x82\x51" /* ペイペイ２ */,
    "\x83\x5F\x83\x8B\x82\xD0\x82\xDF" /* ダルひめ */,
    "\x83\x5F\x83\x8B\x82\xD0\x82\xDF\x82\x51" /* ダルひめ２ */,
    "\x83\x53\x83\x8B\x83\x53\x83\x93\x83\x5D\x81\x5B\x83\x89" /* ゴルゴンゾーラ */,
    "\x83\x53\x83\x8B\x83\x53\x83\x93\x83\x5D\x81\x5B\x83\x89\x82\x51" /* ゴルゴンゾーラ２ */,
    "\x83\x60\x83\x87\x83\x4C" /* チョキ */,
    "\x83\x4F\x81\x5B\x81\x45\x83\x60\x83\x87\x83\x4C\x81\x45\x83\x70\x81\x5B" /* グー・チョキ・パー */,
    "\x83\x79\x83\x93\x83\x4D\x83\x93\x83\x8D\x83\x7B" /* ペンギンロボ */,
    "\x83\x79\x83\x93\x83\x4D\x83\x93\x83\x8D\x83\x7B\x82\x51" /* ペンギンロボ２ */,
    "\x83\x7C\x83\x60\x81\x7B\x83\x5E\x83\x7D" /* ポチ＋タマ */,
    "\x83\x7C\x83\x60\x81\x7B\x83\x5E\x83\x7D\x82\x51" /* ポチ＋タマ２ */,
    "\x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C" /* アダムスキ */,
    "\x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C\x82\x51" /* アダムスキ２ */,
    "\x83\x4B\x83\x56\x83\x83\x83\x7C\x83\x93\x81\x45\x83\x80\x83\x62\x83\x4E" /* ガシャポン・ムック */,
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC" /* おうさま */,
    "\x83\x75\x81\x5B\x83\x60\x83\x93" /* ブーチン */,
};

void *g_characterNameTableEnglish[20] = {
    "Scooter",
    "Picwick",
    "Sluggy",
    "Pan-Pan",
    "Pan-Pan 2",
    "Princess Tippi",
    "Princess Tippi 2",
    "Lunk",
    "Lunk 2",
    "Pappy",
    "Pepe Pappy Papoo",
    "Sir Waddlelot",
    "Sir Waddlelot 2",
    "Sparky&Whoosh",
    "Sparky&Whoosh 2",
    "Kosmo",
    "Kosmo 2",
    "Gumbah-Goo",
    "King Hippity-Hop",
    "Captain Oinka",
};

void *g_characterNameTableSpanish[20] = {
    "Scooter",
    "Picwick",
    "Sluggy",
    "Pan-Pan",
    "Pan-Pan 2",
    "Princesa Tippi",
    "Princesa Tippi 2",
    "Lunk",
    "Lunk 2",
    "Pappy",
    "Pepe Pappy Papoo",
    "Sir Waddlelot",
    "Sir Waddlelot 2",
    "Sparky&Whoosh",
    "Sparky&Whoosh 2",
    "Kosmo",
    "Kosmo 2",
    "Gumbah-Goo",
    "Rey Hippity-Hop",
    "Capit\341n Oinka",
};

void *g_characterNameTableFrench[20] = {
    "Scooter",
    "Picwick",
    "Sluggy",
    "Pan-Pan",
    "Pan-Pan 2",
    "Princesse Tippi",
    "Princesse Tippi 2",
    "Lunk",
    "Lunk 2",
    "Papy",
    "P\351p\351 Papy Papou",
    "Sir Dandelot",
    "Sir Dandelot 2",
    "Sparky&Whoosh",
    "Sparky&Whoosh 2",
    "Kosmo",
    "Kosmo 2",
    "Gumbah-Goo",
    "Hippity-Hop 1er",
    "Capitaine Oinka",
};

void *g_characterNameTableGerman[20] = {
    "Scooter",
    "Picwick",
    "Sluggy",
    "Pan-Pan",
    "Pan-Pan 2",
    "Prinzessin Tippi",
    "Prinzessin Tippi 2",
    "Lunk",
    "Lunk 2",
    "Pappy",
    "Pepe Pappy Papoo",
    "Sir Watschelot",
    "Sir Watschelot 2",
    "Sparky&Whoosh",
    "Sparky&Whoosh 2",
    "Kosmo",
    "Kosmo 2",
    "Gumbah-Goo",
    "K\366nig Hippety-Hop",
    "Kapit\344n Oinka",
};

void *g_characterNameTableItalian[20] = {
    "Scooter",
    "Picwick",
    "Sluggy",
    "Pan-Pan",
    "Pan-Pan 2",
    "Princip. Tippi",
    "Princip. Tippi 2",
    "Lunk",
    "Lunk 2",
    "Pappy",
    "Pepe Pappy Papoo",
    "Sir Waddlelot",
    "Sir Waddlelot 2",
    "Sparky&Whoosh",
    "Sparky&Whoosh 2",
    "Kosmo",
    "Kosmo 2",
    "Gumbah-Goo",
    "Re Pon-pon",
    "Capitan Oinka",
};

void *g_characterNameTable[6] = {
    (void*)g_characterNameTableJapanese,
    (void*)g_characterNameTableEnglish,
    (void*)g_characterNameTableSpanish,
    (void*)g_characterNameTableFrench,
    (void*)g_characterNameTableGerman,
    (void*)g_characterNameTableItalian,
};

u8 g_characterPartAnims[24] = {
    0x00, 0x00, 0x06, 0x00, 0x00, 0x06, 0x06, 0x07, 0x07, 0x05, 0x05, 0x08,
    0x00, 0x07, 0x07, 0x04, 0x00, 0x05, 0x05, 0x06, 0x05, 0x05, 0xFF, 0x00,
};

char *g_saveMessageTextsJp[17] = {
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xC9\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81\x42\x90\xB3\x82\xB5\x82\xAD\x82\xB3\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xA9\x8A\x6D\x94\x46\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42" /* スロットAにメモリーカードがささっていません。正しくさされているか確認してください。 */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xCC\x82\xC5\x8F\x89\x8A\xFA\x89\xBB\x82\xAA\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48" /* スロットAのメモリーカードはデータがこわれているので初期化が必要です。初期化してもよろしいですか？ */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xCD\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42\x8D\xED\x8F\x9C\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48" /* スロットAのメモリーカードのケロケロキングＤＸのセーブデータはこわれています。削除してもよろしいですか？ */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xCC\x82\xC5\x8E\x67\x97\x70\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42" /* スロットAのメモリーカードはこわれているので使用できません。 */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xC9\x82\xCD\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x88\xC8\x8A\x4F\x82\xCC\x82\xE0\x82\xCC\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42" /* スロットAにはメモリーカード以外のものがささっています。 */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD\x97\x65\x97\xCA\x95\x73\x91\xAB\x82\xC5\x82\xB7\x83\x5A\x81\x5B\x83\x75\x82\xCD\x82\x51\x83\x74\x83\x40\x83\x43\x83\x8B\x82\x53\x83\x75\x83\x8D\x83\x62\x83\x4E\x82\xCC\x8B\xF3\x82\xAB\x82\xAA\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x93\xE0\x97\x65\x82\xF0\x90\xAE\x97\x9D\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x96\x7B\x91\xCC\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x89\xE6\x96\xCA\x82\xC5\x8D\x73\x82\xC8\x82\xC1\x82\xC4\x89\xBA\x82\xB3\x82\xA2" /* スロットAのメモリーカードは容量不足ですセーブは２ファイル４ブロックの空きが必要です。メモリーカード内容を整理するには本体のメモリーカード画面で行なって下さい */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCD\x97\x65\x97\xCA\x95\x73\x91\xAB\x82\xC5\x82\xB7\x83\x5A\x81\x5B\x83\x75\x82\xCD\x82\x51\x83\x74\x83\x40\x83\x43\x83\x8B\x82\x53\x83\x75\x83\x8D\x83\x62\x83\x4E\x82\xCC\x8B\xF3\x82\xAB\x82\xAA\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x93\xE0\x97\x65\x82\xF0\x90\xAE\x97\x9D\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x96\x7B\x91\xCC\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x89\xE6\x96\xCA\x82\xC5\x8D\x73\x82\xC8\x82\xC1\x82\xC4\x89\xBA\x82\xB3\x82\xA2" /* スロットAのメモリーカードは容量不足ですセーブは２ファイル４ブロックの空きが必要です。メモリーカード内容を整理するには本体のメモリーカード画面で行なって下さい */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x63" /* スロットAのメモリーカードを初期化しています… */,
    "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x8E\x6E\x82\xDF\x82\xBD\x8F\xEA\x8D\x87\x81\x41\x83\x51\x81\x5B\x83\x80\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48" /* このまま始めた場合、ゲームをセーブできません。よろしいですか？ */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xF0\x8D\xEC\x90\xAC\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81\x48" /* スロットAのメモリーカードにケロケロキングＤＸのセーブデータを作成しますか？ */,
    "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x83\x5A\x81\x5B\x83\x75\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42" /* データのセーブに失敗しました。 */,
    "\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xF0\x8F\xC1\x8B\x8E\x82\xB5\x82\xDC\x82\xB7\x81\x42\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48" /* ケロケロキングＤＸのセーブデータを消去します。よろしいですか？ */,
    "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x8D\xED\x8F\x9C\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42" /* データの削除に失敗しました。 */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xCC\x8F\x89\x8A\xFA\x89\xBB\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42" /* スロットAのメモリーカードの初期化に失敗しました。 */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9\x82\xCD\x95\xCA\x82\xCC\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81\x42\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48" /* スロットAのメモリーカードには別のケロケロキングＤＸのセーブデータがあります。上書きしてもよろしいですか？ */,
    "\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xE2\x96\x7B\x91\xCC\x82\xCC\x83\x70\x83\x8F\x81\x5B\x83\x7B\x83\x5E\x83\x93\x82\xC9\x82\xB3\x82\xED\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42" /* データをセーブしています。メモリーカードや本体のパワーボタンにさわらないでください。 */,
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xC9\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xDC\x82\xB7\x81\x42\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48" /* スロットAのメモリーカードにケロケロキングＤＸのデータをセーブします。よろしいですか？ */,
};

char *g_saveMessageTextsEn[19] = {
    "There is no Memory Card in Slot A.\015Cannot save game data.",
    "The Memory Card in Slot A\015contains corrupted data and\015needs to be formatted.\015Do you want to format\?",
    "The Ribbit King save file on the\015Memory Card in Slot A is corrupted.\015All previously saved data will be\015deleted. Do you want to delete\?",
    "The Memory Card in Slot A\015is damaged and cannot be used.\015Please insert a different Memory\015Card into Slot A.",
    "The device in Memory Card Slot A\015is not supported. Please insert a\015Memory Card into Slot A.",
    "Not enough free space on the Memory\015Card in Slot A. To save your game, at\015least 1 file and 2 blocks and an extra\0151 file and 2 blocks are required to\015overwrite. Existing files may be loaded\015but not overwritten. Insert another\015Memory Card into Slot A or press the\015A Button to continue without saving.",
    "Not enough free space on the Memory\015Card in Slot A. To save your game, at\015least 1 file and 2 blocks and an extra\0151 file and 2 blocks are required to\015overwrite. Existing files may be loaded\015but not overwritten. Insert another\015Memory Card into Slot A or press the\015A Button to continue without saving.",
    "Formatting Memory Card in Slot A.",
    "Once you start the game,\015you won't be able to save.",
    "Do you want to save your\015Ribbit King game data on the\015Memory Card in Slot A\?",
    "Save failed. Press the A Button\015to continue.",
    "Erase Ribbit King save data\?",
    "Erase failed.",
    "Format failed. Please insert a\015different Memory Card into Slot A.",
    "The Memory Card in Slot A contains\015other Ribbit King save data.\015Overwrite existing game file\?",
    "Saving Ribbit King game data. \015Do not touch the Memory Card\015or the POWER Button.",
    "Do you wish to save the\015Ribbit King game file onto\015the Memory Card in Slot A\?",
    "xxx",
    "Erasing Ribbit King game data.\015Do not touch the Memory Card\015or the POWER Button.",
};

char *g_saveMessageTextsEs[19] = {
    "No hay ninguna Memory Card (tarjeta de\015memoria) en la Ranura A. No se pueden\015guardar los datos del juego.",
    "La Memory Card (tarjeta de memoria) de\015la Ranura A contiene datos da\361ados y hay\015que formatearla.\015\277Quieres formatear\?",
    "El fichero de partida de Ribbit King\015de la Memory Card (tarjeta de memoria)\015de la Ranura A est\341 da\361ada.\015\277Quieres borrarla\?",
    "La Memory Card (tarjeta de memoria) de\015la Ranura A est\341 da\361ada y no puede\015utilizarse.",
    "El objeto insertado en la\015Ranura A no es v\341lido. Inserta\015una Memory Card (tarjeta de memoria).",
    "No hay espacio suficiente en la Memory\015Card (tarjeta de memoria) de la Ranura\015A. Para guardar un archivo, se necesitan\015al menos 1 archivos y 2 bloques libres.\015Para reorganizar el contenido de\015la Memory Card (tarjeta de memoria),\015ve a la pantalla Memory Card (tarjeta\015de memoria).",
    "No hay espacio suficiente en la Memory\015Card (tarjeta de memoria) de la Ranura\015A. Para guardar un archivo, se necesitan\015al menos 1 archivos y 2 bloques libres.\015Para reorganizar el contenido de\015la Memory Card (tarjeta de memoria),\015ve a la pantalla Memory Card (tarjeta\015de memoria).",
    "Formateando Memory Card\015(tarjeta de memoria) en Ranura A.",
    "Una vez comenzada la partida,\015no podr\341s guardarla.",
    "\277Quieres guardar la partida de\015Ribbit King en la Memory Card\015(tarjeta de memoria) de la Ranura A\?",
    "Error al guardar.",
    "\277Borrar datos guardados de Ribbit King\?",
    "Error al borrar.",
    "Error al formatear la Memory Card\015(tarjeta de memoria).",
    "La Memory Card (tarjeta de memoria) de\015la Ranura A contiene otros datos\015guardados de Ribbit King. \277Quieres\015sobrescribir\?",
    "Guardando datos de partida de Ribbit\015King.No toques ni la Memory Card \015(tarjeta de memoria) ni el Bot\363n POWER.",
    "\277Quieres guardar la partida de\015Ribbit King en la Memory Card\015(tarjeta de memoria) de la Ranura A\?",
    "xxx",
    "Guardando datos de partida de Ribbit\015King.No toques ni la Memory Card \015(tarjeta de memoria) ni el Bot\363n POWER.",
};

char *g_saveMessageTextsFr[17] = {
    "Aucune Memory Carte (carte m\351moire)\015dans le Slot A.\015Sauvegarde des donn\351es impossible.",
    "La Memory Card (carte m\351moire)\015dans le Slot A contient des donn\351es\015corrompues et a besoin d'\352tre format\351e.\015Voulez-vous formater \?",
    "Le fichier Ribbit King sur la Memory\015Card (carte m\351moire) dans le Slot A\015est corrompu. Voulez-vous\015l'effacer \?",
    "La Memory Card (carte m\351moire)\015dans le Slot A est endommag\351e\015et ne peut pas \352tre utilis\351e.",
    "L'objet ins\351r\351 dans le Slot A n'est\015pas valide. Remplacez-le par une\015Memory Card (carte m\351moire).",
    "Pas assez d'espace libre sur la Memory\015Card (carte m\351moire) dans le Slot A.\015Pour sauvegarder les donn\351es, 2 fichiers\015libres et 4 blocs libres sont n\351cessaires.\015Pour g\351rer le contenu de votre Memory\015Card (carte m\351moire), utilisez l'Ecran\015Memory Card (carte m\351moire).",
    "Pas assez d'espace libre sur la Memory\015Card (carte m\351moire) dans le Slot A.\015Pour sauvegarder les donn\351es, 2 fichiers\015libres et 4 blocs libres sont n\351cessaires.\015Pour g\351rer le contenu de votre Memory\015Card (carte m\351moire), utilisez l'Ecran\015Memory Card (carte m\351moire).",
    "Formatage de la Memory Card (carte\015m\351moire) dans le Slot A en cours.",
    "Une fois la partie commenc\351e,\015vous ne pourrez plus sauvegarder.",
    "Voulez-vous sauvegarder vos donn\351es\015de Ribbit King sur la Memory Card (carte\015m\351moire) dans le Slot A \?",
    "Echec de la sauvegarde.",
    "Effacer les donn\351es de sauvegarde\015de Ribbit King \?",
    "Echec de l'effacement.",
    "Echec du formatage de la Memory\015Card (carte m\351moire) dans le Slot A.",
    "La Memory Card (carte m\351moire)\015contient des donn\351es d'un autre\015jeu. Les \351craser \?",
    "Sauvegarde des donn\351es Ribbit King\015en cours. Ne pas touchez \340 la Memory\015Card (carte m\351moire) ni au bouton\015POWER.",
    "Voulez-vous sauvegarder le fichier\015Ribbit King sur la Memory Card (carte\015m\351moire) dans le Slot A \?",
};

char *g_saveMessageTextsDe[17] = {
    "Es befindet sich keine Memory Card\015(Speicherkarte) in Steckplatz A.\015Spiel kann nicht gespeichert werden.",
    "Die Memory Card (Speicherkarte) in\015Steckplatz A ist fehlerhaft und muss\015formatiert werden.\015Formatieren\?",
    "Die Ribbit King-Spielstand auf der\015Memory Card (Speicherkarte) in\015Steckplatz A ist fehlerhaft.\015Die Datei muss gel\366scht werden.\015M\366chten Sie l\366schen\?",
    "Die Memory Card (Speicherkarte)\015in Steckplatz A ist besch\344digt und\015kann nicht verwendet werden.",
    "Das Objekt in Steckplatz A wird nicht\015als Memory Card (Speicherkarte) erkannt.\015Bitte stecken Sie eine Memory Card\015(Speicherkarte) ein.",
    "Nicht gen\374gend Platz auf der Memory Card(Speicherkarte) in Steckplatz A. Um zu\015speichern, werden 2 freie Dateien und 4\015freie Bl\366cke ben\366tigt. Bitte rufen Sie den\015Memory Card (Speicherkarten)-Bildschirmauf, um die Inhalte Ihrer Memory\015Card (Speicherkarte) zu verwalten. ",
    "Nicht gen\374gend Platz auf der Memory Card(Speicherkarte) in Steckplatz A. Um zu\015speichern, werden 2 freie Dateien und 4\015freie Bl\366cke ben\366tigt. Bitte rufen Sie den\015Memory Card (Speicherkarten)-Bildschirmauf, um die Inhalte Ihrer Memory\015Card (Speicherkarte) zu verwalten. ",
    "Die Memory Card (Speicherkarte) in\015Steckplatz A wird formatiert.",
    "Nach dem Spielstart kann nicht\015mehr abgespeichert werden.",
    "Sollen die Ribbit King-Spieldaten auf\015der Memory Card (Speicherkarte) in\015Steckplatz A gespeichert werden\?",
    "Speichern gescheitert",
    "Ribbit King-Spieldaten l\366schen\?",
    "L\366schen gescheitert.",
    "Die Memory Card (Speicherkarte) in\015Steckplatz A konnte nicht formatiert\015werden.",
    "Die Memory Card (Speicherkarte) in\015Steckplatz A enth\344lt andere Ribbit King-\015Spieldaten.\015Bestehende Datei \374berschreiben\?",
    "Ribbit King-Spieldaten werden\015gespeichert. Bitte Memory Card\015(Speicherkarte) in Steckplatz A nicht\015entfernen und nicht den Powerschalter\015bet\344tigen.",
    "Soll der Ribbit King-Spielstand auf der\015Memory Card (Speicherkarte) in\015Steckplatz A gespeichert werden\?",
};

char *g_saveMessageTextsIt[17] = {
    "Nello Slot A non \350 inserita alcuna\015Memory Card (Scheda Memoria).",
    "La Memory Card (Scheda Memoria) nello\015Slot A contiene dati danneggiati e deve\015essere formattata. Vuoi formattarla\?",
    "I dati di gioco di Ribbit King\015che vuoi caricare dalla Memory Card\015(Scheda Memoria) nello Slot A sono\015danneggiati e devono essere\015cancellati.",
    "La Memory Card (Scheda Memoria) nello\015Slot A \350 danneggiata e non pu\362 essere\015usata.",
    "Nello Slot A \350 inserito un altro\015oggetto. Inserisci una Memory Card\015(Scheda Memoria).",
    "Spazio insufficente sulla Memory Card\015(Scheda Memoria) nello Slot A.\015Servono 2 file e 4 blocchi vuoti. Per\015organizzare i dati della Memory Card\015(Scheda Memoria) utilizza lo schermo\015Memory Card (Scheda Memoria).",
    "Spazio insufficente sulla Memory Card\015(Scheda Memoria) nello Slot A.\015Servono 2 file e 4 blocchi vuoti. Per\015organizzare i dati della Memory Card\015(Scheda Memoria) utilizza lo schermo\015Memory Card (Scheda Memoria).",
    "Formattazione della Memory Card\015(Scheda Memoria) nello Slot A.",
    "Se inizierai a giocare, non potrai\015salvare.",
    "Vuoi salvare i tuoi dati di Ribbit King\015sulla Memory Card (Scheda Memoria)\015nello Slot A\?",
    "Salvataggio fallito.",
    "Vuoi eliminare i dati salvati di Ribbit\015King\?",
    "Eliminazione fallita.",
    "Impossibile formattare la Memory Card\015(Scheda Memoria) nello Slot A.",
    "La Memory Card (Scheda Memoria) nello\015Slot A contiene altri dati salvati di\015Ribbit King. Vuoi sovrascrivere i dati\015esistenti\?",
    "Salvataggio dati di Ribbit King. Non\015toccare la Memory Card (Scheda\015Memoria) o il pulsante POWER.",
    "Vuoi salvare i dati di Ribbit King\015sulla Memory Card (Scheda Memoria)\015nello Slot A\?",
};

char **g_saveMessageTexts[6] = {
    g_saveMessageTextsJp,
    g_saveMessageTextsEn,
    g_saveMessageTextsEs,
    g_saveMessageTextsFr,
    g_saveMessageTextsDe,
    g_saveMessageTextsIt,
};

char *g_helpPopupTexts0Jp[3] = {
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD" /* せんたく */,
    "\x82\xAF\x82\xC1\x82\xC4\x82\xA2" /* けってい */,
    "\x82\xE0\x82\xC7\x82\xE9" /* もどる */,
};

char *g_helpPopupTexts1Jp[3] = {
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD" /* せんたく */,
    "\x82\xCD\x82\xB6\x82\xDF\x82\xE9" /* はじめる */,
    "\x82\xE0\x82\xC7\x82\xE9" /* もどる */,
};

char *g_helpPopupTexts2Jp[3] = {
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD" /* せんたく */,
    "\x82\xAF\x82\xB7" /* けす */,
    "\x82\xE0\x82\xC7\x82\xE9" /* もどる */,
};

char *g_windPromptJp[2] = { "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\x81\x5E\x82\xA9\x82\xBA\x82\xCC\x82\xA0\x82\xE8\x81\x45\x82\xC8\x82\xB5" /* せんたく／かぜのあり・なし */, "\x82\xAF\x82\xC1\x82\xC4\x82\xA2" /* けってい */ };

char *g_helpPopupTexts4Jp[3] = {
    "\x82\xD6\x82\xF1\x82\xB1\x82\xA4" /* へんこう */,
    "\x82\xB1\x82\xEA\x82\xC5\x82\x6E\x82\x6A\x81\x49" /* これでＯＫ！ */,
    "\x82\xE0\x82\xC7\x82\xE9" /* もどる */,
};

char *g_helpPopupTexts5Jp[5] = {
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xF0\x82\xD0\x82\xE7\x82\xAD" /* バスケットをひらく */,
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\x82\xC9\x82\xEA\x82\xF1\x82\xE7\x82\xAD\x81\x69\x83\x5A\x81\x5B\x83\x75\x81\x6A" /* おうさまにれんらく（セーブ） */,
    "\x83\x4D\x83\x83\x83\x89\x83\x8A\x81\x5B\x82\xF0\x82\xDD\x82\xE9" /* ギャラリーをみる */,
    "\x83\x51\x81\x5B\x83\x80\x82\xF0\x82\xE2\x82\xDF\x82\xE9" /* ゲームをやめる */,
    "\x83\x56\x83\x87\x83\x62\x83\x73\x83\x93\x83\x4F\x81\x45\x83\x4F\x83\x62\x83\x59" /* ショッピング・グッズ */,
};

char *g_helpPopupTexts6Jp[3] = {
    "\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA8\x82\xED\x82\xE9" /* セーブしておわる */,
    "\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC8\x82\xA2\x82\xC5\x82\xA8\x82\xED\x82\xE9" /* セーブしないでおわる */,
    "\x82\xE0\x82\xC7\x82\xE9" /* もどる */,
};

char *g_helpPopupTexts0En[3] = {
    "Select",
    "OK",
    "Return",
};

char *g_helpPopupTexts1En[3] = {
    "Select",
    "Start",
    "Return",
};

char *g_helpPopupTexts2En[3] = {
    "Select",
    "Delete",
    "Return",
};

char *g_helpPopupTexts4En[3] = {
    "Select",
    "Done!",
    "Return",
};

char *g_windPromptEn[2] = { "Select - Wind / No wind", "OK" };

char *g_helpPopupTexts5En[4] = {
    "Open Picwick's Menu",
    "Contact the King (Save Game)",
    "View Gallery",
    "Quit Game",
};

char *g_helpPopupTexts6En[3] = {
    "Save and Quit",
    "Quit without saving",
    "Return",
};

char *g_helpPopupTexts0Es[3] = {
    "Selecc.",
    "Aceptar",
    "Volver",
};

char *g_helpPopupTexts1Es[3] = {
    "Selecc.",
    "Comenzar",
    "Volver",
};

char *g_helpPopupTexts2Es[3] = {
    "Selecc.",
    "Borrar",
    "Volver",
};

char *g_helpPopupTexts4Es[3] = {
    "Selecc.",
    "\241Hecho!",
    "Volver",
};

char *g_windPromptEs[2] = { "Selecc. / Viento \267 Sin vie.", "Aceptar" };

char *g_helpPopupTexts5Es[4] = {
    "Abre el men\372 de Picwick",
    "Ver al rey (Guardar)",
    "Ver galer\355a",
    "Abandonar",
};

char *g_helpPopupTexts6Es[3] = {
    "Guardar y salir",
    "Salir sin guardar",
    "Volver",
};

char *g_helpPopupTexts0Fr[3] = {
    "Choisir",
    "OK",
    "Retour",
};

char *g_helpPopupTexts1Fr[3] = {
    "Choisir",
    "D\351marrer",
    "Retour",
};

char *g_helpPopupTexts2Fr[3] = {
    "Choisir",
    "SUPPR",
    "Retour",
};

char *g_windPromptFr[2] = { "Choisir / Vent \267 0 vent", "OK" };

char *g_helpPopupTexts4Fr[3] = {
    "Choisir",
    "Termin\351 !",
    "Retour",
};

char *g_helpPopupTexts5Fr[4] = {
    "Ouvrir le menu de Picwick",
    "Contacter le Roi (svg)",
    "Galerie",
    "Quitter le jeu",
};

char *g_helpPopupTexts6Fr[3] = {
    "Svg et quitter",
    "Quitter sans svg",
    "Retour",
};

char *g_helpPopupTexts0De[3] = {
    "W\344hlen",
    "OK",
    "Zur\374ck",
};

char *g_helpPopupTexts1De[3] = {
    "W\344hlen",
    "Start",
    "Zur\374ck",
};

char *g_helpPopupTexts2De[3] = {
    "W\344hlen",
    "L\366schen",
    "Zur\374ck",
};

char *g_helpPopupTexts4De[3] = {
    "W\344hlen",
    "Fertig!",
    "Zur\374ck",
};

char *g_windPromptDe[2] = { "W\344hlen / Wind \267 Kein Wind", "OK" };

char *g_helpPopupTexts5De[4] = {
    "Picwicks Men\374 \366ffnen",
    "Den K\366nig kontaktieren (speichern)",
    "Galerie ansehen",
    "Spiel beenden",
};

char *g_helpPopupTexts6De[3] = {
    "Speichern, beenden",
    "Ohne, beenden",
    "Zur\374ck",
};

char *g_helpPopupTexts0It[3] = {
    "Scegli",
    "OK",
    "Indietro",
};

char *g_helpPopupTexts1It[3] = {
    "Scegli",
    "Inizia",
    "Indietro",
};

char *g_helpPopupTexts2It[3] = {
    "Scegli",
    "Elimina",
    "Indietro",
};

char *g_helpPopupTexts4It[3] = {
    "Scegli",
    "Fatto!",
    "Indietro",
};

char *g_windPromptIt[2] = { "Scegli / Vento \267 No vento", "OK" };

char *g_helpPopupTexts5It[4] = {
    "Apri il menu di Picwick",
    "Contatta il Re (salva)",
    "Galleria",
    "Esci",
};

char *g_helpPopupTexts6It[3] = {
    "Salva ed esci",
    "Esci senza salvare",
    "Indietro",
};

char *g_scoreboardStyleTexts[4] = {
    "\x82\xA8\x82\xE0\x82\xBF\x82\xE1" /* おもちゃ */,
    "\x83\x49\x83\x75\x83\x57\x83\x46" /* オブジェ */,
    "\x82\xA8\x82\xB5\x82\xE1\x82\xEA" /* おしゃれ */,
    "\x82\xE0\x82\xE6\x82\xA4\x82\xAA\x82\xA6" /* もようがえ */,
};

char *g_hintItems00[10] = {
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD" /* プリプリケロぐるみ */,
    "\x83\x76\x83\x8A\x83\x93\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD" /* プリンケロぐるみ */,
    "\x83\x79\x83\x43\x83\x79\x83\x43\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD" /* ペイペイケロぐるみ */,
    "\x83\x73\x81\x5B\x83\x5E\x83\x93\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD" /* ピータンケロぐるみ */,
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD" /* ぬるぽんケロぐるみ */,
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD" /* ぬるぴんケロぐるみ */,
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x83\x41\x83\x71\x83\x8B\x82\xBF\x82\xE1\x82\xF1" /* ぬるぽんアヒルちゃん */,
    "\x83\x50\x83\x8D\x83\x74\x83\x6E\x83\x93\x83\x7D\x81\x5B\x83\x47\x83\x4C\x83\x58\x83\x67\x83\x89" /* ケロフハンマーエキストラ */,
    "\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x58\x81\x5B\x83\x70\x81\x5B\x44X" /* ケロキンスーパーDX */,
    "\x83\x52\x83\x8D\x83\x52\x83\x8D\x83\x52\x83\x7E\x83\x62\x83\x4E" /* コロコロコミック */,
};

char *g_hintItems10[10] = {
    "\x83\x50\x83\x8D\x83\x74\x83\x7D\x83\x93\x81\x45\x83\x7C\x83\x62\x83\x76" /* ケロフマン・ポップ */,
    "\x83\x50\x83\x8D\x83\x74\x83\x7D\x83\x58\x83\x63\x83\x8A\x81\x5B" /* ケロフマスツリー */,
    "\x83\x5F\x83\x8B\x82\xD0\x82\xDF\x81\x45\x83\x7C\x83\x62\x83\x76" /* ダルひめ・ポップ */,
    "\x83\x72\x83\x6A\x81\x5B\x83\x8B\x82\xD3\x82\xAD\x82\xE7\x82\xDC\x82\xB5\x83\x77\x83\x72" /* ビニールふくらましヘビ */,
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x82\xCC\x83\x4D\x83\x5E\x81\x5B" /* プリプリのギター */,
    "\x82\x50\x82\x4F\x82\x4F\x83\x6F\x83\x75\x83\x8B\x82\xDA\x82\xF1\x82\xDA\x82\xE8" /* １００バブルぼんぼり */,
    "\x82\xC2\x82\xE8\x82\xB3\x82\xB0UFO" /* つりさげUFO */,
    "\x82\xA8\x82\xE0\x82\xBF\x82\xE1\x82\xCC\x83\x45\x81\x5B\x83\x73\x81\x5B" /* おもちゃのウーピー */,
    "\x83\x7D\x83\x93\x83\x82\x83\x58\x83\x4A\x81\x5B\x83\x79\x83\x62\x83\x67" /* マンモスカーペット */,
    "\x83\x49\x83\x49\x83\x4F\x83\x60\x83\x41\x83\x69\x83\x4A\x81\x5B\x83\x79\x83\x62\x83\x67" /* オオグチアナカーペット */,
};

char *g_hintItems20[6] = {
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x82\xCC\x83\x4E\x83\x8A\x83\x58\x83\x7D\x83\x58\x83\x4C\x83\x83\x83\x62\x83\x76" /* プリプリのクリスマスキャップ */,
    "\x82\xA4\x82\xF1\x82\xBF\x82\xE1\x82\xF1\x83\x4C\x83\x83\x83\x62\x83\x76" /* うんちゃんキャップ */,
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xCC\x83\x4E\x83\x8A\x83\x58\x83\x7D\x83\x58\x83\x4C\x83\x83\x83\x62\x83\x76" /* バスケットのクリスマスキャップ */,
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\x83\x4E\x83\x8A\x83\x58\x83\x7D\x83\x58\x83\x4C\x83\x83\x83\x62\x83\x76" /* ぬるぽんのクリスマスキャップ */,
    "\x83\x6E\x83\x69\x82\xDF\x82\xAA\x82\xCB" /* ハナめがね */,
    "\x83\x6E\x83\x47\x83\x58\x83\x65\x83\x62\x83\x4A\x81\x5B" /* ハエステッカー */,
};

char *g_hintItems26[8] = {
    "\x83\x4A\x83\x47\x83\x8B\x82\xBF\x82\xE1\x82\xF1\x82\xA9\x82\xD7\x82\xAA\x82\xDD" /* カエルちゃんかべがみ */,
    "\x83\x4F\x81\x5B\x83\x60\x83\x87\x83\x4C\x83\x70\x81\x5B\x82\xA9\x82\xD7\x82\xAA\x82\xDD" /* グーチョキパーかべがみ */,
    "\x83\x74\x83\x8D\x83\x62\x83\x4D\x81\x5B\x83\x4C\x83\x83\x83\x6D\x83\x93\x82\xA9\x82\xD7\x82\xAA\x82\xDD" /* フロッギーキャノンかべがみ */,
    "\x82\xA8\x82\xB5\x82\xE5\x82\xA4\x82\xAA\x82\xC2\x81\x45\x83\x63\x83\x41\x81\x5B" /* おしょうがつ・ツアー */,
    "\x83\x71\x83\x76\x83\x6D\x83\x82\x83\x58\x81\x45\x83\x63\x83\x41\x81\x5B" /* ヒプノモス・ツアー */,
    "\x83\x6E\x83\x8F\x83\x43\x81\x45\x83\x63\x83\x41\x81\x5B" /* ハワイ・ツアー */,
    "\x83\x58\x83\x8B\x83\x58\x83\x6D\x81\x5B\x83\x58\x81\x45\x83\x63\x83\x41\x81\x5B" /* スルスノース・ツアー */,
    "\x83\x66\x83\x6F\x83\x4C\x83\x85\x81\x5B\x83\x75\x81\x45\x83\x63\x83\x41\x81\x5B" /* デバキューブ・ツアー */,
};

char **g_helpPopupTexts0[6] = {
    (void*)g_helpPopupTexts0Jp,
    (void*)g_helpPopupTexts0En,
    (void*)g_helpPopupTexts0Es,
    (void*)g_helpPopupTexts0Fr,
    (void*)g_helpPopupTexts0De,
    (void*)g_helpPopupTexts0It,
};

char **g_helpPopupTexts1[6] = {
    (void*)g_helpPopupTexts1Jp,
    (void*)g_helpPopupTexts1En,
    (void*)g_helpPopupTexts1Es,
    (void*)g_helpPopupTexts1Fr,
    (void*)g_helpPopupTexts1De,
    (void*)g_helpPopupTexts1It,
};

char **g_helpPopupTexts2[6] = {
    (void*)g_helpPopupTexts2Jp,
    (void*)g_helpPopupTexts2En,
    (void*)g_helpPopupTexts2Es,
    (void*)g_helpPopupTexts2Fr,
    (void*)g_helpPopupTexts2De,
    (void*)g_helpPopupTexts2It,
};

char **g_helpPopupTexts3[6] = {
    (void*)g_windPromptJp,
    (void*)g_windPromptEn,
    (void*)g_windPromptEs,
    (void*)g_windPromptFr,
    (void*)g_windPromptDe,
    (void*)g_windPromptIt,
};

char **g_helpPopupTexts4[6] = {
    (void*)g_helpPopupTexts4Jp,
    (void*)g_helpPopupTexts4En,
    (void*)g_helpPopupTexts4Es,
    (void*)g_helpPopupTexts4Fr,
    (void*)g_helpPopupTexts4De,
    (void*)g_helpPopupTexts4It,
};

char **g_helpPopupTexts5[6] = {
    (void*)g_helpPopupTexts5Jp,
    (void*)g_helpPopupTexts5En,
    (void*)g_helpPopupTexts5Es,
    (void*)g_helpPopupTexts5Fr,
    (void*)g_helpPopupTexts5De,
    (void*)g_helpPopupTexts5It,
};

char **g_helpPopupTexts6[6] = {
    (void*)g_helpPopupTexts6Jp,
    (void*)g_helpPopupTexts6En,
    (void*)g_helpPopupTexts6Es,
    (void*)g_helpPopupTexts6Fr,
    (void*)g_helpPopupTexts6De,
    (void*)g_helpPopupTexts6It,
};

/* The Japanese options help. Nothing references it, so the compiler drops the
 * array, but its two lines are already pooled here, ahead of the other
 * languages' help text, as in retail. */
static char *sOptionsHelpTextJp[2] = { "\x83\x54\x83\x45\x83\x93\x83\x68\x82\xCC\x83\x58\x83\x65\x83\x8C\x83\x49\x81\x5E\x83\x82\x83\x6D\x83\x89\x83\x8B\x82\xF0\x81\x40\x82\xAB\x82\xE8\x82\xA9\x82\xA6\x82\xDC\x82\xB7\x81\x42" /* サウンドのステレオ／モノラルを　きりかえます。 */, "\x82\xB5\x82\xF1\x82\xC7\x82\xA4\x82\xAB\x82\xCC\x82\xA4\x82\xCC\x82\x6E\x82\x6D\x81\x5E\x82\x6E\x82\x65\x82\x65\x82\xF0\x81\x40\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81\x42" /* しんどうきのうのＯＮ／ＯＦＦを　せっていします。 */ };

char *g_optionsHelpTextEn[4][2] = {
    {"Switch between Stereo and Mono", NULL},
    {"Adjust BGM Volume", "Low \267 \267 \267 \267 High"},
    {"Adjust Sound Effects Volume", "Low \267 \267 \267 \267 High"},
    {"Rumble On/Off", NULL},
};

char *g_optionsHelpTextEs[4][2] = {
    {"Elegir entre mono y est\351reo", NULL},
    {"Ajustar volumen m\372sica", "Bajo \267 \267 \267 \267 Alto"},
    {"Regular volumen efectos de sonido", "Bajo \267 \267 \267 \267 Alto"},
    {"Vibraci\363n S\355/No", NULL},
};

char *g_optionsHelpTextFr[4][2] = {
    {"Contr\364le st\351r\351o/mono", NULL},
    {"R\351gler volume MdF", "Faible \267 \267 \267 \267 Fort"},
    {"R\351gler volume effets sonores", "Faible \267 \267 \267 \267 Fort"},
    {"Vibration Oui/Non", NULL},
};

char *g_optionsHelpTextDe[4][2] = {
    {"Stereo/Mono w\344hlen", NULL},
    {"Musiklautst\344rke einstellen", "Niedrig \267 \267 \267 \267 Hoch"},
    {"Effektlautst\344rke einstellen", "Niedrig \267 \267 \267 \267 Hoch"},
    {"Rumble An/Aus", NULL},
};

char *g_optionsHelpTextIt[4][2] = {
    {"Scegli stereo o mono", NULL},
    {"Regola il volume della musica", "Basso \267 \267 \267 \267 Alto"},
    {"Regola il volume degli effetti", "Basso \267 \267 \267 \267 Alto"},
    {"Attiva/disattiva la funz. Rumble ", NULL},
};

u8 g_fuvConflicts[34][4] = {
    { 53, 55, 0, 0 },
    { 54, 56, 0, 0 },
    { 51, 55, 0, 0 },
    { 52, 56, 0, 0 },
    { 51, 53, 0, 0 },
    { 52, 54, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 60, 0, 0, 0 },
    { 59, 0, 0, 0 },
    { 62, 63, 0, 0 },
    { 61, 63, 0, 0 },
    { 61, 62, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 67, 68, 0, 0 },
    { 66, 68, 0, 0 },
    { 66, 67, 0, 0 },
    { 70, 0, 0, 0 },
    { 69, 0, 0, 0 },
    { 72, 0, 0, 0 },
    { 71, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 78, 79, 0, 0 },
    { 77, 79, 0, 0 },
    { 77, 78, 0, 0 },
    { 81, 82, 83, 84 },
    { 80, 82, 83, 84 },
    { 80, 81, 83, 84 },
    { 80, 81, 82, 84 },
    { 80, 81, 82, 83 },
};

char *g_helpPopupLines0[6] = {
    "\x83\x7B\x83\x67\x83\x8B\x83\x4C\x83\x83\x83\x62\x83\x76\x83\x51\x83\x62\x83\x67\x81\x49" /* ボトルキャップゲット！ */,
    "New BottleCap!",
    "\241Nueva chapa!",
    "Nouvelle capsule !",
    "Neue Flaschenkrone!",
    "Nuovo oggetto",
};

char *g_helpPopupLines1[6] = {
    "\x83\x7B\x83\x67\x83\x8B\x83\x4C\x83\x83\x83\x62\x83\x76\x83\x51\x83\x62\x83\x67\x81\x49" /* ボトルキャップゲット！ */,
    "Got a new clip!",
    "Un nuevo video clip!",
    "Nouv BottleCap",
    "Neu BottleCap",
    "New BottleCap",
};

TextLinePair g_pauseMenuPrompts[6] = {
    {"\x82\xC2\x82\xC3\x82\xAF\x82\xE9" /* つづける */, "\x82\xE2\x82\xDF\x82\xE9" /* やめる */},
    {"       CONTINUE", "           QUIT"},
    {"      Continuar", "      Abandonar"},
    {"      Continuer", "       Quitter"},
    {"        Weiter", "       Beenden"},
    {"       Continua", "         Esci"},
};

TextLinePair g_confirmPrompts[6] = {
    {"\x82\xCD\x82\xA2" /* はい */, "\x82\xA2\x82\xA2\x82\xA6" /* いいえ */},
    {"            Yes", "             No"},
    {"             S\355 ", "            No"},
    {"            Oui", "            Non"},
    {"             Ja", "            Nein"},
    {"             S\354 ", "            No"},
};

TextLinePair g_saveCrawlLines[6] = {
    {"\x82\xCD\x82\xA2" /* はい */, "\x82\xA2\x82\xA2\x82\xA6" /* いいえ */},
    {"Yes", "No"},
    {" S\355 ", "No"},
    {"Oui", "Non"},
    {"Ja", "Nein"},
    {" S\354 ", "No"},
};

char *g_saveSlotLabels[6][2] = {
    {"\x83\x76\x83\x8C\x83\x43\x82\xB6\x82\xA9\x82\xF1" /* プレイじかん */, "\x82\xA8\x82\xA9\x82\xCB" /* おかね */},
    {"Play Time", "Money"},
    {"  Tiempo", "Dinero"},
    {"Temps de jeu", "Argent"},
    {"Spielzeit", "Geld"},
    {"Tempo gioco", "Denaro"},
};

char *g_saveSlotEmptyLabels[6] = {
    "\x82\xCD\x82\xB6\x82\xDF\x82\xA9\x82\xE7" /* はじめから */,
    " NEW",
    " NUE",
    " NOUV",
    " NEU",
    "NUOVO",
};

char *g_playerNumberStrings[2] = { "1", "2" };

char *g_levelMessageFormats[6][3] = {
    {
        "",
        "",
        "",
    },
    {
        "The analog controller in controller port %s is",
        "not detected. Please insert an analog controller",
        "and press the START button to continue.",
    },
    {
        "El mando del puerto de mando %s ha sido extraido.",
        "Inserta de nuevo el mando y pulsa el bot\363n START",
        "para continuar.",
    },
    {
        "La manette dans le port de manette N\260%s a \351t\351 retir\351e. ",
        "R\351ins\351rer la manette et appuyer sur START pour continuer.",
        "",
    },
    {
        "Der Controller in Controller-Steckplatz %s wurde entfernt.",
        "Bitte Controller wieder einstecken und START-Taste dr\374cken,",
        "um fortzufahren.",
    },
    {
        "Il controller nell'ingresso controller %s e' stato rimosso.",
        "Ricollega il controller e premi il tasto START per continuare.",
        "",
    },
};

VsSetupStringTable g_vsSetupStringTableJapanese = {
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\n\x82\xA2\x82\xEA\x82\xE9\x81\x5E\x82\xCD\x82\xB8\x82\xB7\n\x82\xE0\x82\xC7\x82\xE9" /* せんたく いれる／はずす もどる */, 
    "\x83\x54\x83\x45\x83\x93\x83\x68\x82\xCC\x83\x58\x83\x65\x83\x8C\x83\x49\x81\x5E\x83\x82\x83\x6D\x83\x89\x83\x8B\x82\xF0\x81\x40\x82\xAB\x82\xE8\x82\xA9\x82\xA6\x82\xDC\x82\xB7\x81\x42" /* サウンドのステレオ／モノラルを　きりかえます。 */, 
    "\x82\x61\x82\x66\x82\x6C\x82\xCC\x82\xA8\x82\xF1\x82\xE8\x82\xE5\x82\xA4\x82\xF0\x81\x40\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81\x42\n\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81\x40\x81\x45\x81\x45\x81\x45\x81\x45\x81\x40\x82\xA8\x82\xA8\x82\xAB\x82\xA2" /* ＢＧＭのおんりょうを　せっていします。 ちいさい　・・・・　おおきい */, 
    "\x82\x72\x82\x64\x82\xCC\x82\xA8\x82\xF1\x82\xE8\x82\xE5\x82\xA4\x82\xF0\x81\x40\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81\x42\n\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81\x40\x81\x45\x81\x45\x81\x45\x81\x45\x81\x40\x82\xA8\x82\xA8\x82\xAB\x82\xA2" /* ＳＥのおんりょうを　せっていします。 ちいさい　・・・・　おおきい */, 
    "\x82\xB5\x82\xF1\x82\xC7\x82\xA4\x82\xAB\x82\xCC\x82\xA4\x82\xCC\x82\x6E\x82\x6D\x81\x5E\x82\x6E\x82\x65\x82\x65\x82\xF0\x81\x40\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81\x42" /* しんどうきのうのＯＮ／ＯＦＦを　せっていします。 */, 
    "\x82\xD6\x82\xF1\x82\xB1\x82\xA4\n\x82\xE0\x82\xC7\x82\xE9" /* へんこう もどる */, 
    "\x82\x53\x83\x7A\x81\x5B\x83\x8B\x82\xCC\x81\x40\x83\x67\x81\x5B\x83\x5E\x83\x8B\x83\x58\x83\x52\x83\x41\x82\xAA\x81\x40\x82\xA2\x82\xBF\x82\xCE\x82\xF1\n\x82\xBD\x82\xA9\x82\xA9\x82\xC1\x82\xBD\x81\x40\x83\x76\x83\x8C\x81\x5B\x83\x84\x81\x5B\x82\xAA\x81\x40\x82\xA9\x82\xBF\x82\xDC\x82\xB7\x81\x42\n\x81\x69\x82\x50\x81\x60\x82\x53\x83\x76\x83\x8C\x81\x5B\x83\x84\x81\x5B\x82\xC5\x81\x40\x82\xA0\x82\xBB\x82\xD7\x82\xDC\x82\xB7\x81\x6A" /* ４ホールの　トータルスコアが　いちばん たかかった　プレーヤーが　かちます。 （１～４プレーヤーで　あそべます） */, 
    "\x83\x7A\x81\x5B\x83\x8B\x82\xB2\x82\xC6\x82\xCC\x83\x58\x83\x52\x83\x41\x82\xC5\x81\x40\x82\xA9\x82\xBF\x82\xDC\x82\xAF\x82\xF0\x82\xAB\x82\xDF\x82\xC4\x82\xA2\x82\xAB\n\x82\xA9\x82\xC1\x82\xBD\x83\x7A\x81\x5B\x83\x8B\x82\xAA\x81\x40\x82\xA8\x82\xA8\x82\xA2\x83\x76\x83\x8C\x81\x5B\x83\x84\x81\x5B\x82\xAA\x82\xA9\x82\xBF\x82\xDC\x82\xB7\x81\x42\n\x81\x69\x82\x51\x83\x76\x83\x8C\x81\x5B\x83\x84\x81\x5B\x82\xE6\x82\xA4\x81\x6A" /* ホールごとのスコアで　かちまけをきめていき かったホールが　おおいプレーヤーがかちます。 （２プレーヤーよう） */, 
    "-VSETHELP1 ", 
    "-VSETHELP2 ", 
    "\x82\xA8\x82\xA9\x82\xCB\x82\xAA\x81\x40\x82\xBD\x82\xE8\x82\xDC\x82\xB9\x82\xF1" /* おかねが　たりません */, 
    "\x82\xB1\x82\xCC\x83\x41\x83\x43\x83\x65\x83\x80\x82\xCD\x81\x40\x82\x58\x82\x58\x82\xB1\x81\x40\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x82\xCC\x82\xC5\n\x82\xB1\x82\xEA\x82\xA2\x82\xB6\x82\xE5\x82\xA4\x81\x40\x82\xE0\x82\xC4\x82\xDC\x82\xB9\x82\xF1" /* このアイテムは　９９こ　ありますので これいじょう　もてません */, 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\n\x82\xAF\x82\xC1\x82\xC4\x82\xA2\n\x82\xE0\x82\xC7\x82\xE9" /* せんたく けってい もどる */, 
    { "\x83\x4A\x83\x47\x83\x8B\x82\xC9\x81\x40\x82\xBD\x82\xD7\x82\xB3\x82\xB9\x82\xE9" /* カエルに　たべさせる */, "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xF0\x81\x40\x82\xC2\x82\xA9\x82\xA4" /* アイテムを　つかう */, "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xF0\x81\x40\x82\xCD\x82\xB8\x82\xB7" /* アイテムを　はずす */, "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xF0\x81\x40\x82\xC6\x82\xE8\x82\xA9\x82\xA6\x82\xE9" /* アイテムを　とりかえる */, "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xAA\x81\x40\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1" /* アイテムが　ありません */, "\x82\xB5\x82\xE6\x82\xA4\x82\xBF\x82\xE3\x82\xA4" /* しようちゅう */, "\x83\x4A\x83\x47\x83\x8B\x82\xF0\x81\x40\x82\xC6\x82\xE8\x82\xA9\x82\xA6\x82\xE9" /* カエルを　とりかえる */ }, 
    { "\x83\x50\x83\x8D\x83\x74\x83\x60\x83\x83\x83\x93\x83\x73\x83\x49\x83\x93\x82\xF0\x82\xDF\x82\xB4\x82\xB7\x83\x82\x81\x5B\x83\x68\x82\xC5\x82\xB7\x81\x42\n\x81\x69\x82\xD0\x82\xC6\x82\xE8\x82\xE6\x82\xA4\x81\x6A" /* ケロフチャンピオンをめざすモードです。 （ひとりよう） */, "\x83\x4C\x83\x83\x83\x89\x83\x4E\x83\x5E\x81\x5B\x82\xF0\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE\x90\xED\x82\xB5\x82\xDC\x82\xB7\x81\x42\n\x81\x69\x82\xD0\x82\xC6\x82\xE8\x81\x60\x82\x53\x82\xC9\x82\xF1\x82\xE6\x82\xA4\x81\x6A" /* キャラクターをえらんで対戦します。 （ひとり～４にんよう） */, "-MODEOPT" }, 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\n\x82\xAF\x82\xC1\x82\xC4\x82\xA2\n\x82\xE0\x82\xC7\x82\xE9" /* せんたく けってい もどる */, 
};

VsSetupStringTable g_vsSetupStringTableEnglish = {
    "Select\012Add/Remove\012Return", 
    "Switch between Stereo and Mono", 
    "Adjust BGM Volume\012Low \267 \267 \267 \267 High", 
    "Adjust Sound Effects Volume\012Low \267 \267 \267 \267 High", 
    "Rumble On/Off ", 
    "Change\012Return", 
    "The player with the highest total score\012after 4 holes wins. (1 to 4 players)", 
    "After each hole, a winner is picked by high\012score. Whoever wins the most holes wins\012the game. (For 2 players)", 
    "Select\012OK\012Return", 
    "Select\012Add/Remove\012Done!", 
    "Need more C's", 
    "You have 99 of these items\012and can't hold anymore.", 
    "Select\012OK\012Return", 
    { "Feed frogs", "Use items", "Remove from list", "Swap items", "No item", "In use", "Swap frogs" }, 
    { "Try to become the Frolf Champion!\012(1 player)", "Select a character and compete.\012(1 to 4 players)", "Rule: The first player to win one hole\012wins the game. (Up to 4 holes)" }, 
    "Select\012OK\012Return", 
};

VsSetupStringTable g_vsSetupStringTableSpanish = {
    "Selecc.\012A\361adir/Borrar\012Volver", 
    "Elegir entre mono y est\351reo", 
    "Ajustar volumen m\372sica\012Bajo \267 \267 \267 \267 Alto", 
    "Regular volumen efectos de sonido\012Bajo \267 \267 \267 \267 Alto", 
    "Vibraci\363n S\355/No", 
    "Cambiar\012Volver", 
    "El jugador con la puntuaci\363n total m\341s alta\012tras hacer 4 hoyos gana.\012(De 1 a 4 jugadores)", 
    "Tras cada hoyo, se elige al ganador con m\341s\012puntos. El que tenga\012m\341s hoyos gana. (Para 2 jugadores).", 
    "Selecc.\012Aceptar\012Volver", 
    "Selecc.\012A\361adir/Borrar\012\241Hecho!", 
    "Necesit. m\341s C", 
    "Tienes 99 objetos. No\012puedes guardar m\341s.", 
    "Selecc.\012Aceptar\012Volver", 
    { "Alimentar ranas", "Usar objetos", "Quitar de la lista", "Cambiar objetos", "Sin objeto", "En uso", "Cambiar ranas" }, 
    { "En este modo, intenta convertirte en el\012Campe\363n de Frolf. (1 jugador)", "Elige un personaje y compite.\012(De 1 a 4 jugadores)", "Regla: el primer jugador que haga un\012hoyo gana la partida (Hasta 4 hoyos)" }, 
    "Selecc.\012Aceptar\012Volver", 
};

VsSetupStringTable g_vsSetupStringTableFrench = {
    "Choisir\012Ajouter/Retirer\012Retour", 
    "Contr\364le st\351r\351o/mono", 
    "R\351gler volume MdF\012Faible \267 \267 \267 \267 Fort", 
    "R\351gler volume effets sonores\012Faible \267 \267 \267 \267 Fort", 
    "Vibration Oui/Non", 
    "Changer\012Retour", 
    "Le joueur poss\351dant le meilleur total\012apr\350s 4 trous gagne. (1 \340 4 joueurs)", 
    "Apr\350s chaque trou, un vainqueur est\012d\351sign\351 selon le score. Celui qui fait\012le plus de trous gagne la partie. (2 joueurs)", 
    "Choisir\012OK\012Retour", 
    "Choisir\012Ajouter/Retirer\012Termin\351 !", 
    "Il faut + de K", 
    "Tu poss\350des 99 objets comme celui-ci\012et ne peux plus en prendre.", 
    "Choisir\012OK\012Retour", 
    { "Nourrir grenouilles", "Utiliser les objets", "Retirer de la liste", "Echanger les objets", "0 objet", "Utilis\351 ", "Echanger grenouilles" }, 
    { "Dans ce mode, essaie de devenir champion\012de Grolf. (1 joueur)", "Choisis un personnage et affronte \012les autres. (1 \340 4 joueurs)", "R\350gle : le premier joueur \340 remporter un trou\012gagne la partie. (Jusqu'\340 4 trous)" }, 
    "Choisir\012OK\012Retour", 
};

VsSetupStringTable g_vsSetupStringTableGerman = {
    "W\344hlen\012Hinzuf./Entf.\012Zur\374ck", 
    "Stereo/Mono w\344hlen", 
    "Musiklautst\344rke einstellen\012Niedrig \267 \267 \267 \267 Hoch", 
    "Effektlautst\344rke einstellen\012Niedrig \267 \267 \267 \267 Hoch", 
    "Rumble An/Aus", 
    "\304ndern\012Zur\374ck", 
    "Der Spieler mit den meisten\012Punkten nach 4 L\366chern gewinnt.\012 (1-4 Spieler)", 
    "Nach jedem Loch wird ein Gewinner\012mit den meisten Punkten ermittelt. \012Wer die meisten L\366cher gewinnt,\012gewinnt das Spiel. (2 Spieler)", 
    "W\344hlen\012OK\012Zur\374ck", 
    "W\344hlen\012Hinzuf./Entf.\012Fertig!", 
    "Brauche mehr Cs", 
    "Du hast 99 dieser Gegenst\344nde\012und kannst nicht noch mehr tragen.", 
    "W\344hlen\012OK\012Zur\374ck", 
    { "Fr\366sche f\374ttern", "Gegenst\344nde nutzen", "Aus Liste entfernen", "Gegenst\344nde tauschen", "Keine Gegenst.", "In Verwendung", "Gegenst\344nde tauschen" }, 
    { "Versuche in diesem Modus, Frolf-\012Champion zu werden. (1 Spieler)", "W\344hle einen Charakter f\374r den\012Wettkampf. (1-4 Spieler)", "Regel: Der erste Spieler, der ein\012Loch gewinnt, gewinnt das Spiel.\012(Bis zu 4 L\366cher)" }, 
    "W\344hlen\012OK\012Zur\374ck", 
};

VsSetupStringTable g_vsSetupStringTableItalian = {
    "Scegli\012Aggiungi/Rimuovi\012Indietro", 
    "Scegli stereo o mono", 
    "Regola il volume della musica\012Basso \267 \267 \267 \267 Alto", 
    "Regola il volume degli effetti\012Basso \267 \267 \267 \267 Alto", 
    "Attiva/disattiva la funz. Rumble", 
    "Cambia\012Indietro", 
    "Vince il giocatore con il punteggio pi\371 alto\012dopo 4 buche (1-4 giocatori).", 
    "Ogni buca \350 aggiudicata ai punti. Vince\012chi ha fatto pi\371 buche (2 giocatori).", 
    "Scegli\012OK\012Indietro", 
    "Scegli\012Aggiungi/Rimuovi\012Fatto!", 
    "Servono altri C", 
    "Hai 99 oggetti e non\012puoi tenerne altri.", 
    "Scegli\012OK\012Indietro", 
    { "Sfama le rane", "Usa oggetti", "Elimina dall'elenco", "Cambia oggetti", "No oggetto", "In uso", "Cambia rane" }, 
    { "In questa modalit\340 cerchi di diventare\012il campione di Ranolf (1 giocatore).", "Seleziona un personaggio e gareggia\012(1-4 giocatori).", "Regola: si aggiudica la partita il primo\012giocatore che vince una buca (fino a\0124 buche)." }, 
    "Scegli\012OK\012Indietro", 
};

char *g_scoreboardTitleTexts[6] = {
    "\x83\x81\x83\x6A\x83\x85\x81\x5B" /* メニュー */,
    "Menu",
    "Men\372 ",
    "Menu",
    "Men\374 ",
    "Menu",
};

/* Real definition of g_languagePreviewStrings - the language-select
 * screen's per-language preview-sentence pointer table (see
 * LanguageSelectMenuDraw's own writeup: `extern u8
 * *g_languagePreviewStrings[5]`, read as `g_languagePreviewStrings[cursor]`
 * and passed to DrawText). Confirmed address .data:0x8016A340. Every
 * entry is an R_PPC_ADDR32 relocation (extracted via
 * tools/elfutil.py's read_relocations() against the auto-generated
 * reference object for this span, not guessed) pointing at one of the 5
 * real EFIGS preview-sentence strings already landed as `char[]` globals
 * in game/sweep_data/sweep_data_80143640.c (see that file's own header
 * comment: "real EFIGS localized strings extracted from build/orig_main.dol"). */

char *g_languagePreviewStrings[5] = {
    "Text Displayed in English.",
    "Texto mostrado en espa\361ol.",
    "Texte affich\351 en fran\347ais.",
    "Text wird in Deutsch angezeigt",
    "Testo visualizzato in italiano.",
};

/* ---- formerly game/sweep_data/sweep_data_8016A354.c (same retail translation unit) ---- */

/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/KeroNativeTable.c / FrontEnd.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is an R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see g_langFileSuffixes below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly. */

void *g_resultsPopupLinesA[6] = {
    (void*)g_buyChoiceJp,
    (void*)g_yesNoEn,
    (void*)g_yesNoEs,
    (void*)g_yesNoFr,
    (void*)g_yesNoDe,
    (void*)g_yesNoIt,
};

void *g_resultsPopupLinesB[6] = {
    (void*)g_wantChoiceJp,
    (void*)g_yesNoEn,
    (void*)g_yesNoEs,
    (void*)g_yesNoFr,
    (void*)g_yesNoDe,
    (void*)g_yesNoIt,
};

char *g_buyChoiceJp[2] = { "\x82\xA9\x82\xA4" /* かう */, "\x82\xA9\x82\xED\x82\xC8\x82\xA2" /* かわない */ };

char *g_yesNoEn[2] = { " Yes", " No" };

char *g_yesNoEs[2] = { "   S\355 ", "  No" };

char *g_yesNoFr[2] = { "  Oui", " Non" };

char *g_yesNoDe[2] = { "   Ja", "Nein" };

char *g_yesNoIt[2] = { "   S\354 ", "  No" };

char *g_wantChoiceJp[2] = { "\x82\xD9\x82\xB5\x82\xA2" /* ほしい */, "\x82\xA2\x82\xE7\x82\xC8\x82\xA2" /* いらない */ };

char *g_scoreboardInfoTexts[6] = {
    "\x82\xA8\x82\xB5\x82\xE7\x82\xB9" /* おしらせ */,
    "Information",
    "Informaci\363n",
    "Infos",
    "Information",
    "Informazioni",
};

MessageStringTable g_sysMessageStringTable = { {
    {
        /* "ディスクカバーが開いています。" */
        /* "ゲームを続ける場合はディスクカバーを閉じてください。" */
        { "\x83\x66\x83\x42\x83\x58\x83\x4e\x83\x4a\x83\x6f\x81\x5b\x82\xaa\x8a\x4a\x82\xa2\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
          "\x83\x51\x81\x5b\x83\x80\x82\xf0\x91\xb1\x82\xaf\x82\xe9\x8f\xea\x8d\x87\x82\xcd\x83\x66\x83\x42\x83\x58\x83\x4e\x83\x4a\x83\x6f\x81\x5b\x82\xf0\x95\xc2\x82\xb6\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL },
        /* "ケロケロキングＤＸのディスクをセットしてください。" */
        { "\x83\x50\x83\x8d\x83\x50\x83\x8d\x83\x4c\x83\x93\x83\x4f\x82\x63\x82\x77\x82\xcc\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x83\x5a\x83\x62\x83\x67\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL, NULL },
        /* "ケロケロキングＤＸのディスクをセットしてください。" */
        { "\x83\x50\x83\x8d\x83\x50\x83\x8d\x83\x4c\x83\x93\x83\x4f\x82\x63\x82\x77\x82\xcc\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x83\x5a\x83\x62\x83\x67\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL, NULL },
        /* "ディスクを読めませんでした。" */
        /* "詳しくは本体の取り扱い説明書をお読みください。" */
        { "\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x93\xc7\x82\xdf\x82\xdc\x82\xb9\x82\xf1\x82\xc5\x82\xb5\x82\xbd\x81\x42",
          "\x8f\xda\x82\xb5\x82\xad\x82\xcd\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x82\xe8\x88\xb5\x82\xa2\x90\xe0\x96\xbe\x8f\x91\x82\xf0\x82\xa8\x93\xc7\x82\xdd\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL },
        /* "エラーが発生しました。本体のパワーボタンを押して" */
        /* "電源をOFFにし、本体の取扱説明書の指示に従ってください。" */
        { "\x83\x47\x83\x89\x81\x5b\x82\xaa\x94\xad\x90\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42\x96\x7b\x91\xcc\x82\xcc\x83\x70\x83\x8f\x81\x5b\x83\x7b\x83\x5e\x83\x93\x82\xf0\x89\x9f\x82\xb5\x82\xc4",
          "\x93\x64\x8c\xb9\x82\xf0\x4f\x46\x46\x82\xc9\x82\xb5\x81\x41\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x88\xb5\x90\xe0\x96\xbe\x8f\x91\x82\xcc\x8e\x77\x8e\xa6\x82\xc9\x8f\x5d\x82\xc1\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL },
    },
    {
        { "The Disc Cover is open.", "If you want to continue the game,", "please close the Disc Cover.", NULL, NULL },
        { "Please insert the Ribbit King", "Game Disc.", NULL, NULL, NULL },
        { "This is not the Ribbit King Game", "Disc. Please insert the Ribbit King", "Game Disc.", NULL, NULL },
        { "The Game Disc could not be read.", "Please read the Nintendo GameCube", "Instruction Booklet for more ", "information.", NULL },
        { "An error has occurred.", "Turn the power off and refer to the ", "Nintendo GameCube Instruction", "Booklet for further instructions.", NULL },
    },
    {
        /* "La tapa está abierta." (á = Latin-1 0xe1) */
        { "La tapa est\xe1"" abierta.", "Si quieres seguir jugando,", "debes cerrar la tapa.", NULL, NULL },
        { "Coloca el disco de Ribbit King.", NULL, NULL, NULL, NULL },
        { "Coloca el disco de Ribbit King.", NULL, NULL, NULL, NULL },
        /* "NINTENDO GAMECUBE para obtener más " / "información." (á/í = 0xe1/0xf3) */
        { "No se puede leer el disco.", "Consulta el manual de instrucciones de", "NINTENDO GAMECUBE para obtener m\xe1""s ", "informaci\xf3""n.", NULL },
        /* "obtener más información." (á/í = 0xe1/0xf3) */
        { "Se ha producido un error.", "Apaga la consola y consulta el manual de", "instrucciones de NINTENDO GAMECUBE para", "obtener m\xe1""s informaci\xf3""n.", NULL },
    },
    {
        /* "Pour continuer à jouer," (à = Latin-1 0xe0) */
        { "Le couvercle est ouvert.", "Pour continuer \xe0"" jouer,", "veuillez fermer le couvercle.", NULL, NULL },
        /* "Veuillez insérer le disque Ribbit King." (é = 0xe9) */
        { "Veuillez ins\xe9""rer le disque Ribbit King.", NULL, NULL, NULL, NULL },
        /* "Veuillez insérer le disque Ribbit King." (é = 0xe9) */
        { "Veuillez ins\xe9""rer le disque Ribbit King.", NULL, NULL, NULL, NULL },
        /* "La lecture du disque a échoué." / "Veuillez vous référer au manuel" (é = 0xe9) */
        { "La lecture du disque a \xe9""chou\xe9"".", "Veuillez vous r\xe9""f\xe9""rer au manuel", "d'instructions NINTENDO GAMECUBE", "pour de plus amples informations.", NULL },
        /* "la console et référez-vous au manuel" (é = 0xe9) */
        { "Une erreur est survenue. Eteignez", "la console et r\xe9""f\xe9""rez-vous au manuel", "d'instructions NINTENDO GAMECUBE", "pour de plus amples informations.", NULL },
    },
    {
        /* "Der Disc-Deckel ist geöffnet." / "Bitte den Disc-Deckel schließen," (ö = 0xf6, ß = 0xdf) */
        { "Der Disc-Deckel ist ge\xf6""ffnet.", "Bitte den Disc-Deckel schlie\xdf""en,", "um mit dem Spiel fortzufahren.", NULL, NULL },
        { "Bitte legen Sie die Ribbit King ", "-Disc ein.", NULL, NULL, NULL },
        { "Bitte legen Sie die Ribbit King ", "-Disc ein.", NULL, NULL, NULL },
        { "Diese Game Disc kann nicht gelesen", "werden. Bitte lesen Sie die", "Bedienungsanleitung, um weitere", "Informationen zu erhalten.", NULL },
        { "Ein Fehler ist aufgetreten.", "Bitte schalten Sie den NINTENDOGAMECUBE aus und lesen Sie dieBedienungsanleitung, um weitereInformationen zu erhalten.", NULL, NULL, NULL },
    },
    {
        /* "Il coperchio del disco è aperto." (è = Latin-1 0xe8) */
        { "Il coperchio del disco \xe8"" aperto.", "Se vuoi proseguire nel gioco,", "chiudi il coperchio del disco.", NULL, NULL },
        { "Inserisci il disco di gioco", "Ribbit King.", NULL, NULL, NULL },
        { "Inserisci il disco di gioco", "Ribbit King.", NULL, NULL, NULL },
        { "Impossibile leggere il disco di", "gioco. Consulta il manuale", "d'istruzioni del NINTENDO GAMECUBE", "per ulteriori indicazioni.", NULL },
        /* "Si è verificato un errore." (è = Latin-1 0xe8) */
        { "Si \xe8"" verificato un errore.", "Spegni (OFF) e controlla il manuale", "d'istruzioni del NINTENDO GAMECUBE", "per ulteriori indicazioni.", NULL },
    },
}, /* pad */ 0 };
