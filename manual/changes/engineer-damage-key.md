---
title: Fix EngineerCaptureLevel also changing EngineerDamage
category: fix
release: 0.1.0
targets:
- type: key
  id: EngineerDamage
  effect: added
credit: [ZivDero, tomsons26]
---

[`EngineerDamage`](/keys/engineerdamage/) in `[General]` is now read from its own line. Before, the game used the value of [`EngineerCaptureLevel`](/keys/engineercapturelevel/) for it. `EngineerDamage` has no effect in the game, so the game plays the same as before.
