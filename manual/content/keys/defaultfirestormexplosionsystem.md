---
key: DefaultFirestormExplosionSystem
summary: Particle system for the explosion of vehicles and aircraft that a firestorm wall destroys.
section: laser-fences#units
when_omitted:
  kind: value
  value: none
---

:::danger
Set this particle system, or the game crashes when a firestorm wall destroys a vehicle or aircraft.
:::

Each vehicle or aircraft normally explodes with 7 to 9 of these particle systems, and its [`Explosion`](/keys/explosion/) isn't used.

If the particle system has [`BehavesLike=Spark`](/keys/behaveslike/#scope-particlesystemtype), its sparks fly in random directions, and its [`SpawnDirection`](/keys/spawndirection/) is ignored.
