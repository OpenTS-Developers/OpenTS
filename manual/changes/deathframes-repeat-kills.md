---
title: Fix vehicle wrecks giving experience and dropping Tiberium again when they are hit
category: fix
release: 0.2.0
targets:
- type: key
  id: DeathFrames
  effect: changed
credit: [ZivDero, JoyfulShush]
---

This happened to destroyed vehicles with [`DeathFrames`](/keys/deathframes/) in `art.ini`. Each hit during their death animation could count as another kill, give experience again and drop their Tiberium again. Now this only happens once.

JoyfulShush wrote the Vinifera fix that this is based on.
