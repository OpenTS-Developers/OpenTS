---
key: MaximumBaseDefenseValue
summary: The highest rating that a base defense can get when the AI chooses one.
section: ai-base-building#base-defenses
when_omitted:
  kind: value
  value: "60"
---

The AI rates a defense against aircraft, vehicles and infantry separately. The rating is roughly the damage that its `Primary` does in 40 frames:

```text
rating = Damage × 40 / ROF × Verses × modifier
```

The `Verses` are those against `heavy` for aircraft and vehicles, and against `none` for infantry. The modifier is the [`AircraftModifier`](/keys/aircraftmodifier/), [`VehicleModifier`](/keys/vehiclemodifier/) or [`InfantryModifier`](/keys/infantrymodifier/) of the warhead.

If all defenses reach the maximum, only their cost matters. With a higher maximum, the AI then chooses the strong ones more often. With `0`, the AI doesn't choose any base defenses. It only builds those that are in the [plan of a map](/systems/ai-base-building/#base-plans-in-maps) by name.
