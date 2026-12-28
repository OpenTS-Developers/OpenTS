---
key: PercentAtMax
summary: The share of a warhead's damage that is left at the edge of its CellSpread radius.
see_also: ["CellSpread", "MinDamage", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
  note: Every target in the radius takes the same share.
---

`PercentAtMax` sets how much of a blast's damage is left at the edge of its [`CellSpread`](/keys/cellspread/) radius. Between the impact and the edge, the damage falls evenly. It accepts a percentage or a plain fraction such as `0.25`.

```ini title="rules.ini"
[MyArtilleryWH] ; example WarheadType
CellSpread=2
PercentAtMax=50% ; 75% of the damage is left at one cell, 50% at two
```

The key does nothing unless the warhead's `CellSpread` is above `0`.

At `0%`, a target at the edge takes only the [`MinDamage`](/keys/mindamage/) floor. A value above `100%` makes the damage grow toward the edge. A negative value makes it reach zero before the edge, and the targets beyond that point take only the floor.
