---
title: Fix harvesters and aircraft choosing distant buildings on large maps
category: fix
release: 0.2.0
targets:
- type: key
  id: Dock
  effect: changed
- type: system
  id: tiberium
  effect: changed
credit: [ZivDero]
---

If a harvester or aircraft was more than about 181 cells away from the buildings in its [`Dock`](/keys/dock/) list, the game calculated the distance wrong. A harvester could drive to a refinery that was farther away than another one, and an aircraft could fly to a landing pad that was farther away. Now the distance is right, and they choose as they do on smaller maps.
