---
key: Sinks
summary: The vehicle sinks instead of exploding when it is destroyed on water.
section: destruction-and-debris#sinking-ships
see_also: ["ShipSinkingWeight", "Naval", "Underwater", "DeathFrames"]
when_omitted:
  kind: context-dependent
  note: "`yes` for vehicles with `Naval=yes` and a `Weight` of at least `ShipSinkingWeight`, unless they have `Underwater=yes`. `no` for all others."
---

It also works without `Naval=yes`, such as on amphibious vehicles. They only sink on water: on land, a beach or a bridge, they explode.

With [`DeathFrames`](/keys/deathframes/) in its artwork, a vehicle leaves a wreck instead.

`Sinks=no` doesn't stop a vehicle from sinking when it [breaks through ice](/keys/icebreakingweight/).
