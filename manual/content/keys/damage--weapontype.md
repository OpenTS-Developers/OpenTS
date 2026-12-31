---
key: Damage
scope: weapontype
label: Weapons
summary: Damage of each shot. Negative values heal.
section: weapons#weapons
when_omitted:
  kind: value
  value: "0"
---

Positive values are multiplied by the `FirePower` of the [difficulty level](/keys/firepower-difficulty-settings/) and, outside of campaigns, of the [country](/keys/firepower-housetype/). Firepower crates and the `FIREPOWER` [ability](/keys/veteranabilities/) increase them further. None of this affects the negative values of [healing weapons](/systems/repair/#healing-weapons), or the [missiles](/systems/superweapons/#missiles) from silos, triggers and crates.

If the warhead has [`EMEffect=yes`](/keys/emeffect/), the value is the duration of the EMP in frames, and the shot does no damage.

With [`IsSonic=yes`](/keys/issonic/) or [`UseFireParticles=yes`](/keys/usefireparticles/), the shot itself does no damage either. A sonic wave does the [`AmbientDamage`](/keys/ambientdamage/) of the primary weapon. A flame does the damage of its [particles](/keys/damage/#scope-particletype).
