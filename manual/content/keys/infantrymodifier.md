---
key: InfantryModifier
summary: Multiplies the damage a warhead deals to infantry.
see_also: ["Verses", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
---

`InfantryModifier` multiplies the damage this warhead deals to infantry, on top of the [`Verses`](/keys/verses/) entry for the target's armor class. It accepts a percentage or a plain fraction such as `0.5`.

```ini title="rules.ini"
[MyFlameWH] ; example WarheadType
InfantryModifier=150% ; infantry take half as much again
```

Every infantryman counts, whatever its armor class and however it moves, so jumpjet infantry use this key and not `AircraftModifier`. The [`ProneDamage`](/keys/pronedamage/) reduction for a prone infantryman applies before it.

The key also affects which weapon and target an object chooses. See [Modifiers by kind of object](/systems/warheads/#modifiers-by-kind-of-object).
