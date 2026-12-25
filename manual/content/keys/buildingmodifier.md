---
key: BuildingModifier
summary: Multiplies the damage a warhead deals to structures.
see_also: ["Verses", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
---

`BuildingModifier` multiplies the damage this warhead deals to structures, on top of the [`Verses`](/keys/verses/) entry for the target's armor class. It accepts a percentage or a plain fraction such as `0.5`.

```ini title="rules.ini"
[MySiegeWH] ; example WarheadType
BuildingModifier=200% ; structures take twice the damage
```

A vehicle that has [deployed into a structure](/keys/deploysinto/) counts as a structure until it packs up. To protect only deployed vehicles from an anti-structure warhead, give their structure types an [armor class of their own](/formats/rules-registries/#armor-types).

A wall is an overlay, so the key does not change damage to it.

The key also affects which weapon and target an object chooses. See [Modifiers by kind of object](/systems/warheads/#modifiers-by-kind-of-object).
