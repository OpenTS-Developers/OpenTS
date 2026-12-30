---
title: Fix new vehicles of the AI staying next to factories with WeaponsFactory=no
category: fix
release: 0.1.0
targets:
- type: system
  id: production
  effect: changed
credit: [ZivDero, Rampastring]
---

A new vehicle of the AI from a factory with [`WeaponsFactory=no`](/keys/weaponsfactory/) now leaves the factory and then drives on to the position in the base that it guards. Before, it could stop in the factory or beside it, for example when it found a target immediately.
