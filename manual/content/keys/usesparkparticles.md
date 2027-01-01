---
key: UseSparkParticles
summary: Shows sparks at the barrel when the weapon fires.
section: firing-geometry#spark-weapons
see_also: ["AttachedParticleSystem", "UseFireParticles", "ROF"]
when_omitted:
  kind: value
  value: "no"
---

Don't use a particle system with `BehavesLike=Spark` in the [`DamageParticleSystems`](/keys/damageparticlesystems/) of a vehicle or building with this weapon. When it is damaged, it can't fire while these sparks are visible.

On a building, the shots have to start at least 150 leptons above the ground, or the sparks disappear immediately.
