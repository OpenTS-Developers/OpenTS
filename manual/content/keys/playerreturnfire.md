---
key: PlayerReturnFire
summary: "Lets the player's units return fire on all missions that allow it, not only while they are on guard or patrol."
section: target-selection#returning-fire
when_omitted:
  kind: value
  value: "no"
---

The player's buildings return fire on all these missions anyway. With `yes`, damaged ones even do it on missions with [`Retaliate=no`](/keys/retaliate/#scope-mission-behavior), unless their primary weapon can hit targets in the air.
