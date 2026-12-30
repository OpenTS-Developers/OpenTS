---
key: ConstructionYard
summary: Marks the building as a Construction Yard instead of a deployed vehicle.
section: production#construction-yards
when_omitted:
  kind: value
  value: "no"
---

This setting alone doesn't let the building build anything. That needs `Factory=BuildingType` and normally an entry in [`BuildConst`](/keys/buildconst/).

Without `ConstructionYard=yes`, a building with [`UndeploysInto`](/keys/undeploysinto/) is treated as a deployed vehicle. Players can't sell it, and the AI doesn't start its base when its MCV deploys there in a skirmish or multiplayer game.

A Construction Yard only undeploys for players, not for the AI, and only in skirmish and multiplayer games in which the option to redeploy MCVs is on. It also needs a [`Buildup`](/keys/buildup/) animation.

If a match allows building next to allies, `ConstructionYard=yes` also lets allies build next to it when [`BuildOffAllyAnyStructure=no`](/keys/buildoffallyanystructure/) is set.

The building plays its [`PreProductionAnim`](/keys/preproductionanim/) and [`ProductionAnim`](/keys/productionanim/) during the buildup of a new building.
