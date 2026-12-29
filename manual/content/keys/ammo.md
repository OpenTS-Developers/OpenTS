---
key: Ammo
summary: How many shots a unit or building has, or how many infantry units a hospital can heal or an armory can promote.
section: weapons#ammo
when_omitted:
  kind: value
  value: "-1"
---

With `0`, a unit or building never fires.

**Buildings** with more than one round ignore the [`ROF`](/keys/rof/#scope-weapontype) of their weapon until the last one. They fire a shot nearly every frame and only have to reload after the last one.

**Infantry** only reloads when it is out of ammo and its fear drops back to zero. With [`Fraidycat=yes`](/keys/fraidycat/), it panics when it fires the last round, and normally reloads 255 frames later. Other infantry usually has to take damage first. With [`Fearless=yes`](/keys/fearless/) or [`Doggie=yes`](/keys/doggie/), it never reloads.

**Aircraft** use one round for each [`Salvo`](/keys/salvo/), regardless of how many shots that has.

**Hospitals and armories** ([`Hospital`](/keys/hospital/), [`Armory`](/keys/armory/)) use one round for each infantry unit that they heal or promote, and never reload. With `0`, nobody can enter.
