---
key: BaseArmor
summary: The armor type whose damage percentages this one uses if a warhead has none for it.
section: warheads#new-armor-types
see_also: ["Modifier", "Verses", "ForceFire", "PassiveAcquire", "Retaliate"]
when_omitted:
  kind: context-dependent
  note: The armor type uses its Modifier.
---

An armor type with `BaseArmor` ignores its own [`Modifier`](/keys/modifier/), [`ForceFire`](/keys/forcefire/#scope-armortype), [`PassiveAcquire`](/keys/passiveacquire/#scope-armortype) and [`Retaliate`](/keys/retaliate/#scope-armortype). It uses what the warhead has set for the base, or else the settings of the base.

The base can have a `BaseArmor` itself. The game then goes from one to the next until the warhead has a value for it.

Walls that [`Wood=yes`](/keys/wood/) should damage, and trees that should catch fire, need `wood` itself, not an armor type with `BaseArmor=wood`.

A later file can change `BaseArmor`, but not remove it: `BaseArmor=none` means the armor type `none`.
