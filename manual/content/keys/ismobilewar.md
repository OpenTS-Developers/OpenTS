---
key: IsMobileWar
summary: Makes the building a mobile war factory, which can undeploy in every type of game if it has UndeploysInto.
section: deploying#special-types
when_omitted:
  kind: value
  value: "no"
---

To build vehicles, it also needs [`Factory=UnitType`](/keys/factory/) and the other settings of a [war factory](/systems/production/#vehicles).

Each time it is deployed, it becomes the player's [primary factory](/systems/production/) for everything that it can build.

With `UndeploysInto`, engineers can't repair it. An engineer sent into a damaged mobile war factory is lost if the factory belongs to the player and captures it if it belongs to an ally.
