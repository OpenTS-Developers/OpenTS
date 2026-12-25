---
key: TerrainModifier
summary: Multiplies the damage a warhead deals to terrain objects, such as trees.
see_also: ["Verses", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
---

`TerrainModifier` multiplies the damage this warhead deals to terrain objects, such as trees, on top of the [`Verses`](/keys/verses/) entry for the target's armor class. It accepts a percentage or a plain fraction such as `0.5`.

```ini title="rules.ini"
[MyFireWH] ; example WarheadType
TerrainModifier=300% ; terrain objects take three times the damage
```

The key only scales damage. A warhead that [cannot damage a terrain object](/keys/wood/) still does nothing to it.

The key also affects which weapon and target an object chooses. See [Modifiers by kind of object](/systems/warheads/#modifiers-by-kind-of-object).
