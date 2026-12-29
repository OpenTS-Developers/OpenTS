---
title: Tiberium types are now recognized by their name, not by their number
category: fix
release: 0.2.0
targets:
- type: format
  id: rules-registries
  effect: changed
- type: system
  id: tiberium
  effect: changed
credit: [ZivDero]
---

To change a [Tiberium type](/systems/tiberium/#tiberium-types), a map or a later rules file now only needs its section. Before, it also had to list the type in its `[Tiberiums]`.

As in the [other lists](/formats/rules-registries/), the number in front of a type no longer matters. If a type with this number already existed, the game used to change that type and ignore the name.

There can be four types. Any further ones are now skipped, while a fifth type used to overwrite other data of the game.
