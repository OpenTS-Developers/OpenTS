---
key: Spread
scope: warheadtype
label: Warheads
summary: How slowly the damage drops with the distance from the explosion.
section: warheads#explosion-damage
see_also: [CellSpread]
when_omitted:
  kind: value
  value: "1"
---

The damage is divided by a number that grows with the distance:

```text
divisor = distance in leptons / (3 × Spread), rounded down, from 1 to 16
damage  = full damage / divisor, rounded down
```

A cell is 256 leptons. With `Spread=0`, the distance is divided by `2`. With a negative value, the damage is the same at every distance.

With [`CellSpread`](/keys/cellspread/), `Spread` has no effect on the damage.

If the warhead has [`EMEffect=yes`](/keys/emeffect/), `Spread` is the radius of the [EMP](/systems/emp-pulse/) in cells.
