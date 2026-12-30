---
title: Fix a crash when smoke with a small Radius turns into its next particle
category: fix
release: 0.3.0
targets:
- type: key
  id: Radius
  effect: changed
- type: key
  id: NextParticle
  effect: changed
credit:
- ZivDero
---

The game crashed when a smoke particle with a [`NextParticle`](/keys/nextparticle/) and a [`Radius`](/keys/radius/) below `8` disappeared. Now the two new particles appear at its place.
