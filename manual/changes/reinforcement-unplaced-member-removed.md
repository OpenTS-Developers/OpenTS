---
title: Remove every reinforcement member that cannot be delivered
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

When a reinforcement member could not be placed, the members after it were destroyed except the next one, which stayed off the map for the rest of the scenario. It still counted among its house's objects and stayed a member of its team, so, for example, a multiplayer house could not be defeated by losing everything else. That member is now destroyed with the others.
