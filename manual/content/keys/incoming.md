---
key: Incoming
summary: "Speed below which shots from infantry make units scatter, from 0 to 100."
section: movement-and-terrain#scattering
see_also: ["Speed", "Primary", "PlayerScatter", "Scatter"]
when_omitted:
  kind: value
  value: "0"
---

With `0`, units never scatter from shots by infantry. Shots by aircraft don't depend on this setting. Vehicles and buildings never cause scattering by firing, only by hitting.

For homing projectiles, those with a [`ROT`](/keys/rot/#scope-bullettype) above `0`, the value is compared with the [`Speed`](/keys/speed/#scope-weapontype) of the weapon. All others have a speed that depends on the weapon's [`Range`](/keys/range/#scope-weapontype), in cells, and on [`Gravity`](/keys/gravity/):

```text
speed = 6.85 × √(Range × Gravity)
```

The game rounds both speeds, so set `Incoming` at least 2 higher than the result. Projectiles with [`Floater=yes`](/keys/floater/) are slower than the formula says. The formula also applies to [instant hits](/systems/projectile-flight/#instant-hits), so with a high value, units scatter from machine guns too.

Only the [`Primary`](/keys/primary/) of the infantry counts, or its [`Elite`](/keys/elite/) weapon at elite rank if it has one, even if it fires its `Secondary`.
