---
key: NoMovingFire
summary: The vehicle only fires while it has no move order.
section: weapons#stopping-to-fire
see_also: ["DeployToFire", "Ammo", "Turret"]
when_omitted:
  kind: value
  value: "no"
---

It doesn't fire while something blocks its way either. When it has arrived, it can fire almost immediately, even if it hasn't finished [reloading](/keys/rof/#scope-weapontype).

A vehicle with limited [`Ammo`](/keys/ammo/) also reloads one round every 450 frames while it stands still. You can't change this time: [`ReloadRate`](/keys/reloadrate/) is only for aircraft. Don't combine it with [`ManualReload=yes`](/keys/manualreload/), or the vehicle normally reloads each round immediately after the shot.
