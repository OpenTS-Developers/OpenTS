---
key: Salvo
scope: aircrafttype
label: Aircraft
summary: Number of shots that an aircraft can fire with one round of ammo.
section: aircraft-operations#attacking
when_omitted:
  kind: value
  value: "-1"
  note: "`0` and negative numbers do the same: 2 shots for an aircraft that hovers, and 5 for one that strafes."
---

Each shot of a [`Burst`](/keys/burst/) counts. If `Burst` is higher than `Salvo`, the burst continues with the next salvo.

The round is used up when the salvo starts. If the aircraft loses its target or gets another order, the rest of the salvo is lost.

A strafing aircraft tries to fire once every [`ROF`](/keys/rof/#scope-weapontype) frames, even within a burst. It only turns around after the last try, and tries count even when the target is already out of range. So with a long `ROF`, use a low `Salvo`, or the aircraft flies far past its target without firing.
