---
key: TurretSpins
summary: "Makes a vehicle's turret turn all the time instead of aiming."
section: weapons#turrets
see_also: ["Turret"]
when_omitted:
  kind: value
  value: "no"
---

It needs [`Turret=yes`](/keys/turret/). The turret goes around once every 32 frames, regardless of the vehicle's `ROT`.

An armed vehicle can only fire while the turret points at the target.
