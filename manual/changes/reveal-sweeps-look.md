---
title: Fix the area that players see after an alliance or after spying on a radar
category: fix
release: 0.2.0
targets:
- type: key
  id: AllyReveal
  effect: changed
- type: system
  id: map-visibility
  effect: changed
credit: [ZivDero]
---

A player's units and buildings reveal the map around them when this player becomes your ally with [`AllyReveal=yes`](/keys/allyreveal/), or when your spy enters their radar. They now reveal what they normally see. Before, it was a circle around their center with the radius of their `Sight`.

- **Infantry, vehicles and buildings** now also get the bonuses for [height](/systems/map-visibility/#height) and [veterans](/systems/veterancy/#sight), and don't reveal anything before they have entered the playable area. Buildings reveal the map around the top cell of their foundation.
- **Aircraft** get no bonus for their height, and only reveal 1 cell after they have landed.
