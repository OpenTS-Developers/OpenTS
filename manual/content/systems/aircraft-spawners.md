---
title: Aircraft spawners
summary: "How a carrier launches, directs, recovers, rearms and replaces its own aircraft."
category: weapons-projectiles
keys:
  - IonSensitive
  - MaxRandomSpawnOffset
  - NoSpawnAlt
  - Spawner
  - Spawns
  - SpawnLogicRate
  - SpawnRegenRate
  - SpawnReloadRate
  - SpawnsNumber
  - SpawnSpawnRate
related:
  - type: system
    id: aircraft-operations
  - type: system
    id: emp-pulse
  - type: system
    id: ion-storms
---

An aircraft spawner is an object with aircraft of its own. It launches them at the target of its weapon, takes them back aboard when they are out of ammunition, and builds replacements for the ones it loses. Infantry, vehicles, structures and aircraft can all be spawners.

## Setting up a spawner

A spawner needs both halves:

- Its type names the aircraft with [`Spawns`](/keys/spawns/#scope-aircrafttype) and says how many it has with [`SpawnsNumber`](/keys/spawnsnumber/).
- Its [`Primary`](/keys/primary/) or [`Secondary`](/keys/secondary/) weapon has [`Spawner=yes`](/keys/spawner/). Firing that weapon gives the target to the aircraft and launches no projectile.

```ini title="rules.ini"
[AircraftTypes]
99=HORNET

[CARRIER] ; example VehicleType
Primary=HornetLauncher
Spawns=HORNET
SpawnsNumber=3
SpawnRegenRate=600
SpawnReloadRate=150

[HornetLauncher]
Damage=1
Range=20
Projectile=Cannon ; must be able to hit whatever the aircraft should attack
Warhead=AP
Spawner=yes

[HORNET] ; with the other settings an aircraft needs
Primary=HornetBomb
Ammo=1
Strength=60
Selectable=no
```

The launching weapon decides when the spawner fires. Its [`Range`](/keys/range/) is how far from the spawner a target may be, and its projectile and warhead decide which targets the spawner accepts. The weapon itself deals no damage, and its [`ROF`](/keys/rof/#scope-weapontype) does not apply.

The aircraft does the damage with its own `Primary` weapon, and that weapon must also be able to hit the target. Aircraft never attack a target that is in the air.

The aircraft can be spawners themselves, but no type can launch its own type, directly or through the aircraft it launches. [`Spawns`](/keys/spawns/#scope-aircrafttype) says what happens to such a loop.

Give the aircraft [`Selectable=no`](/keys/selectable/#scope-aircrafttype). A selectable one takes the player's orders, but its spawner replaces them at its next decision. Also give it a limited [`Ammo`](/keys/ammo/), because one with unlimited ammunition returns only when its target is gone.

## Launch and attack

The spawner makes its decisions every [`SpawnLogicRate`](/keys/spawnlogicrate/) frames. When its weapon fires, the target is taken up at the next decision:

1. The spawner launches one aircraft every [`SpawnSpawnRate`](/keys/spawnspawnrate/) frames. Each launch plays the weapon's [`Report`](/keys/report/#scope-weapontype) sound.
2. Aircraft in the air wait beside the spawner until all of them are up. Destroyed aircraft are not waited for, but one that is still rearming is.
3. The whole wave attacks together.
4. An aircraft returns when it runs out of ammunition or can no longer attack the target.

No new wave starts until every aircraft in the air has docked or been lost. If the weapon fires at a different target meanwhile, the aircraft in the air switch to it.

The spawner fires only at a target within range, but its aircraft keep attacking one that moves out of range later.

## Return and service

A returning aircraft follows its spawner and lands on it. It is taken aboard as it touches down, so a spawner that keeps moving may have to stop before its aircraft can dock.

A spawner in the air takes an aircraft aboard in flight, once the aircraft is within a cell of it. An aircraft slower than its spawner cannot catch up until the spawner slows down or turns back.

[`SpawnReloadRate`](/keys/spawnreloadrate/) frames after docking, the aircraft regains all its ammunition and strength and can launch again. An aircraft that is destroyed is replaced [`SpawnRegenRate`](/keys/spawnregenrate/) frames later. The replacement appears aboard the spawner.

A voxel vehicle with [`NoSpawnAlt=yes`](/keys/nospawnalt/) is drawn with a separate model while none of its aircraft are aboard.

## Losing the target

| What happens | Aircraft in the air |
| --- | --- |
| The target is destroyed, or leaves the game | Return |
| The player gives the spawner a stop order | Return |
| The spawner gets a move order | Finish the attack |
| An [EMP](/systems/emp-pulse/) disables the spawner | Return and dock; none launches until the spawner recovers |
| An infantry or vehicle spawner's weapon becomes unable to fire, such as an [`IonSensitive=yes`](/keys/ionsensitive/) weapon in an ion storm | Return |

## Losing the spawner

The aircraft never outlive their spawner:

- When the spawner is destroyed, sold or otherwise removed, the aircraft in the air crash and the ones aboard are lost.
- When it is captured, the same happens to the old aircraft. The new owner gets replacements for the ones that were aboard at the next decision, and for the ones in the air after `SpawnRegenRate` frames.
- When it enters a transport, the aircraft in the air crash and the ones aboard stay aboard.
- When it deploys into another object, its aircraft are lost. The new object starts with a full set if its type is also a spawner.

## Ion storms

No aircraft launches during an [ion storm](/systems/ion-storms/) if the launching weapon has [`IonSensitive=yes`](/keys/ionsensitive/) or the storm would bring down the aircraft itself. Aircraft in the air when a storm starts crash as other aircraft do, and are replaced like any other loss.

## Effects on the owner's house

Every aircraft counts as one the house owns from the moment it exists, including while it is aboard. It therefore counts toward the aircraft type's [`BuildLimit`](/keys/buildlimit/) and the house's aircraft totals. Aircraft from a spawner never join AI teams, and their fire does not reveal the shroud.
