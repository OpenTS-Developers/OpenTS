---
title: Fix a possible crash when a map is loaded while the old one still has superweapons
category: fix
release: 0.1.0
targets:
- type: system
  id: superweapons
  effect: changed
credit: [ZivDero, Rampastring]
---

When a map is loaded, the game removes all buildings of the old one, and this can stop or continue the charging of a superweapon. The game then tried to update the sidebar for a player who had already been removed. Now it skips this until there is a player again.
