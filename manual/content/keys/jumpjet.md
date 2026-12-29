---
key: JumpJet
summary: Makes the infantry a jumpjet, which can fly.
section: locomotors#jumpjets
see_also: [Locomotor, MovementZone, InfantryExplode, "system:ion-storms", "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

It needs the Jumpjet locomotor. With the walk locomotor, the infantry accepts orders to places that it can't get to on foot, but only walks. If you set the locomotor without `JumpJet=yes`, it never walks and flies even the shortest distance.
