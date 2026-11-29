# How often does StarCraft II update a missile, a timer, a weapon, a unit? What we measured

Derived from the engine analysis behind this repository (simulation tick lifecycle, sections 9 and 9a; ground movement, pathing and avoidance, section 8), as of 2026-11-29.

> **Scope.** Everything here was measured on one game build, the China-region client **5.0.15.96921**. The international (Global) client was **not tested**.
> Missile results come from one missile (the Hydralisk's needle spine) fired at a standing Bunker. "Time scale" means the trigger/data time scale
> (`Set Global Time Scale`, unit time scale), **not** the lobby game speed, which was not tested. The game ran without a renderer, so nothing here
> says anything about what actors draw.

A **game loop** is one step of the simulation: 1/16 of a game second (0.0625 s). All counts below are in loops.

## Verdicts at a glance

Labels: **CONFIRMED** (measured in a running game), **CONFIRMED (code only)** (read from the game's code, not measured), **PARTLY** (one part
holds, another does not), **CONTRADICTED** (measured against the claim), **NOT TESTED**.

| # | Claim, in short | Verdict |
|---|---|---|
| 1 | Missiles simulate 32 times per second, double a normal unit | PARTLY |
| 2 | The missile simulates twice per loop and pushes data to the actor | PARTLY |
| 3 | Triggers, behaviours, effects and damage run on the 1/16 s interval | CONFIRMED (triggers, damage); CONFIRMED (code only) (behaviours, effects) |
| 4 | The 1/32 missile step has gameplay effect: it decides when the missile hits | PARTLY |
| 5 | Impact is held until the next game loop | CONFIRMED |
| 6 | Actors run at 1/32 s / at frame rate | NOT TESTED |
| 7 | Data delays do not round: a 0.1 s weapon alternates 1 and 2 loops | PARTLY (weapons and buffs measured; effect periods NOT TESTED) |
| 8 | `Wait(0.0)` gives a thread that ticks 32 times per second | PARTLY |
| 9 | The engine runs at 1/32 s and most logic moves every other tick | CONTRADICTED (code); measurements agree |
| 10 | A fast missile can pass a unit between 1/16 s checks | NOT TESTED |
| 11 | Changing the time scale changes how many updates a missile gets | PARTLY (and it can halve the missile's speed) |
| 12 | `Wait` and periodic events take whole loops; `Wait(0.1)` is 0.125 s | CONFIRMED for the values tested |
| 13 | Damage the loop after arrival; missile unit removed three loops after arrival | CONFIRMED |
| 14 | Missiles can be made to collide with no-fly zones through data | CONTRADICTED |
| 15 | Ground units move once per loop, with no half-steps | CONFIRMED |
| 16 | Avoid / Flock movers have avoidance settings you can tune | CONTRADICTED (code only) |
| 17 | Ordering many units at once delays their pathfinding | CONTRADICTED for up to 40 units in open terrain |
| 18 | Unit movement and avoidance are deterministic | CONFIRMED (same seed); differs between seeds |
| 19 | A no-fly zone placed at runtime pushes ground units around it | CONTRADICTED for ground units (Marines); air units pushed |

## What to do in your map

- Think in multiples of 0.0625 s. A `Wait` or periodic event of 0.1 s really takes 0.125 s, every time.
- For an exact weapon fire rate, set the weapon's **Random Delay Minimum** and **Random Delay Maximum** to 0. Every weapon inherits -0.0625 / +0.125 unless you change it.
- Expect the impact effect one loop after a missile stops moving, and the missile unit to exist for three loops after arrival.
- Nothing a trigger can read changes at half-loop steps. A missile's position, like any unit's, changes once per loop.
- Be careful with time scales slightly above 1.0 on anything that fires missiles (card 11): at some values missiles fly at half the expected speed.

## How we measured

Two methods. **Free-running:** a test map logs a line from triggers whenever something happens (a poll, a `Wait` resuming, damage, a unit
created); each line is stamped with the game loop. **Single-stepping:** the game is advanced exactly one loop at a time and, between loops, the
missile's state is inspected in an instrumented client. Both methods gave the same missile timeline. Attackers were invulnerable and the target
was healed every loop so that shot series were never interrupted. Reference values are listed at the end.

## Missiles

### 1. "Missiles simulate their game state 32 times per second, double the rate of a normal unit."
**PARTLY.**
- **Evidence.** At time scale 1.0 a flying missile's flight path was sampled twice in each loop, apart from a single sample in its first and its last loop. A ground unit is moved once per loop (card 15). But the missile's position as the game sees it changed only once per loop: it differed between the two trigger passes of a loop in 176 of 176 flight loops, and was unchanged from the end of one loop to the start of the next in 263 of 263.
- **For your map.** The "32 per second" is the flight path only. Triggers, validators and effects never see a half-loop position.
- **Caveat.** One missile type.

### 2. "The game part of the missile simulates twice per game loop and pushes the data to the actor side."
**PARTLY.**
- **Evidence.** Twice per loop: measured (card 1). Handing each sample to the actor: CONFIRMED (code only). The test client had no renderer, so the actor side could not be observed.
- **For your map.** No practical change.

### 4. "The 1/32 missile step has gameplay effect: it decides when the missile hits."
**PARTLY.**
- **Evidence.** The missile's arrival is worked out inside the half-steps, but the hit itself always happened on a whole loop: the loop after the missile last moved. The code shows why: the missile marks itself finished only at the start of the next loop, and the hit check runs after that in the same loop. With the attacker at 3.5, 4.0 and 5.5 from the target, launch to impact took 3 loops; at 6.5 it took 4.
- **For your map.** Small range changes move the hit by a whole loop or not at all, never by half a loop.
- **Caveat.** Four distances, one missile, time scale 1.0. Closer than 3.5 the Hydralisk did not fire in our setup (not investigated).

### 5. "The impact is buffered to the next game tick."
**CONFIRMED.**
- **Evidence.** Impact and damage ran in the loop after the missile's last movement in every stepped run (all time scales and all ranges tried). The missile's own motion had reached its finished state one loop before the impact loop in three of the four ranges (3.5, 4.0, 6.5); at 5.5 it flipped to finished inside the impact loop itself, as it did at the off-1.0 time scales. In the free-running game, damage came 3 loops after the missile was created in 99 of 99 shots.
- **For your map.** Allow at least one loop between "the missile got there" and its impact effect.
- **Caveat.** Other paths to impact (launch at zero distance, bounce, retarget, interruption) are CONFIRMED (code only).

### 13. "Damage is applied the loop after arrival; the missile unit is removed three loops after arrival."
**CONFIRMED.**
- **Evidence.** At time scale 1.0: the missile arrives in loop N, impact effect and damage in N+1, finish effect and cleanup in N+2, the unit is gone in N+3. Both missiles of the stepped baseline run matched exactly, and the damage timing held in 99 of 99 free-running shots.
- **For your map.** A "unit dies" or "unit removed" trigger on a missile fires later than its damage. Do not use it as the moment of the hit.
- **Figure.** ![One missile's life, loop by loop](img/missile-timing/missile-life-measured.svg)

### 11. "Changing the time scale changes how many updates a missile gets."
**PARTLY, with a side effect that matters.**
- **Evidence.** Normally the half-step stretches with the time scale and the count stays at two per loop. Seven of twelve scales tested behaved this way (1.0386x, 1.0391x, 1.0620x, 1.1719x, 1.2207x, 1.5x, 2.0x), and the missile covered exactly the distance the scale implies. At five scales (1.039x, 1.062x, 1.172x, 1.234x, 1.710x; exact values in the appendix) the two samples merged into one per loop, **and the missile covered exactly half the expected distance per loop** (ratio 0.500 in all five). At 1.039x the missile took 4 loops to hit instead of 3. All twelve outcomes were predicted in advance from the game's step arithmetic. The code explains the halving: each update moves the missile a fixed distance, however much time it covers, so one update per loop instead of two moves half as far.
- **For your map.** If a unit or the whole game runs at a time scale a little above 1.0, its missiles may fly at half speed. The affected values are narrow and sit right next to unaffected ones, so test the exact value you use. The round values 0.5x, 1.0x, 1.5x and 2.0x were fine.
- **Caveat.** Hydralisk missile, one missile per scale. All twelve swept scales were above 1.0x; at 0.5x, 0.732x and 1.0x (earlier stepped runs) the two samples never merged. By the code, affected values exist only above 1.0x.
- **Figures.** ![Distance ratio by time scale](img/missile-timing/missile-scale-sweep.svg) ![Samples per loop at four scales](img/missile-timing/missile-samples-by-scale.svg)

### 10. "A fast missile can bypass a unit between 1/16 s checks."
**NOT TESTED.**
- **What the code indicates.** Arrival at the target is decided per half-step, and area searches along the path cover the whole distance travelled in a loop. No fast-missile run was made.

### 14. "Missiles can be made to collide with no-fly zones by giving the missile unit Collide flags."
**CONTRADICTED.**
- **Evidence.** The missile mover contains a check against no-fly-zone circles, but it never switched on: not for the stock missile unit, and not with `Collide` set to an air layer or a ground layer (both overrides were confirmed loaded). A second condition on the unit type blocks it, and that condition is set on the missile unit and cannot be changed through any data field we found.
- **For your map.** Do not expect `PathAddNoFlyZone` to stop missiles. Use search effects or validators.

## Triggers and waits

### 3. "Everything else (triggers, behaviours, effects, damage) runs on the same 1/16 s game logic interval."
**CONFIRMED** for triggers and damage; **CONFIRMED (code only)** for behaviours and effects.
- **Evidence.** Game time advanced by exactly 1/16 s per loop in 1201 of 1201 loops. Every damage event landed on a loop.

### 8. "`Wait(0.0)` gives a thread that ticks 32 times per second."
**PARTLY.**
- **Evidence.** A thread looping on `Wait(0.0)` ran exactly twice per loop in 1199 of 1199 loops. Both runs see the same game time. One comes before units are updated and one after.
- **For your map.** It is not an even 1/32 s clock. The second run sees this loop's new positions; the first sees the same state as the previous second run.

### 12. "`Wait` and periodic event timers take whole loops; `Wait(0.1)` is 0.125 s."
**CONFIRMED for the values tested.**
- **Evidence.** `Wait(0.1)`: 2 loops in 159 of 159. `Wait(0.0625)` and `Wait(0.03125)`: 1 loop in 159 of 159 each. A periodic event of 0.1 s: 2 loops in 674 of 674. No averaging: a 0.1 s wait never alternates between 1 and 2 loops.
- **Rounding.** Durations off the loop grid round up: 0.07 s took 2 loops, 0.126 s and 0.13 s took 3, 0.19 s took 4, 0.9 s took 15, the same for `Wait`, periodic events and periodic timers (`TimerStart`). The one exception, 0.0626 s, took 1 loop: the game stores the time in 1/4096 s units, where it becomes exactly one loop.
- **Figure.** ![Wait and periodic event gaps](img/missile-timing/timer-gaps-measured.svg)

### 9. "The engine runs on 1/32 intervals but most logic only progresses every other tick."
**CONTRADICTED (code); measurements agree.**
- **Evidence.** The code has one step of 1/16 s. No half-loop game time appeared in 1201 loops. The only half-steps found are inside the missile's own path update (card 1) and the two trigger passes per loop (card 8), which share one game time.

## Weapons and data timers

### 7. "Delays in data do not round: a 0.1 s weapon alternates 1 and 2 ticks and averages out."
**PARTLY.**
- **Evidence, random delay set to 0.** Shot gaps took only the two whole-loop values either side of the period, and averaged the period: 0.15 s (2.4 loops) gave gaps of 2 (309 times) and 3 (205 times), mean 2.399; 0.2 s (3.2 loops) gave 3 (309) and 4 (76), mean 3.197. So fractional periods are carried over, not rounded up. A 0.1 s Marine weapon did alternate 1 and 2 loops, but in a fixed 1, 2, 2 pattern (247 and 494), mean 1.667 loops instead of 1.6. Further runs explain it: it happens for any weapon whose period is under 2 loops (0.1 s gave the same 1, 2, 2 pattern on the Ghost and the Hydralisk; 0.11 s averaged 1.801 loops, 0.12 s 1.924), and it matches a weapon firing at most once per loop, with leftover time dropped when it would allow a second shot in the same loop. Whole-loop periods were exact, and a random delay fixed at 0.0625 s added exactly one loop to every gap.
- **Evidence, default random delay.** Every weapon inherits a random delay of -0.0625 to +0.125 s. With it, the same three weapons averaged 2.244, 2.836 and 3.660 loops (periods 1.6, 2.4, 3.2), with gaps spread over four or five values. The unmodified Marine and Hydralisk weapons behaved the same way: 14.37 loops against a period of 13.77, and 13.69 against 13.28.
- **For your map.** Default weapons fire about half a loop (0.03 s) slower than their period, with jitter. Set both random delay fields to 0 for an exact, repeatable rate.
- **Caveat.** Three weapons. The only difference between the two overridden runs was the random delay, so it is isolated; the stock weapon figures (14.37 and 13.69) are unmodified. Buff periods carry the remainder exactly (0.1 s averaged 1.601 loops, 0.07 s 1.120), without the once-per-loop excess weapons show. Effect (persistent) periods were NOT TESTED.
- **Figure.** ![Weapon gaps, default random delay versus 0](img/missile-timing/weapon-gaps-default-vs-pinned.svg)

## Actors

### 6. "Actors run on a 1/32 s interval." / "Actors run at frame rate, separate from the simulation."
**NOT TESTED.** The test client had no renderer. This also leaves untested any claim that missiles look smooth because the actor fills in between game positions.

## Unit movement and pathing

### 15. "Ground units move once per game loop, with no half-steps."
**CONFIRMED.**
- **Evidence.** A walking Marine moved exactly 0.140625 per loop (2.25 per game second) for 63 loops in a row, at full speed from the first loop.

### 16. "Avoid and Flock movers have avoidance settings you can tune."
**CONTRADICTED (code only).**
- **Evidence.** These mover types have no fields beyond the common mover ones (Flags, Height Map, Path Mode, Placement Array, Restore Height Duration). Only the type itself changes behaviour.

### 17. "Ordering many units at once delays their pathfinding."
**CONTRADICTED** for the case tested.
- **Evidence.** 1, 10 and 40 units given a move order in the same loop all started moving in the next loop.
- **Caveat.** Open terrain only.

### 18. "Unit movement and avoidance are deterministic."
**CONFIRMED** for one seed; outcomes differ between seeds.
- **Evidence.** 16 Marines crossing 16 Zerglings: two runs with the same random seed matched in all 119 compared loops. With a different seed, positions diverged from loop 3. Units were pushed 0.2 to 1.7 off their line (about 0.9 on average).
- **For your map.** Do not rely on exact positions after units crowd each other; they change from game to game.
- **Also seen.** 32 Marines created on one point spread out between loops 2 and 19 and were settled by loop 22. A Marauder walked onto an idle Marine: the Marine was pushed aside on every loop while they touched, then 22 loops later walked back to its spot and pushed the Marauder aside.

### 19. "A no-fly zone added at runtime pushes ground units around it."
**CONTRADICTED** for Marines; air units are pushed.
- **Evidence.** Four Marines walked straight through a `PathAddNoFlyZone` placed on their route: same speed, no sideways movement, over 260 loops.
- **Air units.** Four Vikings sent along the same route all curved around the zone: they started to turn when about 6.8 from its centre and passed about 3.75 from it, then flew on straight.
- **Caveat.** The zone had inner radius 3 and outer radius 6 (an earlier run with inner radius 0 was effectively a point and is not counted). The code explains the difference: the push-out only considers units whose collision layers are air-only (flying units), so ground units are never pushed.

## Not tested

Actors and rendering; lobby game speed; the Global client; persistent-effect periods; fast missiles passing
units; missiles other than the Hydralisk's; moving targets.

## Reference values

| Card | Value |
|---|---|
| all | Client build `SC2_x64-5.0.15.96921.exe` (China region); one loop adds 256 to game time in 1/4096 s units |
| 11 | Time scales as integers out of 4096. Merged (half distance): 4255, 4351, 4799, 5055, 7006. Normal: 4254, 4256, 4350, 4800, 5000, 6144, 8192 |
| 7 | Default from `core.sc2mod` `GameData/WeaponData.xml`, entry `CWeaponLegacy default="1"`: `RandomDelayMin -0.0625`, `RandomDelayMax 0.125` |
| 14 | Collide overrides tried on the missile unit: `Collide Air1`, `Collide Land1` |
