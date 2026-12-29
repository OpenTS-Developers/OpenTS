---
key: ManualControl
summary: Makes a chemical missile charge with harvested veins instead of automatically.
section: superweapons#charging-with-veins
see_also: [WeedCapacity, RechargeTime, IsPowered]
when_omitted:
  kind: value
  value: "no"
---

Only use it with `Type=ChemMissile`. Superweapons of other types never charge with `ManualControl=yes`.

Set [`IsPowered=no`](/keys/ispowered/) too. Otherwise, a missile that is ready during low power can't be fired even after power returns, and one that is charging has to wait until the storage is full again.

If players can harvest veins, always set `ManualControl=yes` for a chemical missile. With `no`, it charges automatically, but starts again from the beginning whenever the storage is full.

Give each player only one chemical missile, because full storage only charges one of them.
