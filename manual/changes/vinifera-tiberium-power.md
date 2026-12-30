---
title: Fix the Tiberium type Vinifera ignoring its Power
category: fix
release: 0.1.0
targets:
- type: key
  id: Power
  scope: tiberium
  effect: changed
credit: [ZivDero, AlexB, Rampastring]
---

A Tiberium type with the ID `Vinifera` now uses the [`Power`](/keys/power/#scope-tiberium) from its section in `rules.ini`. Before, it was always `17`. Without `Power` in the section, it is now `0`, as for all other types.
