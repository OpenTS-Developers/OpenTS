---
key: Organic
summary: Infantry with this warhead on its primary weapon only looks for infantry when it chooses targets on its own.
see_also: ["Verses", "PassiveAcquire"]
when_omitted:
  kind: computed
  note: "`yes` if the warhead has exactly `0%` against `heavy`, otherwise `no`."
---

The player can still order it to attack anything else, and the damage doesn't change. AI infantry with [`C4`](/keys/c4/) also looks for buildings.

With `0%` against `heavy`, the default is `yes`, and the infantry also ignores light vehicles. If infantry should attack those by itself, set `Organic=no`, and use [`PassiveAcquire`](/keys/passiveacquire/#scope-warheadtype) to exclude the armor types that the weapon can't damage.

`Organic` has no effect on healing weapons. [`Mechanic`](/keys/mechanic/) and [`OmniHealer`](/keys/omnihealer/) determine what these heal.
