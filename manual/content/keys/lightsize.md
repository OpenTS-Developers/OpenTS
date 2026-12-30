---
key: LightSize
summary: Size and brightness of the light from a particle system.
section: particle-systems#light
see_also: [BehavesLike, OneFrameLight, ParticleCap, SparkSpawnFrames]
when_omitted:
  kind: value
  value: "0"
---

Don't set it above `64`. With higher values, the light can look wrong or the game can crash. Very low values, such as `1`, give no visible light.

The light only makes its surroundings brighter. You can't give it a color.
