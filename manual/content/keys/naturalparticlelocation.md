---
key: NaturalParticleLocation
summary: Where the smoke of a building starts, in leptons.
section: particle-systems#building-smoke
see_also: [NaturalParticleSystem, DamageSmokeOffset, Cloakable]
when_omitted:
  kind: value
  value: 0,0,0
---

The location is measured from the middle of the cell that is highest up on the screen, at ground level. X goes to the lower right, and Y to the lower left. A cell is 256 leptons long, so the middle of a building with 3×2 cells is at `256,128,0`.

If the building can be cloaked, don't use `0,0,0`, or the smoke doesn't come back afterward. Use `0,0,1` instead.

Don't set it without a [`NaturalParticleSystem`](/keys/naturalparticlesystem/): the game crashes when the building uncloaks.
