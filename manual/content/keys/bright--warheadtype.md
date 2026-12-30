---
key: Bright
scope: warheadtype
label: Warheads
summary: Explosions that don't come from a projectile, such as ion cannon strikes, light up the ground with a brief flash.
section: warheads#explosion-animations
see_also: [Explodes, IonStormWarhead, IonCannonWarhead, C4Warhead]
when_omitted:
  kind: value
  value: "no"
---

It also works for the lightning of ion storms and for units with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype).

The three trigger actions for [light flashes](/mapping/actions/taction-light-small/) only work if the [`C4Warhead`](/keys/c4warhead/) has `Bright=yes`.
