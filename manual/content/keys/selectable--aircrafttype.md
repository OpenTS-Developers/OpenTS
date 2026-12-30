---
key: Selectable
scope: aircrafttype
label: Units and buildings
summary: Whether players can select the unit or building.
section: band-selection#selecting
when_omitted:
  kind: context-dependent
  note: "`yes` for all units and buildings."
---

With `no`, the owner can't give a unit any orders. They also can't set the rally point of a factory, make it the primary one, or switch off a building in power mode, even with [`TogglePower=yes`](/keys/togglepower/). Repairing and selling buildings with the sidebar buttons still works.

Enemies can still attack it, because that depends on [`LegalTarget`](/keys/legaltarget/).

Aircraft with `Selectable=no` don't wait for orders. When they have nothing to do, they act by themselves, like those with [`Landable=no`](/keys/landable/).

`Selectable=no` also hides the health bar that appears under the mouse pointer.
