---
title: Voxel sequences
summary: Assigns HVA frame ranges to movement, standing, firing and death sequences on voxel vehicles and aircraft.
category: rendering-presentation
keys:
  - Voxel
  - WalkFrames
  - StartWalkFrame
  - StandingFrames
  - StartStandFrame
  - FiringFrames
  - StartFiringFrame
  - FiringSyncFrame1
  - FiringSyncFrame2
  - DeathFrames
  - StartDeathFrame
  - DeathFrameRate
related:
  - type: format
    id: vxl-hva
  - type: system
    id: firing-geometry
  - type: system
    id: destruction-and-debris
---

Voxel vehicles and aircraft use the frame ranges in their `.HVA` motion files for named sequences. The engine selects frames from each range as the object moves, stands, fires or dies; it does not play an HVA animation automatically. [VXL and HVA models](/formats/vxl-hva/) describes the files and their frame data.

## Assign frame ranges

The sequence counts set the lengths of four ranges: `WalkFrames`, `StandingFrames`, `FiringFrames` and `DeathFrames`. Each range appears once in the shared HVA timeline, not once per facing. The matching `Start...Frame` key sets each range's zero-based first frame. A missing count disables that sequence, except that `StandingFrames` defaults to one when `FiringFrames` is positive.

When a start is omitted or set to `-1`, the engine places that range after the preceding configured ranges in this order: walk, standing, firing, death. The first automatic range starts at HVA frame `0`. An explicit start can put a range elsewhere; the engine checks that it fits the HVA but does not check for overlap. A range that extends past the HVA's frame count is disabled. If the VXL/HVA pair fails to load, all configured sequences for that model are disabled.

On vehicles, keep `FiringFrames` and `DeathFrames` between `0` and `127`. Their existing signed-byte fields also control firing playback and wreck behavior. `WalkFrames` is stored in the same kind of field; when `StartDeathFrame` and `MaxDeathCounter` use their defaults, it can affect the wreck's default lifetime. Aircraft sequence counts use integer fields and are limited by the HVA frame count instead.

## Select frames during play

Walk and standing sequences loop. A unit uses the walk range while moving and the standing range while it occupies a cell at rest; a voxel aircraft uses them while airborne or moving and while landed at rest. If a standing range is unavailable, the object uses the first walk frame when one is configured. A voxel vehicle without a configured walk range keeps its existing whole-HVA frame cycle; a voxel aircraft without one draws HVA frame `0`.

A firing sequence plays for a shot. A vehicle with no sync key starts it after the shot; a configured [`FiringSyncFrame1`](/keys/firingsyncframe1/) or [`FiringSyncFrame2`](/keys/firingsyncframe2/) starts the countdown before its matching primary-burst round. A voxel aircraft uses the firing range for this sync only when the range is valid. For a moving voxel vehicle, the body stays on its walk sequence while its turret and barrel use the firing frame.

The death sequence advances at the rate set by [`DeathFrameRate`](/keys/deathframerate/) and holds its final frame. On a vehicle, [`MaxDeathCounter`](/keys/maxdeathcounter/) still determines when the wreck is removed. An invalid death range disables the sequence, not the vehicle's wreck behavior.
