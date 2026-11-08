# Game state flow

The top-level states are `g_gameStates` (include/game/GameState.h); a state
asks for the next one by setting `g_nextGameStateIndex` (with
`GAME_STATE_FLAG_TRANSITION_PENDING`), and the main loop (MainLoop, game/GameStates.c) runs
the old state's exit and the new one's init. Boot starts in FRONT_END.

Edges come from every store to `g_nextGameStateIndex` in the source,
attributed to the state whose handlers reach the storing function. Dashed edges are set by script opcodes that no course `.db` uses -
they come from menu/world-hub scripts not traced here.

```mermaid
flowchart TD
    FRONT_END["FRONT_END<br/>title / main menu"]
    NOW_LOADING["NOW_LOADING<br/>routes by g_pendingStageIndex / g_pendingLevelKind"]
    WORLD_HUB["WORLD_HUB"]
    CHAMPION["CHAMPION<br/>course, Champion mode"]
    STROKE_PLAY["STROKE_PLAY<br/>course, Stroke Play"]
    ATTRACT_MODE["ATTRACT_MODE<br/>demo play"]
    SCORECARD["SCORECARD"]
    RESULTS["RESULTS"]
    SAVE_SCREEN["SAVE_SCREEN"]
    SAVE_SLOT_SELECT["SAVE_SLOT_SELECT"]
    SAVE_SLOT_DELETE["SAVE_SLOT_DELETE<br/>(same handlers as SAVE_SLOT_SELECT)"]
    HOLE_PREVIEW["HOLE_PREVIEW<br/>course map before loading"]
    VS_SETUP["VS_SETUP"]
    PLANET_SELECT["PLANET_SELECT"]
    VS_ARENA["VS_ARENA"]
    PICWICK["PICWICK"]
    SHOP["SHOP<br/>Vend-o-matic"]
    GASHAPON["GASHAPON"]
    SOUND_TEST["SOUND_TEST"]
    BOTTLE_CAP["BOTTLE_CAP<br/>gallery"]
    ENDING["ENDING<br/>credits"]
    JP_TITLE["JP_TITLE<br/>Japanese title screen - unreachable"]
    SCRIPTS(["menu / hub scripts"])

    FRONT_END -->|new game| NOW_LOADING
    FRONT_END -->|load| SAVE_SLOT_SELECT
    FRONT_END -->|delete| SAVE_SLOT_DELETE
    FRONT_END -->|options: back, if opened from it| HOLE_PREVIEW

    NOW_LOADING --> WORLD_HUB
    NOW_LOADING --> CHAMPION
    NOW_LOADING --> STROKE_PLAY
    NOW_LOADING --> ATTRACT_MODE
    NOW_LOADING --> RESULTS
    NOW_LOADING --> SAVE_SCREEN

    WORLD_HUB -->|course select / start course| NOW_LOADING
    WORLD_HUB --> SAVE_SCREEN
    WORLD_HUB --> SAVE_SLOT_SELECT
    WORLD_HUB --> BOTTLE_CAP
    WORLD_HUB -->|pause: quit| FRONT_END

    CHAMPION -->|hole over| SCORECARD
    CHAMPION -->|dialog| WORLD_HUB
    CHAMPION -->|dialog: quit| FRONT_END
    STROKE_PLAY -->|hole over| SCORECARD
    STROKE_PLAY -->|dialog| WORLD_HUB
    ATTRACT_MODE -->|next demo course| NOW_LOADING
    ATTRACT_MODE -->|button / end| FRONT_END

    SCORECARD --> NOW_LOADING
    RESULTS --> WORLD_HUB
    RESULTS --> FRONT_END

    SAVE_SCREEN -->|done| FRONT_END
    SAVE_SCREEN -.->|back to the previous state| WORLD_HUB
    SAVE_SLOT_SELECT --> FRONT_END
    SAVE_SLOT_SELECT -->|phase 2| HOLE_PREVIEW
    SAVE_SLOT_DELETE --> FRONT_END

    HOLE_PREVIEW -->|start| NOW_LOADING
    HOLE_PREVIEW -->|options| FRONT_END
    HOLE_PREVIEW --> SAVE_SLOT_SELECT
    HOLE_PREVIEW -->|VS| VS_ARENA
    HOLE_PREVIEW --> WORLD_HUB

    VS_SETUP --> PLANET_SELECT
    PLANET_SELECT --> NOW_LOADING
    VS_ARENA -->|B| HOLE_PREVIEW
    VS_ARENA --> PLANET_SELECT

    PICWICK -->|vending machine| SHOP
    PICWICK --> WORLD_HUB
    SHOP -->|open Picwick| PICWICK
    SHOP --> WORLD_HUB
    GASHAPON --> WORLD_HUB
    SOUND_TEST --> WORLD_HUB
    BOTTLE_CAP --> WORLD_HUB

    JP_TITLE -.-> WORLD_HUB
    JP_TITLE -.-> VS_SETUP
    JP_TITLE -.-> NOW_LOADING

    SCRIPTS -.-> SHOP
    SCRIPTS -.-> PICWICK
    SCRIPTS -.-> GASHAPON
    SCRIPTS -.-> SOUND_TEST
    SCRIPTS -.-> BOTTLE_CAP
    SCRIPTS -.-> VS_SETUP
    SCRIPTS -.-> SCORECARD
    SCRIPTS -.->|stage index| NOW_LOADING
    SCRIPTS -.-> ENDING
    SCRIPTS -.->|course select out| SAVE_SCREEN
```

Notes:

- NOW_LOADING reads no input; it sends play on by
  `g_pendingStageIndex`: 0 the world hub, 7 the save screen, 0x20-0x24 the
  results, 8 and up a course in the mode `g_pendingLevelKind` picks.
- Nothing stores 12 (JP_TITLE) into `g_nextGameStateIndex`: the Japanese
  title screen is unreachable in this build. Its
  own exits are drawn dashed.
- SAVE_SCREEN returns to `g_prevGameStateIndex` unless the player quits; the
  world hub is the usual caller.
- The ENDING's exit is not a store in the code: the credits only mark themselves
  finished, so the next state comes from its scene script.
- Script transitions: RequestShopTransition, RequestPicwickTransition,
  RequestGashaponTransition, RequestSoundTestTransition,
  RequestBottleCapTransition, RequestVsSetupTransition,
  RequestScorecardTransition, OpLoadStage (to NOW_LOADING with a stage index),
  OpRequestEndingTransition and RequestWorldHubTransitionOut (to SAVE_SCREEN).
