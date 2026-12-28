# Ground movement, pathing and avoidance

What a ground unit does in each game loop, how it finds a path, how units push each other, and what no-fly zones and pausing do. Written for map makers; the painted pathing layer of a map is described in [painted-pathing-layer.md](painted-pathing-layer.md), game loops and clocks in [frame-and-clocks.md](frame-and-clocks.md).

> Observed on S2C 5.0.15.96921. **[C]** = read in the client's code, **[M]** = measured in controlled test games, **[I]** = inferred.

## 1. One game loop

1. Each unit: check whether it has arrived; stop, brake or turn.
2. Each unit: take the current speed, acceleration and deceleration, then set the velocity for this loop.
3. All units together: update changed footprints, push units apart, turn them, and move each unit **once** by its velocity, limited to the playable area. [C]

There are no smaller steps within a loop. A Marine moves 0.140625 per loop (2.25 per game second) from the first loop on, without a ramp. [M]

Speed is limited to 0-10 per loop. Time scale changes the speed value itself, not the length of the loop. [C]

## 2. Movers

All five mover types of the catalog have the same five fields (`Flags`, `HeightMap`, `PathMode`, `PlacementArray`, `RestoreHeightDuration`). `CMoverAvoid` and `CMoverFlock` have **no** settings for separation or push strength; what differs is the code they select: [C]

| Mover | Ground movement |
|---|---|
| `CMoverAvoid` | full step: finds paths, accelerates and brakes, smooths the direction, steers around others |
| `CMoverFlock` | goes in a straight line to its goal every loop, never looks for a path, keeps a distance to others |
| `CMover`, `CMoverNull` | no path movement; only the idle behaviour of section 4 |
| `CMoverMissile` | has its own controller |

The Avoid step mixes the direction to the next waypoint with the previous direction at 16 to 15, so turns are rounded.

## 3. Pathing

- **A path is found at once**, in the loop that needs it. There is no queue and no limit per loop. In tests with 1, 10 and 40 units ordered at the same time, all moved on the next loop. [C, M]
- The search runs over a mesh of triangles, not over the cells of the pathing grid. A very long or winding search is probably cut off and gives the best partial path. [I]
- A unit keeps only two waypoints and the goal. It goes on to the next waypoint as soon as the straight line to it is free. [C]
- If there is no path, the unit walks to the nearest point it can reach and tries again every 8 loops. Units do this on different loops. [C]
- A building that is placed or destroyed rebuilds the changing part of the mesh in the same loop. Moving units notice it when their straight line is blocked and look for a new path at once. [C]

## 4. Pushing and separation

All pushing changes the velocity, never the position directly. [C]

| Effect | When |
|---|---|
| Idle separation | idle units that overlap neighbours (radius plus 1) drift apart, at up to a quarter of their speed |
| Steering ahead | moving units with `CMoverAvoid` |
| Flock distance | uses `SeparationRadius` of both units, up to 8 neighbours |
| Collision | overlapping pairs are pushed apart, four rounds per loop, weighted by moving or idle, speed and rank |
| Terrain | the step is shortened or slides along the edge of unpathable ground |

Measured: [M]

- 32 Marines created on one point drift apart and are at rest after about 22 loops.
- An idle Marine whose place is taken by an ordered Marauder is pushed aside, waits about 22 loops and then walks back to its old place.
- Two groups that cross deviate sideways by 0.2 to 1.7. The same random seed gives exactly the same positions; another seed differs from loop 3 on.

The `Collide` field has 32 layers, `Air1`-`Air16` and `Land1`-`Land16`. We found no use of `PushPriority` that we could confirm.

## 5. No-fly zones

`PathAddNoFlyZone` and `PathRemoveNoFlyZonesInRegion` do **not** change pathing. No path search looks at the zones; they only push units that are already near: [C]

- The push applies to units whose `Collide` has at least one Air layer and **no** Land layer.
- Units inside the inner radius are pushed out; further out they slide around the zone.
- Walking units ignore the zones. Four Marines crossed a zone with inner radius 3 and outer radius 6 without any change in speed or direction. [M]
- Four Vikings flew straight on until they came near the outer radius, went around the zone in an arc, and continued straight. [M]
- Stock missiles are not affected either, because they have no `Collide` entry. [C]

To block ground units use footprints, `PathingModify` or the painted pathing layer.

## 6. Paused units

`c_unitStatePaused` stops a unit completely: no orders, no mover, time scale 0, and pushes give it no velocity. [C]

## 7. Trigger functions

| Functions | Effect |
|---|---|
| `PathingType`, `PathingModify` | read or change ground pathing |
| `PointPathingPassable`, `PointPathingIsConnected`, `PointPathingCliffLevel`, `UnitPathableToPoint`, `UnitPathableToUnit` | read-only questions |
| `PointPathingCost` | runs a complete path search on every call, so avoid it in tight loops |
| `PathAddNoFlyZone`, `PathRemoveNoFlyZonesInRegion` | push zones for air units (section 5) |
| `PathCreateForUnit`, `PathAddWayPoint`, `PathSetMinimumStepCount` and the other `Path...` functions | **drawings** of a path (lines, step models, colours); no effect on movement |

## Not known

- The exact point at which a search is cut off.
- Why a pushed idle unit waits before it walks back.
- The meaning of `PushPriority`.
