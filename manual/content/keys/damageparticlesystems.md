---
key: DamageParticleSystems
summary: Particle systems for the smoke and sparks of a damaged unit or building.
section: destruction-and-debris#smoke-and-sparks
see_also: [DamageSmokeOffset, ConditionYellow, ConditionRed, ConditionYellowSparkingProbability, ConditionRedSparkingProbability, Cyborg]
when_omitted:
  kind: value
  value: ""
---

If a unit or building is already damaged when a mission starts, it can have sparks, but no smoke at first.

Don't use sparks on a unit or building that has a weapon with [`UseSparkParticles=yes`](/keys/usesparkparticles/): it can't fire while the sparks are visible.

Smoke works for all infantry, but sparks only work for cyborgs ([`Cyborg=yes`](/keys/cyborg/)). For the sparks, the last rules file that the game loads, normally the map, also has to have the section of the cyborg.
