---
key: DeploysInto
summary: Building that the vehicle deploys into.
section: deploying#deploying
see_also: ["UndeploysInto", "BaseUnit"]
when_omitted:
  kind: value
  value: none
---

If the vehicle has a [`BuildLimit`](/keys/buildlimit/) above `0`, the deployed buildings count too.

Don't set `DeploysInto` on a vehicle with one of these settings:

- [`Passengers`](/keys/passengers/) above `0`: the player can only unload it, not deploy it, and if it deploys on the `Hunt` mission, its passengers are lost.
- [`Harvester=yes`](/keys/harvester/#scope-unittype) or [`Weeder=yes`](/keys/weeder/#scope-unittype): the player can't deploy it either.
- [`IsMobileEMP=yes`](/keys/ismobileemp/): it deploys and never fires its EMP.
