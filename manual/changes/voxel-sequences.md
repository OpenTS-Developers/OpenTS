---
title: Add HVA sequences for voxel objects
category: feature
release: 0.2.0
targets:
- type: key
  id: DeathFrameRate
  scope: aircrafttype
  effect: added
- type: key
  id: DeathFrameRate
  scope: unittype-2
  effect: added
- type: key
  id: DeathFrames
  scope: aircrafttype
  effect: added
- type: key
  id: DeathFrames
  scope: unittype-2
  effect: added
- type: key
  id: FiringFrames
  scope: aircrafttype
  effect: added
- type: key
  id: FiringFrames
  scope: unittype-2
  effect: added
- type: key
  id: FiringSyncFrame1
  scope: aircrafttype
  effect: added
- type: key
  id: FiringSyncFrame1
  scope: unittype
  effect: removed
- type: key
  id: FiringSyncFrame2
  scope: aircrafttype
  effect: added
- type: key
  id: FiringSyncFrame2
  scope: unittype
  effect: removed
- type: key
  id: StartDeathFrame
  scope: aircrafttype
  effect: added
- type: key
  id: StartDeathFrame
  scope: unittype-2
  effect: added
- type: key
  id: StartFiringFrame
  scope: aircrafttype
  effect: added
- type: key
  id: StartFiringFrame
  scope: unittype-2
  effect: added
- type: key
  id: StartStandFrame
  scope: aircrafttype
  effect: added
- type: key
  id: StartStandFrame
  scope: unittype-2
  effect: added
- type: key
  id: StartWalkFrame
  scope: aircrafttype
  effect: added
- type: key
  id: StartWalkFrame
  scope: unittype-2
  effect: added
- type: key
  id: StandingFrames
  scope: aircrafttype
  effect: added
- type: key
  id: StandingFrames
  scope: unittype-2
  effect: added
- type: key
  id: Voxel
  effect: changed
- type: key
  id: WalkFrames
  scope: aircrafttype
  effect: added
- type: key
  id: WalkFrames
  scope: unittype-2
  effect: added
- type: system
  id: destruction-and-debris
  effect: changed
- type: system
  id: firing-geometry
  effect: changed
- type: system
  id: voxel-sequences
  effect: added
credit:
- Orac
---

SHP vehicle frame counts and starts keep their existing behavior. With `Voxel=yes`, voxel vehicles and aircraft can use the shared Art.ini sequence keys to assign HVA frames to movement, standing, firing and death; the engine selects frames from game state instead of playing an HVA animation.

While a voxel vehicle moves, its body stays on the walk sequence while its turret and barrel use firing frames when it shoots. `FiringSyncFrame1` and `FiringSyncFrame2` can time primary-burst rounds to firing frames on vehicles and voxel aircraft; an aircraft needs a valid firing range. Voxel vehicle wrecks keep their existing `MaxDeathCounter` lifetime.
