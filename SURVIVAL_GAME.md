# Ray Survivor — Release 0

**Goal:** Survive three minutes in a single arena. Steer through the swarm
while your weapon fires automatically. Decide when to double back for XP,
then choose upgrades that help you survive the next wave.

Release 0 is a playable desktop prototype with one character, one enemy
type, one weapon, and a complete run from first movement to restart.
All numbers below are starting points for playtesting.

## Build one playable step at a time

### 1. Move around the arena

- Replace the example text in `src/main.c` with a player circle. Keep the
  existing 800 × 450 window and use the screen edges as arena boundaries.
- Read WASD and arrow keys. Normalize diagonal input, move at 180 pixels
  per second using `GetFrameTime()`, and keep the whole circle on screen.

**Check** — Move diagonally into each corner. Speed should stay consistent
in every direction and at different frame rates.

### 2. Make dodging matter

- Start with one enemy that moves toward the player at 55 pixels per second.
  Then spawn one every 1.5 seconds along a random edge, at least 120 pixels
  from the player.
- Give the player 5 HP. Circle overlap costs 1 HP and starts 0.75 seconds
  of protection against all enemies. Flash the player during protection.
- Show HP. At zero, freeze the run and let R restart it.

**Check** — Stand still to lose, then restart and dodge. Several enemies
touching at once should cost just one heart per damage interval.

### 3. Add automatic fire

- Every 0.6 seconds, aim at the nearest enemy and fire a straight shot.
  Wait when there is no target. Let the player move independently of aim.
- Start with 2 HP per enemy and 1 damage per shot. Remove a shot on its
  first hit or when it leaves the arena. Count each kill once.

**Check** — Kite an enemy while moving away from it. The second hit should
kill it. A shot passing into a crowd should damage only one enemy.

### 4. Give the player a reason to turn back

- Drop a gem worth 1 XP where each enemy dies. Leave it there until the
  player comes within 35 pixels. Show level and an XP bar.
- Start at level 1. Charge 5 XP for the first level-up, then increase the
  cost by 3 each time. Carry excess XP forward.
- For this step, grant a small automatic fire-rate boost on level-up.
  Replace it with the choices in step 5.

**Check** — Kill enemies from a distance. XP should stay unchanged until
pickup. Collecting 7 XP from an empty bar should leave level 2 at 2/8 XP.

### 5. Let the player shape a build

Pause the simulation on level-up. Offer three distinct random upgrades
from the pool below. Show the current and resulting values. Keys 1–3
apply one choice. If enough XP remains for another level, offer another
choice before resuming.

| Upgrade    | Effect per pick                  | Limit                 |
| ---------- | -------------------------------- | --------------------- |
| Rapid fire | Multiply shot cooldown by 0.85   | 0.2 second minimum    |
| Heavy shot | Add 1 damage                     | 3 damage total        |
| Split shot | Add 1 projectile in a narrow fan | 3 shots total         |
| Quick feet | Add 15 pixels per second         | 240 pixels per second |
| Magnet     | Add 20 pixels of pickup range    | 115 pixels            |
| Vitality   | Add 1 max HP and heal 1 HP       | Repeatable            |

Exclude capped upgrades. If fewer than three remain, show only the
available choices. Keep Vitality available so a level-up always works.

**Check** — Stop on the choice screen beside an enemy. Nothing should
move or deal damage. Pick Split Shot and verify the next volley changes.

### 6. Turn the loop into a three-minute run

- Count down only during active play. Increase pressure by changing the
  spawn interval at minute boundaries. Keep enemy behavior predictable.

| Elapsed time    | Spawn interval | Enemy HP | Playtest goal                             |
| --------------- | -------------: | -------: | ----------------------------------------- |
| 0–59 seconds    |          1.5 s |        2 | Learn to dodge and earn the first upgrade |
| 60–119 seconds  |          0.8 s |        2 | Choose between safe space and nearby gems |
| 120–179 seconds |          0.4 s |        3 | Use the accumulated upgrades to hold out  |

- Apply HP changes only to new enemies. Add P to pause and resume.
- Win when the timer reaches zero with HP remaining. On either outcome,
  show time survived, kills, level, and the R restart prompt.

**Check** — Win once and lose once. Restart from both screens. Verify that
HP, upgrades, XP, enemies, gems, shots, counters, and timers all reset.

### 7. Tune and ship Release 0

- Play a few runs favoring damage, then mobility and pickup range. Record
  time to first upgrade, level at each minute, and cause of death. Aim for
  the first choice within 15–25 seconds. Tune one variable at a time.
- Make the player, enemies, shots, and gems distinguishable by shape as
  well as color. Keep the HUD readable during the busiest minute.
  Try the tiles in `assets/tilemap/` once the action is easy to read.
- Verify a fresh CMake build and play a complete run on the target desktop.
  If using textures, bundle the assets and test loading outside the source
  tree. The development `ASSETS_PATH` points into the checkout.
- Document controls and build steps. Tag `v0.0.0` once the checks above
  pass and repeated restarts work without relaunching.

## Keep the implementation small

Start with a single run-state struct and a reset function shared by startup
and restart. Keep input, simulation, and drawing separate. Use simple arrays
for enemies, projectiles, and gems. Skip spawns when an array is full and
watch for that during playtests. Split systems into files as they grow.

## Mechanics to try after Release 0

Choose one based on what felt repetitive or frustrating during playtests.

| If playtests reveal…                     | Try…                                                                 |
| ---------------------------------------- | -------------------------------------------------------------------- |
| Circling the perimeter always works      | A charger that signals its path before rushing across the arena      |
| Every build feels alike                  | A close-range orbiting shield or a piercing bolt as a second weapon  |
| Late choices feel predictable            | A weapon evolution unlocked by maxing a weapon and a related passive |
| Returning for scattered XP feels tedious | A rare pickup that pulls every gem toward the player                 |
| The last minute lacks a climax           | A timed elite that drops a chest with a free upgrade                 |
| Runs need longer-term goals              | Unlock a new starting weapon for surviving with a specific build     |

---

## 3. Gameplay balance considerations

Your initial configuration creates an interesting balance challenge.

| Statistic            | Current value |
| -------------------- | ------------: |
| Player speed         |      180 px/s |
| Enemy speed          |       55 px/s |
| Projectile speed     |      300 px/s |
| Firing interval      |     2 seconds |
| Enemy spawn interval |   1.5 seconds |
| Enemy HP             |             2 |
| Projectile damage    |             1 |
| Maximum enemies      |            10 |

Assuming every projectile hits, with no additional delay from the projectile limit:

- Maximum damage: 0.5 damage per second.
- Maximum kills: 15 enemies per minute.
- Enemy arrival rate: 40 enemies per minute until the population cap.

That means the player will inevitably accumulate enemies at the starting power level, which could work well for a survival game.

However, keep an eye on how quickly the player can earn their first upgrade.

### Suggested initial upgrade pool

| Upgrade               | Effect per level          | Suggested limit |
| --------------------- | ------------------------- | --------------- |
| Rapid Fire            | −15% firing interval      | 0.25s minimum   |
| High Velocity         | +75 px/s projectile speed | 900 px/s        |
| Additional Projectile | +1 concurrent projectile  | 8               |
| Heavy Rounds          | +1 damage                 | 5               |
| Quick Feet            | +15 px/s movement speed   | 300 px/s        |
| Magnet                | +25 px pickup radius      | 175 px          |
| Vitality              | +1 maximum HP and heal 1  | 12 HP           |

One particularly interesting interaction is between projectile speed, firing interval, and concurrent projectile count.

With a single active projectile, a shot traveling 900 pixels at 300 px/s takes three seconds to reach a stationary target. Reducing the firing interval below three seconds won't improve sustained firing in that situation until the projectile hits something or expires.

That makes projectile velocity and concurrent projectile upgrades meaningful. I'd preserve that interaction and see how it feels during playtesting.

## 4. Enemy scaling

I'd initially scale enemies using elapsed survival time, independently of player level.

For example:

| Elapsed time | Enemy HP | Speed | Spawn interval | Population cap |
| ------------ | -------: | ----: | -------------: | -------------: |
| 0–30s        |        2 |    55 |           1.5s |             10 |
| 30–60s       |        2 |    65 |           1.3s |             15 |
| 60–90s       |        3 |    75 |           1.1s |             20 |
| 90–120s      |        3 |    85 |           0.9s |             25 |
| 120–150s     |        4 |    95 |           0.7s |             35 |
| 150–180s     |        5 |   110 |           0.5s |             50 |

These are speculative playtesting values. I'd apply scaling to newly spawned enemies so existing enemies retain predictable behavior.
