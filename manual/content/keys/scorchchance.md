---
key: ScorchChance
summary: The chance that a blast leaves a scorch mark on a cell.
see_also: ["ScorchPercentAtMax", "CraterChance", "CellSpread", "Burn", "system:warheads"]
when_omitted:
  kind: value
  value: "0%"
---

`ScorchChance` is the chance that a blast from this warhead leaves a scorch mark on a cell it affects. It accepts a percentage or a plain fraction such as `0.25`. A value below `0%` counts as `0%`, and one above `100%` as `100%`.

```ini title="rules.ini"
[MyFlameWH] ; example WarheadType
CellSpread=2
ScorchChance=60% ; at the impact
ScorchPercentAtMax=50% ; 30% at two cells
```

With [`CellSpread`](/keys/cellspread/) at `0` or more, every cell in the radius gets its own roll, and [`ScorchPercentAtMax`](/keys/scorchpercentatmax/) can lower the chance toward the edge. Without `CellSpread`, only the cell the blast lands in gets a roll, at the full chance.

The mark is picked from the smudge types with [`Burn=yes`](/keys/burn/) that fit the cell. If none fits, the cell gets no mark. A cell whose scorch roll succeeds never gets a [`CraterChance`](/keys/craterchance/) roll from the same blast, even when no scorch mark fit.

The blast must be close to the ground. [Marks and animations on cells](/systems/warheads/#marks-and-animations-on-cells) gives the limit and the order of the rolls.

Animations in the warhead's [`AnimList`](/keys/animlist/) that set [`Scorch=yes`](/keys/scorch/) still leave their own marks.
