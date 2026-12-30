---
title: Fix crates being replaced when the game option Crates is off
category: fix
release: 0.1.0
targets:
- type: system
  id: crates
  effect: changed
- type: key
  id: Crates
  effect: changed
credit: [ZivDero, Rampastring]
---

In skirmish and multiplayer, a crate that is picked up is now only replaced if the game option Crates is on and [`Crates`](/keys/crates/) in `[MultiplayerDefaults]` is `yes`. Before, a crate from a destroyed vehicle could bring random crates into a match without them.
