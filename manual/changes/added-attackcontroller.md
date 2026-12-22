---
title: Choose how an aircraft attacks
category: feature
release: 0.3.0
targets:
- type: key
  id: AttackController
  effect: added
credit: [ZivDero]
---

Set `AttackController` on an aircraft type in `rules.ini` to make it hover or strafe whatever projectile it fires. `Hover` keeps its firing position between salvos, `Shuffle` changes it for each salvo, and `Strafe` attacks in passes over the target.
