---
key: MaxRandomSpawnOffset
summary: How far, in leptons, an aircraft spawner may move the point where an aircraft appears.
see_also: ["Spawns", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "0"
---

An aircraft launched by an [aircraft spawner](/systems/aircraft-spawners/) normally appears at the muzzle of the launching weapon. With a value above `0`, the point moves by a random distance from `0` to this many leptons along the map's X axis, and by another along its Y axis. A cell is 256 leptons wide.

The point only ever moves toward higher X and Y coordinates. It keeps its height, unless the ground there is higher; the aircraft then appears just above the ground. If the moved point is off the map, the aircraft appears at the muzzle. A negative value counts as `0`.

Set it in the type's `rules.ini` section, not in its `art.ini` section.
