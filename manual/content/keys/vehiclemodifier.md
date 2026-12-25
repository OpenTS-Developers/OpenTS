---
key: VehicleModifier
summary: Multiplies the damage a warhead deals to vehicles.
see_also: ["Verses", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
---

`VehicleModifier` multiplies the damage this warhead deals to vehicles, on top of the [`Verses`](/keys/verses/) entry for the target's armor class. It accepts a percentage or a plain fraction such as `0.5`.

```ini title="rules.ini"
[MyMineWH] ; example WarheadType
VehicleModifier=200% ; vehicles take twice the damage
```

A vehicle that has deployed into a structure, such as a Tick Tank that has dug in, uses [`BuildingModifier`](/keys/buildingmodifier/) until it packs up.

The key also affects which weapon and target an object chooses. See [Modifiers by kind of object](/systems/warheads/#modifiers-by-kind-of-object).
