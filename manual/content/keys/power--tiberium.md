---
key: Power
scope: tiberium
label: Tiberium types
summary: How much damage this Tiberium does to infantry walking on it, and how much it does when it explodes.
section: [tiberium#tiberium-poisoning, tiberium#chain-reactions]
when_omitted:
  kind: value
  value: "0"
---

With `0`, chain reactions do no damage, but walking on the Tiberium still does 1 point per step, unless you change [`DamageToInfantry`](/keys/damagetoinfantry/).

`Power` is also the damage for each unit of Tiberium in a [destroyed harvester](/systems/tiberium/#harvester-explosions). For a building with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype), it is added to the damage of the building's explosion, for each unit that the building stores.
