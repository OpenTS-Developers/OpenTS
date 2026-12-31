---
key: IsMobileStealth
summary: Lets a deployed vehicle, such as a mobile cloak generator, undeploy in every type of game.
section: cloaking#mobile-generators
see_also: [DeploysInto, UndeploysInto, CloakGenerator]
when_omitted:
  kind: value
  value: "no"
---

Without it, the building normally can't undeploy in missions. In skirmish and multiplayer, it only can if the option to redeploy MCVs is on, and the AI never undeploys it. With [`SensorArray=yes`](/keys/sensorarray/), the building can undeploy in every type of game, even without `IsMobileStealth=yes`.

With either key, the building also appears on the cell of the vehicle. Otherwise it normally is one cell further up on the screen.

With `IsMobileStealth=yes`, the building gives off sparks while it is disabled by an [EMP](/systems/emp-pulse/).

For the cloak field, set [`CloakGenerator=yes`](/keys/cloakgenerator/).
