---
key: BridgeStrength
summary: How hard it is to damage a bridge. With a higher value, fewer explosions work.
section: terrain#bridges
see_also: ["DestroyableBridges", "IonCannonWarhead", "C4Warhead"]
when_omitted:
  kind: value
  value: "1000"
---

Damage above `BridgeStrength` always works. With `1`, every explosion with at least 2 damage does.

The weapon does its normal damage, with the bonuses of the unit that fires it. [`Verses`](/keys/verses/) have no effect on bridges.

Explosions with the [`IonCannonWarhead`](/keys/ioncannonwarhead/) always work, regardless of this value, and bring down a high bridge with a single hit.
