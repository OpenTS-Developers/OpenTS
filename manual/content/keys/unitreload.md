---
key: UnitReload
summary: Allows a building to rearm docked aircraft for free.
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "no"
---

Set `UnitReload=yes` on a helipad to rearm aircraft that land there. Each [`ReloadRate`](/keys/reloadrate/) interval, the building tries to restore one shot. [An aircraft with a target](/systems/repair/#unitreload-is-a-different-service) can stop gaining ammunition before it is full.

[`UnitRepair=yes`](/keys/unitrepair/) takes precedence over `UnitReload=yes`. A service depot can still [refill a vehicle's ammunition](/systems/repair/#what-a-depot-does-for-free) in one step if the vehicle has `ManualReload=yes`.

When another aircraft asks to dock, a fully armed aircraft parked on the pad moves to a nearby cell to make room. If the parked aircraft still needs ammunition, the building refuses the newcomer.
