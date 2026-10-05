# Bottle Caps and what awards them

Cap indices are 0-based (`UnlockBottleCap(n)` / script
`ACTOR_OP_UNLOCK_BOTTLE_CAP_AND_ADVANCE_MILESTONE(n)`); the in-game number is
n + 1. Names are from `g_bottleCapTableEnglish`. Course-script findings come
from `tools/course_gimmicks.py` over the retail `.db` files (green, ice, space,
city, fire courses; city2 not yet checked).

## Gimmick caps (#19-#40)

| Cap | Name | Awarded by | Actor |
|---|---|---|---|
| 0x12 | #19 Fly | C: 50 flies eaten (`SaveSlotData.fliesEaten`, UpdateJumpToFlyMovementState) | code 0x03 FLY |
| 0x13 | #20 Spider & Web | C: 50 web bounces (`webBounceCount`) | code 0x02 SPIDERWEB_TRAMPOLINE |
| 0x14 | #21 Snake | C: 50 escapes (`snakeEscapes`, TickSnake) | code 0x0C SNAKE |
| 0x15 | #22 Dino-Bird | green4 script: `gimmickSeen[10] == 3` | script-driven model |
| 0x16 | #23 Frog Launcher | city3 script, entry 4 (9 placed nodes, shape 1283) | script-driven model |
| 0x17 | #24 Salamander | green3/green4 script: `gimmickSeen[2]` bits 0-3 all set | script-driven model |
| 0x1A | #27 Chomp | fire1 script, entries 22-29 (8 nodes) | code 0x1E CHOMP |
| 0x1B | #28 Black Hole | space2/space3 script, the pair's two nodes | code 0x2E BLACK_HOLE (tags 0x2F) |
| 0x1E | #31 Dropsie | ice3 script entry 27: one node at the mountain top | script-driven model |
| 0x1F | #32 Bubble Ghost | fire1 script, entries 15-21 (7 nodes) | code 0x20 BUBBLE_GHOST |
| 0x21 | #34 UFO | space3 script, entry 2 (one node) | script-driven model |
| 0x22 | #35 Bubble Tower | city5 script, entries 4-7 (4 towers) | code 0x22 BUBBLE_TOWER (parts 0x24) |
| 0x24 | #37 Frozo | ice4 script: `gimmickSeen[8] == 3` | script-driven model |
| 0x25 | #38 Flying Whale | ice3/ice4 script: `gimmickSeen[11] == 15` | script-driven model |
| 0x26 | #39 Bomb | city1/city4 script (16 and 5 nodes) | script-driven model |
| 0x27 | #40 Clod | fire3 script (camera entries 5/6) | not yet tied |
| 0x10 | #17 Gumbah-Goo | not found yet | |
| 0x11 | #18 Bubble | space1 script, entry 3 (one node) | script-driven model |

"Script-driven model" means the placed node's slot is only ever passed to
generic opcodes (GET_ACTOR, flags), never to an actor-code init: the gimmick
is animated by its event scripts, not by a C tick. Not yet found: #25 Blizzard
Monster (likely code 0x1C, the ice stage tornado), #26 Tiny Tees, #29
Woolly, #30 Slimies, #33 Smushy, #36 Cloud.

## Other caps awarded from C

| Cap | Name | Awarded by |
|---|---|---|
| 0x01 | #2 Picwick | all five Champion course groups won with character 1 (`championFlags`) |
| 0x28 | #41 Sluggy | 10 rival-less course finishes (`soloClears`) |
| 0x29 | #42 King | 50 saves (`saveCount`) |
| 0x2A | #43 Chamberlains | 10 Champion holes lost (`championLosses`) |
| 0x2B | #44 Captain Oinka | 40 Champion holes won (`championWins`) |
| 0x2C | #45 Snork | 20 Champion holes won |
| 0x2D | #46 Skitter | OpGrowFrogs |
| 0x2E | #47 Blaster II | every course group finished without a rival (`soloWorldMask`) |
| 0x2F | #48 Vend-o-matic | 50 shop purchases (`purchaseCount`) |
| 0x30 | #49 FUV | 50 Gashapon prizes (`prizeCount`) |
