---
key: CollateralDamageCoefficient
summary: Multiplier for the damage and radius of the explosion when a unit or building with Explodes=yes is destroyed.
section: destruction-and-debris#exploding-units-and-buildings
see_also: [Explodes, Strength, ExpSpread, Cyborg, Storage]
when_omitted:
  kind: context-dependent
  note: "`1`, or `.66` for infantry. Cyborgs can have a lower default, so always set it for them."
---

:::caution
This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the unit or building, or it is reset to the default.
:::

It is multiplied by the [`Strength`](/keys/strength/#scope-aircrafttype) of the unit or building. With `0`, the explosion of a unit does no damage. Don't use negative values, because the explosion then heals and can crash the game.

For buildings, the Tiberium that they [store](/keys/storage/) is added: the amount of each type, multiplied by its [`Power`](/keys/power/#scope-tiberium). This doesn't depend on `CollateralDamageCoefficient`, so the explosion of a full silo does damage even with `0`.
