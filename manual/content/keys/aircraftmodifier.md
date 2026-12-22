---
key: AircraftModifier
summary: Multiplies the damage a warhead deals to aircraft.
see_also: ["Verses", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
---

`AircraftModifier` multiplies the damage this warhead deals to aircraft, on top of the [`Verses`](/keys/verses/) entry for the target's armor class. It accepts a percentage or a plain fraction such as `0.5`.

```ini title="rules.ini"
[MyFlakWH] ; example WarheadType
AircraftModifier=150% ; aircraft take half as much again
```

The key follows the object's type, not its height, so it also applies to an aircraft on the ground. Jumpjet infantry use [`InfantryModifier`](/keys/infantrymodifier/) even in the air.

The key also affects which weapon and target an object chooses. See [Modifiers by kind of object](/systems/warheads/#modifiers-by-kind-of-object).
