---
title: Add AttackController to choose whether an aircraft hovers or strafes
category: feature
release: 0.3.0
targets:
- type: key
  id: AttackController
  effect: added
credit: [ZivDero]
---

[`AttackController`](/keys/attackcontroller/) in the section of an aircraft in `rules.ini` sets how it attacks, regardless of its projectile. With `Hover`, it fires from the same position. With `Shuffle`, it flies to a new one after each salvo. With `Strafe`, it fires while it flies over the target.
