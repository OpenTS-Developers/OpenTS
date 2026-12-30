---
key: FireAngle
summary: The angle of a unit's barrel above level while it has no target, in degrees.
section: unit-artwork#voxel-models
when_omitted:
  kind: context-dependent
  note: "11.25 degrees above level."
---

`0` is level, `90` points straight up, and negative values point down. The barrel is drawn in steps of 11.25 degrees, so small changes often make no visible difference.

It is only visible on units with a voxel barrel. When the unit has a target, the barrel is raised for its primary weapon instead.

Always set `FireAngle` in `art.ini`. The game also reads it from the section of the unit in `rules.ini`, but there it is measured in units of 1/256 of a full turn.
