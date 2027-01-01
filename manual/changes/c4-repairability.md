---
title: C4 no longer works on buildings with Repairable=no
category: fix
release: 0.1.0
targets:
- type: system
  id: capture
  effect: changed
- type: key
  id: Repairable
  effect: changed
credit: [ZivDero, dkeeton]
---

Infantry with `C4=yes` or the `C4` ability can now only plant [charges](/systems/capture/#demolition-charges) on buildings with [`Repairable=yes`](/keys/repairable/), regardless of whether a player, the AI or a mission gives the order. An order for any other building is canceled.
