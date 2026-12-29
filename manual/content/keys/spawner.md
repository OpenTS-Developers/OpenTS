---
key: Spawner
summary: Whether firing the weapon sends out the firer's own aircraft in place of a projectile.
see_also: ["Spawns", "IonSensitive", "DecloakToFire", "system:aircraft-spawners"]
when_omitted:
  kind: value
  value: "no"
---

With `Spawner=yes`, firing the weapon gives its target to the firer's [aircraft](/systems/aircraft-spawners/). No projectile appears, no ammunition is spent and [`ROF`](/keys/rof/#scope-weapontype) does not apply. The weapon's [`Report`](/keys/report/#scope-weapontype) plays each time an aircraft launches.

The weapon never fires when the firer's type has no usable [`Spawns`](/keys/spawns/#scope-aircrafttype) and [`SpawnsNumber`](/keys/spawnsnumber/). When every aircraft has been destroyed, it waits until one is replaced.

The weapon still needs a `Projectile`, because the projectile decides which targets the weapon accepts. With [`IonSensitive=yes`](/keys/ionsensitive/), no aircraft launches during an ion storm.
