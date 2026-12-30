---
title: Crates placed on a map now also appear in skirmish and multiplayer
category: feature
release: 0.2.0
breaking: true
migration:
- Remove the crate overlays from multiplayer maps that shouldn't have placed crates. Turning off the game option `Crates` doesn't remove them.
targets:
- type: system
  id: crates
  effect: changed
- type: key
  id: Crate
  effect: changed
credit: [ZivDero, Rampastring]
---

Before, crates that are [placed on the map](/systems/crates/#crate-overlays) were removed in all games except campaign missions. The game option `Crates` doesn't remove them, because it is only for [random crates](/systems/crates/#random-crates).
