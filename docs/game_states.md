# Game state flow

The top-level states are `g_gameStates` (include/game/GameState.h); a state
asks for the next one by setting `g_nextGameStateIndex` (with
`GAME_STATE_FLAG_TRANSITION_PENDING`), and the main loop (MainLoop, game/GameStates.c) runs
the old state's exit and the new one's init. Boot starts in FRONT_END.

Every edge is a store to `g_nextGameStateIndex` in the source, drawn from the
state that runs the storing code. Edges marked "script" are made by a script
native; every `.db` on the disc is decompiled in `docs/event_scripts_c/`, and
the script edges below are the native calls found there. Dashed states and
edges are unreachable: nothing in the code or any script enters them.

```mermaid
flowchart TD
    FRONT_END["FRONT_END<br/>title / main menu / options"]
    SAVE_SLOT_SELECT["SAVE_SLOT_SELECT<br/>pick a save"]
    SAVE_SLOT_DELETE["SAVE_SLOT_DELETE<br/>(same handlers as SAVE_SLOT_SELECT)"]
    HOLE_PREVIEW["HOLE_PREVIEW<br/>Course Select or VS Arena;<br/>X shows the hole map"]
    NOW_LOADING["NOW_LOADING<br/>routes by g_pendingStageIndex / g_pendingLevelKind"]
    WORLD_HUB["WORLD_HUB<br/>the ship (ship.db)"]
    CHAMPION["CHAMPION<br/>course, Champion mode"]
    STROKE_PLAY["STROKE_PLAY<br/>course, Stroke Play"]
    ATTRACT_MODE["ATTRACT_MODE<br/>demo play"]
    SCORECARD["SCORECARD"]
    RESULTS["RESULTS"]
    SAVE_SCREEN["SAVE_SCREEN"]
    VS_ARENA["VS_ARENA<br/>VS entry / players / frogs / items"]
    PLANET_SELECT["PLANET_SELECT"]
    PICWICK["PICWICK"]
    SHOP["SHOP<br/>Vend-o-matic"]
    GASHAPON["GASHAPON"]
    BOTTLE_CAP["BOTTLE_CAP<br/>gallery"]
    JP_TITLE["JP_TITLE<br/>Japanese title screen"]
    VS_SETUP["VS_SETUP"]
    SOUND_TEST["SOUND_TEST"]
    ENDING["ENDING<br/>ending.db / ending2.db"]

    FRONT_END -->|Start a game| SAVE_SLOT_SELECT
    FRONT_END -->|Delete a saved game| SAVE_SLOT_DELETE
    FRONT_END -->|30 s idle on the title| NOW_LOADING

    SAVE_SLOT_SELECT -->|slot chosen| HOLE_PREVIEW
    SAVE_SLOT_SELECT -->|back| FRONT_END
    SAVE_SLOT_DELETE -->|back| FRONT_END

    HOLE_PREVIEW -->|Course Select| WORLD_HUB
    HOLE_PREVIEW -->|"Course Select, nothing cleared yet:<br/>movie, then the tutorial"| NOW_LOADING
    HOLE_PREVIEW -->|VS Arena| VS_ARENA
    HOLE_PREVIEW -->|B| SAVE_SLOT_SELECT

    VS_ARENA -->|cancel| HOLE_PREVIEW
    VS_ARENA -->|ready| PLANET_SELECT
    PLANET_SELECT -->|confirm| NOW_LOADING

    NOW_LOADING -->|stage 0| WORLD_HUB
    NOW_LOADING -->|stage 7| SAVE_SCREEN
    NOW_LOADING -->|stage 0x20-0x24| RESULTS
    NOW_LOADING -->|stage 8+, by level kind| CHAMPION
    NOW_LOADING --> STROKE_PLAY
    NOW_LOADING --> ATTRACT_MODE

    WORLD_HUB -->|start a course| NOW_LOADING
    WORLD_HUB -->|"script: after an unlock movie"| NOW_LOADING
    WORLD_HUB -->|"script: Picwick"| PICWICK
    WORLD_HUB -->|"script: vending machine"| SHOP
    WORLD_HUB -->|"script: Gumbah-Goo"| GASHAPON
    WORLD_HUB -->|"script: bottle caps"| BOTTLE_CAP
    WORLD_HUB -->|"script: save"| SAVE_SCREEN
    WORLD_HUB -->|quit| FRONT_END

    CHAMPION -->|all players finished| SCORECARD
    CHAMPION -->|"dialog: quit (Champion)"| WORLD_HUB
    CHAMPION -->|"dialog: quit (VS)"| FRONT_END
    CHAMPION -->|"script: next tutorial lesson"| NOW_LOADING
    STROKE_PLAY -->|all players finished| SCORECARD
    STROKE_PLAY -->|dialog: quit| WORLD_HUB
    STROKE_PLAY -->|"script: next tutorial lesson"| NOW_LOADING
    ATTRACT_MODE -->|next demo course| NOW_LOADING
    ATTRACT_MODE -->|button / end| FRONT_END

    SCORECARD -->|next hole, results or hub| NOW_LOADING
    RESULTS -->|Champion| WORLD_HUB
    RESULTS -->|VS| FRONT_END

    SAVE_SCREEN -->|"done: the previous state"| WORLD_HUB
    SAVE_SCREEN -->|quit to title| FRONT_END

    PICWICK -->|vending machine| SHOP
    PICWICK --> WORLD_HUB
    SHOP -->|Open Picwick| PICWICK
    SHOP --> WORLD_HUB
    GASHAPON --> WORLD_HUB
    BOTTLE_CAP --> WORLD_HUB

    JP_TITLE -.-> WORLD_HUB
    JP_TITLE -.-> VS_SETUP
    JP_TITLE -.-> NOW_LOADING
    VS_SETUP -.-> PLANET_SELECT
    SOUND_TEST -.-> WORLD_HUB
    ENDING -.->|"script: stage 7"| NOW_LOADING

    classDef unreachable stroke-dasharray: 5 5
    class JP_TITLE,VS_SETUP,SOUND_TEST,ENDING unreachable
```

Notes:

- NOW_LOADING reads no input; it sends play on by `g_pendingStageIndex`: 0
  the world hub, 7 the save screen, 0x20-0x24 the results, 8 and up a course
  in the mode `g_pendingLevelKind` picks (Champion, Stroke Play or the attract
  demo).
- Despite its name, HOLE_PREVIEW is the mode choice after picking a save
  slot. Course Select goes to the hub, except that with no course cleared it
  plays movie 0 and starts the tutorial, and with all 15 cleared for the
  first time it plays movie 0x12 (the ending movie) before the hub.
- SAVE_SCREEN returns to `g_prevGameStateIndex` unless the player quits to
  the title. The hub enters it through `RequestWorldHubTransitionOut` (kinds
  2 and 3); the hub's unlock movies enter it through `OpLoadStage(7)` and
  NOW_LOADING.
- The world hub's transition-out also handles kind 1 (SAVE_SLOT_SELECT), but
  no script passes 1. The front end's options menu can return to HOLE_PREVIEW,
  and HOLE_PREVIEW has a case for going to FRONT_END, but its cursor never
  reaches that case, so neither edge is drawn.
- Unreachable states: nothing stores JP_TITLE. VS_SETUP is entered only from
  JP_TITLE and by `RequestVsSetupTransition`; SOUND_TEST only by
  `RequestSoundTestTransition`; ENDING only by `OpRequestEndingTransition`.
  No script on the disc calls any of those natives, nor
  `RequestBottleCapTransition`, `RequestScorecardTransition` or
  `OpRequestScorecardTransition`.
- Script natives that are used: `RequestPicwickTransition`,
  `RequestShopTransition`, `RequestGashaponTransition` and
  `RequestWorldHubTransitionOut` (ship.db), `OpLoadStage` (ship.db, and
  ending.db/ending2.db), and `OpStartTutorialPreset` (tutorial_en.db/tutorial_sp.db).
