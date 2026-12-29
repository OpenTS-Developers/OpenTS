---
key: OneFrameLight
summary: Makes a particle system give light as long as it has particles.
section: particle-systems#light
see_also: [LightSize, ParticleCap, BehavesLike]
when_omitted:
  kind: value
  value: "no"
---

The light is at the place of the particle system and doesn't follow the particles. Don't use it on `[GasCloudSys]`: this system is always at the same place on the map, regardless of where the gas is.
