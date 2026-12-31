---
key: DestroyableBridges
summary: Sets whether explosions can damage the bridges of a mission.
section: terrain#bridges
see_also: [BridgeStrength, IonCannonWarhead, C4Warhead]
when_omitted:
  kind: value
  value: "yes"
---

It only works in the map of a campaign mission, not in `rules.ini`.

With `no`, you can still blow up a bridge with the trigger actions [Destroy attached building](/mapping/actions/taction-destroy-object/) and [Apply 100 damage at...](/mapping/actions/taction-damage/). So a mission can protect a bridge from weapons until a trigger destroys it.
