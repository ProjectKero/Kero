# Bottle Caps and what awards them

Cap indices are 0-based (`UnlockBottleCap(n)` / script
`OpUnlockBottleCap(n)`); the in-game number is
n + 1. Names are from `g_bottleCapTableEnglish`. Course-script findings come
from `tools/course_gimmicks.py` over the retail `.db` files (green, ice,
space, city and fire courses; city2 not yet checked).

## Gimmick caps: `SaveSlotData.gimmickSeen`

Every course's scripts carry the same set of per-gimmick helper routines.
Each takes the bit of one placed instance, ORs it into its
`gimmickSeen[index]` (OpSetGimmickSeenBits), and unlocks the gimmick's cap
once every instance's bit is set. A gimmick with more than 15 instances
spills the rest into the high bits of index 0, 1 or 2.

| Index | Full when | Cap | Actor (how the helper is reached) |
|---|---|---|---|
| 0 | bits 0-1 | #30 Slimies (0x1D) | code 0x06 SLIMY: space3 passes its routines to OpInitSlimy (2 Slimies) |
| 1 | bits 0-2 | #26 Tiny Tees (0x19) | code 0x07 TINY_TEE: green2 passes its routine to OpInitTinyTee |
| 2 | bits 0-3 | #24 Salamander (0x17) | code 0x39 SALAMANDER: 2 each in green3/green4 (cap via their camera event entries) |
| 3 | 15 | #28 Black Hole (0x1B) | code 0x2E BLACK_HOLE: the pair's event entries (space2/space3) |
| 4 | 511 | #23 Frog Launcher (0x16) | code 0x05 FROG_LAUNCHER: city3, its 9 nodes are inited as code 5 |
| 5 | 7 | #25 Blizzard Monster (0x18) | code 0x1C BLIZZARD_MONSTER: ice2 passes its routine to OpInitBlizzardMonster |
| 6 | 255 | #27 Chomp (0x1A) | code 0x1E CHOMP: fire1 entries 22-29 |
| 7 | 15 | #29 Woolly (0x1C) | green1/green2 pass its routine to OpSpawnMammothEvent (code 0x0A, a generic copy); its 1-2-3 press-A game is the shared timing countdown (StartTimingCountdown/GetTimingPressError), run once in each of those courses |
| 8 | 3 | #37 Frozo (0x24) | code 0x26 FROZO: 2 in ice4, each with a timing countdown (cap via camera event entries) |
| 9 + 0 bits 10-15 | 21 instances | #39 Bomb (0x26) | code 0x1D BOMB: its city1 (16) and city4 (5) nodes are inited as code 0x1D |
| 10 | 3 | #22 Dino-Bird (0x15) | code 0x0D DINO_BIRD: 2 in green4 (cap via its camera event entries) |
| 11 | 15 | #38 Flying Whale (0x25) | ice3/ice4 camera event entries |
| 12 + 2 bit 15 | 16 instances | #33 Smushy (0x20) | code 0x08 SMUSHY: fire4 passes its routine to OpInitSmushy (16 Smushies) |
| 13 | 3 | #40 Clod (0x27) | code 0x21 CLOD: 2 in fire3 (slots 100/101); entries 5/6 use their partner slots 102/103, run the timing countdown, score the press error in 5 tiers (5/10/20/30) and award the cap |
| 14 | 127 | #32 Bubble Ghost (0x1F) | code 0x20 BUBBLE_GHOST: fire1 entries 15-21 |
| 15 | 15 | #35 Bubble Tower (0x22) | code 0x22 BUBBLE_TOWER: city5 entries 4-7 |
| 16 + 1 bits 9-15 | 22 instances | #36 Cloud (0x23) | code 0x09 CLOUD: passed to OpInitCloud in green1-4 (8), ice2/ice4 (3), fire1-3 (10), city1 (1) |

"Script-driven model" means the placed node's slot is only ever passed to
generic opcodes (GET_ACTOR, flags), never to an actor-code init.

## Other gimmick caps

| Cap | Name | Awarded by |
|---|---|---|
| 0x11 | #18 Bubble | space1 script entry 3 (one node), unconditionally |
| 0x12 | #19 Fly | C: 50 flies eaten (`fliesEaten`, UpdateJumpToFlyMovementState); code 0x03 FLY |
| 0x13 | #20 Spider & Web | C: 50 web bounces (`webBounceCount`); code 0x02 SPIDERWEB_TRAMPOLINE |
| 0x14 | #21 Snake | C: 50 escapes (`snakeEscapes`, TickSnake); code 0x0C SNAKE |
| 0x1E | #31 Dropsie | ice3 script entry 27: one node at the mountain top |
| 0x21 | #34 UFO | space3 script entry 2 (one node) |
| 0x10 | #17 Gumbah-Goo | a playable character, awarded by campaign progress (not traced) |

## Caps awarded from C for progress

| Cap | Name | Awarded by |
|---|---|---|
| 0x01 | #2 Picwick | win a Picwick course on all five planets (`championFlags` bits 0-4); see the course-list rows below |
| 0x28 | #41 Sluggy | finish 10 solo courses, on any planets (`soloClears`) |
| 0x29 | #42 King | 50 saves (`saveCount`) |
| 0x2A | #43 Chamberlains | lose 10 Champion courses, rival or Picwick; a tie for the top score counts as a loss (`championLosses`) |
| 0x2B | #44 Captain Oinka | win 40 Champion courses, rival or Picwick (`championWins`) |
| 0x2C | #45 Snork | win 20 Champion courses (`championWins`) |
| 0x2D | #46 Skitter | OpGrowFrogs |
| 0x2E | #47 Blaster II | finish a solo course on each of the five planets (`soloWorldMask`) |
| 0x2F | #48 Vend-o-matic | 50 shop purchases (`purchaseCount`) |
| 0x30 | #49 FUV | 50 Gashapon prizes (`prizeCount`) |

Every planet on the world hub lists its story courses (one per rival, as
`progress` unlocks them) and then two extra rows (InitWorldHubState):

- **Picwick**: four holes drawn at random from the planet's four stages,
  each with a random rule pair, played against Picwick. It is a normal
  Champion course (exit reason 1), so it counts toward Snork, Captain
  Oinka, Chamberlains and the win streak, but never marks a story course
  cleared.
- **Solo** (Scooter's own icon and name): the same kind of random four-hole
  course with no opponent. SetupChampionCourseHole sees the course has no
  rival (character 0) and leaves exit reason 0.

A course only reaches the results screen (where ExitResultsState hands out
these rewards) once all four holes are played, so every count above is per
course, not per hole. A Champion course is won when Scooter alone has the
highest total score (FindBestTimePlayer); a solo course has nothing to win,
so finishing it is enough. The planet is taken from the last hole's stage,
`(stage - 8) / 4`, which for these random courses is always the planet the
row was picked on. A planet shows these rows once the hub lists it at all.
