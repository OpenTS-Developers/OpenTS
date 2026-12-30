---
key: AllowedToStartInMultiplayer
summary: Lets this vehicle or infantry be among the random units at the start of a skirmish or multiplayer match.
section: starting-forces#starting-units
see_also: [BaseUnit, Cost, TechLevel, Owner]
when_omitted:
  kind: value
  value: "yes"
---

Set it to `no` for units that nobody should start with, such as civilians or special units of a mission. A [`TechLevel`](/keys/techlevel/#scope-aircrafttype) of `-1` isn't enough to exclude them.

With `no`, the unit's `Cost` doesn't count toward the average price either. With `yes`, it does, even if no player can get the unit because of its `TechLevel` or [`Owner`](/keys/owner/). So an expensive unit with `yes` normally gives everyone more units.

:::danger
Set it to `no` for units with a [`Cost`](/keys/cost/#scope-aircrafttype) of `0` or less, or players may start with far too many units.
:::

The vehicles in [`BaseUnit`](/keys/baseunit/) are never among the random units, and their price doesn't count.
