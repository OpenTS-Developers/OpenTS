---
key: IgnoresFirestorm
scope: aircrafttype
label: Units and projectiles
summary: Prevents active firestorm walls from destroying this unit or projectile. Doesn't work for flying jumpjets.
section: [laser-fences#units, laser-fences#projectiles]
when_omitted:
  kind: value
  value: "no"
---

Units on the ground with this setting still can't enter an active wall. The setting only saves them when the wall is switched on, so it is mainly useful for aircraft.

Projectiles with [`Inviso=yes`](/keys/inviso/) are normally stopped anyway. If a projectile [splits](/keys/splits/), set `IgnoresFirestorm=yes` on the new projectiles too, or the wall stops them.
