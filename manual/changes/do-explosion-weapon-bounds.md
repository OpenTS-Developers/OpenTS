---
title: Fix Do Explosion At with a weapon number that doesn't exist
category: fix
release: 0.2.0
targets:
- type: action
  id: TACTION_DO_EXPLOSION
  effect: changed
credit: [ZivDero]
---

With a negative number, or one after the last weapon, the action [Do Explosion At...](/mapping/actions/taction-do-explosion/) read data outside of the list of weapons. Now it has no effect with such a number.
