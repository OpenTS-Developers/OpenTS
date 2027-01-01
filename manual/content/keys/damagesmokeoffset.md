---
key: DamageSmokeOffset
summary: Moves the smoke and sparks of a damaged unit or building, in leptons.
section: destruction-and-debris#smoke-and-sparks
see_also: [DamageParticleSystems, NaturalParticleLocation]
when_omitted:
  kind: value
  value: 0,0,0
---

X and Y are directions on the map and don't turn with the unit, so only use them for buildings.

On a building, the sparks start at the center and the smoke at the top corner of the foundation. The offset is added to both.
