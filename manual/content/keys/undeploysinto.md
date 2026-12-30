---
key: UndeploysInto
summary: Vehicle that the building undeploys into.
section: deploying#undeploying
see_also: ["DeploysInto", "UnloadingClass", AltToRally]
when_omitted:
  kind: value
  value: none
---

Without [`ConstructionYard=yes`](/keys/constructionyard/), the building is treated as a [deployed vehicle](/systems/deploying/#deployed-vehicles). Players can't sell it, for example.

Don't combine it with [`Upgrades`](/keys/upgrades/), because each undeploy order then only sells one upgrade, until none are left.

If there is no room for the vehicle, the player gets the refund for the building instead.
