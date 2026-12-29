---
title: Fix the AI having no enemy when its nearest neighbor is an ally
category: fix
release: 0.2.0
targets:
- type: system
  id: base-attacked
  effect: changed
credit: [ZivDero, dkeeton]
---

In skirmish and multiplayer, an AI chose the nearest player as its first [enemy](/systems/base-attacked/#enemies), even if this was an ally. Because an ally never becomes the enemy, the AI then had none until another player angered it, usually by attacking it. Now it ignores its allies and chooses the nearest other player.

dkeeton wrote the ts-patches change that this is based on.
