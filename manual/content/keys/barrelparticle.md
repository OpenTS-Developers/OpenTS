---
key: BarrelParticle
summary: Particle system that appears at one in four exploding barrels, such as smoke.
section: terrain#barrels
see_also: [AmmoCrateDamage, BarrelExplode, BarrelDebris, Explodes]
when_omitted:
  kind: value
  value: none
---

:::danger
Always set a particle system if there are overlays with [`Explodes=yes`](/keys/explodes/#scope-overlaytype), or the game crashes when one of them explodes. This only happens at one in four explosions, so it is easy to miss in a test.
:::
