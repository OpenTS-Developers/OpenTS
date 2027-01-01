---
key: FirePower
summary: Damage multiplier for the weapons of players and AI with this difficulty level.
section: difficulty#multipliers
when_omitted:
  kind: value
  value: "1"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `1`."
---

It multiplies the [`Damage`](/keys/damage/#scope-weapontype) of each shot and the [`AmbientDamage`](/keys/ambientdamage/) of railguns. If the shot of a normal weapon causes an [EMP](/systems/emp-pulse/#emp-weapons), this EMP lasts longer with a higher value.

It has no effect on:

- superweapons, including EMP cannons, and the pulse of a [mobile EMP](/systems/emp-pulse/#mobile-emp)
- healing weapons
- sonic weapons and weapons with [`UseFireParticles=yes`](/keys/usefireparticles/)
- the projectiles produced when a [projectile splits](/systems/projectile-flight/#splitting)
- explosions of destroyed units and buildings, and explosions from triggers
