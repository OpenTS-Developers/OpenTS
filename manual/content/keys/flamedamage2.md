---
key: FlameDamage2
summary: Warhead for the damage that animations such as fires do while they play, if they have none of their own.
section: animations#damage
see_also: ["FlameDamage", "Damage", "C4Warhead"]
when_omitted:
  kind: value
  value: none
---

Without it, animations without a [`Warhead`](/keys/warhead/#scope-animtype) do no damage while they play. An animation with the name `INVISO` always uses [`C4Warhead`](/keys/c4warhead/) instead.

[`FlameDamage`](/keys/flamedamage/) is only for napalm crates.
