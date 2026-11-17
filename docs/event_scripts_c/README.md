# Event scripts, decompiled

One file per stage `.db`, produced by
`python tools/kerovm_decompile.py --all docs/event_scripts_c` (or one file:
`python tools/kerovm_decompile.py orig/GKREB2/files/city1.db`). The same
scripts as `docs/event_scripts/`, raised from the KeroVM instruction stream
into C-like code:

- `event_N(arg0, arg1)` is entry N of the file's event table
  (`StartKeroEvent(owner, N, arg0, arg1)`); `end;` stops the event.
- `sub_XXXXX(...)` is a script subroutine at that code address (OpCall);
  its parameter count comes from its callers.
- A script the code starts on its own fiber (`StartScript`, or the code
  index a gimmick's init native stores for its event messages) is named
  after what starts it, with its code address in a comment:
  - `goal_<character>_<animation>_reaction` and
    `results_<character>_<animation>_reaction` are a character's reactions
    (a voice line and face texture changes), started from a
    `case CHARACTER_X:` for one reaction animation: `goal_` when a player's
    frog reaches the goal on a course, `results_` on the award files'
    results screen. `_models_2_3` marks one that runs on the second and
    third models of Pepe, Pappy & Papoo.
  - `<gimmick>_events` is a gimmick's event handler (`InitSnake`,
    `InitCloud`, `InitFrogTeleporter`, ...). When a stage has several, the
    name carries the actor ids their init calls give
    (`frog_teleporter_182_events`), or a number in address order when those
    are not constants (`tiny_tee_2_events`). The mammoth, Bubble Ghost
    and Chomp handlers come from `SpawnMammothEvent` and the timed event
    log appends (`mammoth_events`, `bubble_ghost_events`, `chomp_events`).
  - `scooter_blink_loop` (award files) is the winner's blink during the
    cutscenes after a Champion rival is beaten.
  Rules and the per-file exceptions are in `name_scripts` / `SCRIPT_NAMES`
  in the tool.
- Every stage file carries the same libraries of script functions, so most
  of a file's `orphan_XXXXX` functions are copies of functions another file
  uses. The tool aligns the files' function lists and names an orphan after
  the function it lines up with, or after the named reaction it is a copy
  of (both reaction sets sit in every course and award file; the
  `results_` set's GOOD reactions are never started). A reaction left over
  after that is named by its voice line: each character's voice ids run in
  the order very happy, happy, good, bad (very bad), so an unnamed reaction
  next to one of the same character's is the animation beside it. Helpers
  named by what they do, called or not:
  - `mark_<gimmick>_seen(bit)`, in solo and Champion play, ORs one placed
    instance's bit into `SaveSlotData.gimmickSeen[index]` and unlocks the
    gimmick's Bottle Cap once every instance has been seen (indices in
    docs/bottle_caps.md).
  - `score_<event>` awards one `g_comboScoreTable` entry
    (`ScoreComboEvent`) with a number popup. The event is named where its
    call sites show it (`score_wall_splat` from event_1's
    COURSE_EVENT_WALL_SPLAT case, `score_fly_eaten`, `score_wiggle_escape`,
    ...; the `ComboScoreEvent` enum in include/game/ComboScoreTable.h,
    which the dumps also print as ScoreComboEvent's first argument),
    `score_combo_<n>` otherwise.
    `score_<event>_without_popup` adds the points with no popup.
  - Wrappers whose whole body is one `StartSceneViewDuel` call:
    `cut_to_duel_view` (the camera jumps to the new framing),
    `ease_to_duel_view` (it eases there), `ease_to_duel_view_no_lift`,
    `cut_to_reverse_duel_view` (target and partner swapped) and
    `cut_to_raised_reverse_duel_view` (half a unit higher).
  - `bob_mystery_space_on_string` and `bob_mystery_space` set the Mystery
    Space balloon's bob mode (1 also draws its string).
  - `wait_for_message_and_confirm(frames)` waits for the screen message to
    finish, then for A: 1 when pressed, 0 when `frames` pass first.
  - `unused_<gimmick>_events` is an event handler no init call uses.
  - Course library helpers read by hand (`LIBRARY_NAMES` in the tool, by
    their address in city1): gimmick effects such as `init_random_fly`,
    `attach_cloud_effect`, `play_meteor_crater_explosion`, and the CPU AI's
    `find_leading_human` and aiming (`pick_best_aim_point`,
    `try_direct_shot`, `tune_shot_to_aim`, the `lower_angle_*` and
    `refine_shot_speed` searches over `SimulateShot`).
  What is still `orphan_` is mostly particle effects and frame animation
  builders that nothing calls, so nothing says what they were for. A named function keeps its code address in a
  comment, and the disassembly dumps use the same names.
- Native calls are named after their handler in `g_keroNatives`
  (src/game/KeroNativeTable.c) without the `Op` prefix; arguments
  are in push order (the handler reads the last one as `stack[-1]`).
- Readability rewrites of native calls: the float/int arithmetic handlers
  (`FloatAdd`, `IntMul`, ...) print as infix operators, `IntToFloat` /
  `FloatToIntCast` as `(float)` / `(int)` casts, and the selector
  multiplexers `QueryShot(code, v)` and
  `GetLevelDataValue(code, player)` print as one named pseudo-call per code
  (`SetShotSpeed(v)`, `PlayerScore(player)`, ...). The QueryShot names are
  `LEVEL_CMDS` in the tool; the GetLevelDataValue ones come from the
  `LevelDataValue` enum (include/game/ChampionLevel.h), `LEVEL_VALUE_PLAYER_SCORE`
  printing as `PlayerScore`.
- Constant flag masks given to `SetActorFlags` / `ClearActorFlags` and
  `SetTaskFlags` / `ClearTaskFlags` print by name, read from the
  `ACTOR_FLAG_*` / `PARTICLE_TASK_*` defines in the headers; a bit with no
  define prints in hex.
- Animation channels print by name (the enums in `include/game/ModelAnim.h`,
  from the models' own animation tables) where the script shows which model
  the actor is: `ActiveFrog()` is a frog, `ActivePlayerModel()` (and the
  second and third models of a multi-model character, `ActivePlayerModel2/3()`)
  a course character, `GetResultsCharacterPart(0, 0)`
  the results screens' referee (Sluggy) and the other parts the players. This
  covers the animation natives, subroutines that only pass a channel on, and
  locals that only hold channels. `ANIM_INDEX_SECOND_SKELETON | N` is channel N
  of the demo archive's skeleton.
- A code index given to `SetCpuAiScript` (the CPU player's per-turn AI
  script), directly or through a local, prints as the function it starts.
  Those functions are named `cpu_ai_N` (event table entry N) instead of
  `event_N`.
- `local_N` are frame slots. A slot whose every assignment is one call of
  the same native, and nothing else changes it, is named after that
  native (`var level_mode = LevelMode();`, with `Get`/`Alloc`/`Find`/
  `Init`/`Spawn`/`Read` dropped; `LOCAL_NAMES` in the tool for the few
  named for what they hold, such as `points`). A slot first set by a
  statement at the top of the body is declared there. `g_name` / `g[N]` are the scene's script
  globals (`KeroVM.globals`, refs of 0x1000 and up); the 16
  the stage AI uses are named (`SCRIPT_GLOBALS` in the tool). Native code
  gives some its own meaning per scene (`enum ScriptGlobal`).
- `x | HI` is an argument with its top bit set (on a float constant that is
  a negative literal, shown as such). Large immediates that read as floats
  are shown as floats.
- if/else, else-if chains, switch, while and do-while are recovered. A
  loop whose early exits skip code that only its normal exit runs prints as
  `for (;;)` with that code inside, after the loop test, so every exit is a
  `break`; no `goto`s remain.

The output is for reading only; it is not meant to be compiled back.

## Notes on the scripts

- fire4 starts Pepe, Pappy & Papoo's eyes-only `_models_2_3` very-happy
  reaction on the main model too (every other course starts the voiced
  `goal_pepe_pappy_papoo_very_happy_reaction`, left unused in fire4), so
  their hole-in-one reaction there has no voice line.

- The CPU AI's "leading human" scan (`find_leading_human`, the subroutine
  that sets `g_bestHumanScore` / `g_bestHumanPlayer` in every stage) reads
  `PlayerScore(PlayerCharacterKind(i))`: the score of the player whose
  *index* is human `i`'s *character id*, where `PlayerScore(i)` was meant
  (the raw listing nests the two GetLevelDataValue calls exactly so). It
  only lines up when the human's slot equals their character:
  - Champion courses: the human is slot 0 and always Scooter (character 0),
    so it reads the right score (CompareLevelTransitionParamRecords).
  - The scripted preset matches (OpStartTutorialPreset):
    presets 0-7 put the human Scooter in slot 1 and the CPU (character 1)
    in slot 0, so the CPU reads its own score as the human's.
  - Vs mode: any human whose character differs from their slot gets
    another player's score, and characters 4 and up read past the
    4-entry `playerStates` array.

  The CPU only uses it to decide whether it is more than 700 behind
  (`PlayerScore(arg0) + 700 < g_bestHumanScore`), which a wrong reading
  can make always or never true.
