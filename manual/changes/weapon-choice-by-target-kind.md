---
title: Fix units choosing a weapon that can't hit the target
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: key
  id: Secondary
  effect: changed
- type: key
  id: SAM
  effect: changed
credit:
- ZivDero
---

Units and buildings with two weapons could choose one that can't hit their target. For example, the Mammoth Tank (`4TNK`) fired its anti-aircraft missiles when it was ordered to attack the ground. While both weapons were reloading, the primary one was always chosen, even against an aircraft that only the secondary one could hit. Now they use the [other weapon](/systems/weapons/#secondary-weapon) in both cases. While the weapons reload, the choice is the same as when they are ready.

Buildings that fire both weapons at the same time, such as those with [`SAM=yes`](/keys/sam/), don't fire one that can't hit the target.

The game also no longer crashes when a unit whose only weapon has a warhead with `Webby=yes` is attacked by something that it can't catch in a web.
