---
key: Airburst
summary: Makes a homing projectile fly high and explode above its target.
section: projectile-flight#flight-height
see_also: [Splits, AirburstWeapon, Cluster, VeryHigh, ROT]
when_omitted:
  kind: value
  value: "no"
---

:::danger
`Airburst=yes` also turns on [`Splits`](/keys/splits/), and a projectile that splits without an [`AirburstWeapon`](/keys/airburstweapon/) crashes the game. If you turn splitting off, repeat `Splits=no` in every rules file or map that has the section of the projectile, because `Splits` is a [resetting key](/formats/ini-syntax/#resetting-keys).
:::

With [`Splits=no`](/keys/splits/), it usually does no damage to units on the ground, because it explodes too high above them. But a building directly below takes the full damage.

A homing projectile that flies in circles normally explodes after a while, but not with `Airburst=yes`. Set [`Ranged=yes`](/keys/ranged/) to limit its flight.
