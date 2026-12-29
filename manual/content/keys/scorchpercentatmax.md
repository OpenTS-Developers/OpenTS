---
key: ScorchPercentAtMax
summary: The share of ScorchChance that is left at the edge of a warhead's CellSpread radius.
see_also: ["ScorchChance", "CellSpread", "PercentAtMax", "system:warheads"]
when_omitted:
  kind: value
  value: "100%"
  note: Every cell in the radius has the same chance.
---

`ScorchPercentAtMax` sets how much of [`ScorchChance`](/keys/scorchchance/) is left at the edge of the warhead's [`CellSpread`](/keys/cellspread/) radius. Between the impact and the edge, the chance of a scorch mark falls evenly. It accepts a percentage or a plain fraction such as `0.25`.

```ini title="rules.ini"
[MyArtilleryWH] ; example WarheadType
CellSpread=2
ScorchChance=80%
ScorchPercentAtMax=25% ; 50% at one cell, 20% at two
```

The key does nothing unless `CellSpread` is above `0`. A value above `100%` makes the chance grow toward the edge, up to `100%`. A negative value makes it reach zero before the edge.
