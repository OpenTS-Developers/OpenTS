---
key: InfantryExplode
summary: The animation that replaces infantry killed by a warhead with InfDeath=3. Jumpjet infantry and cyborgs normally use it with every warhead.
section: destruction-and-debris#infantry-deaths
see_also: [InfDeath, Cyborg, DeadBodies, FlamingInfantry]
when_omitted:
  kind: value
  value: none
---

:::danger
Always set an animation, or the game crashes when infantry dies this way. Cyborgs and jumpjet infantry need it even if no warhead has [`InfDeath=3`](/keys/infdeath/).
:::

It also plays when a [cyborg](/systems/capture/#cyborgs) loses its legs.
