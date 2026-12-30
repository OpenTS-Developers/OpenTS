---
title: Armor crates now multiply the armor, so a value of 2 halves the damage
category: fix
release: 0.1.0
breaking: true
migration:
- In `[Powerups]`, replace the last value of `Armor` with its reciprocal (1 divided by it) if armor crates should work as before. For example, change `Armor=33,ARMOR,0.5` to `Armor=33,ARMOR,2`.
- If the third value of `Armor` in `[Powerups]` is `0`, replace it with a number above `0`. Otherwise the game divides by zero when a unit with this bonus is damaged.
targets:
- type: system
  id: crates
  effect: changed
credit: [ZivDero, Iran]
---

The third value of `Armor` in [`[Powerups]`](/formats/powerups/) now multiplies the [armor](/systems/crates/#armor-speed-and-firepower) of the units and buildings near the crate that don't have this bonus yet. With `2`, they take half the damage, and with `0.5` twice as much. Before, it was the other way round.
