---
title: Fix reinforcements that never arrived but still counted as units
category: fix
release: 0.3.0
targets:
- type: action
  id: TACTION_REINFORCEMENTS
  effect: changed
- type: action
  id: TACTION_REINFORCEMENTS_SPECIAL
  effect: changed
credit: [ZivDero]
---

If a unit in a team of [reinforcements](/mapping/actions/taction-reinforcements/) couldn't be placed, the units after it were destroyed, except the next one. This one never appeared on the map, but still counted as a unit of its house and a member of its team. In multiplayer, for example, a player who had lost everything else wasn't defeated. Now this unit is destroyed too.
