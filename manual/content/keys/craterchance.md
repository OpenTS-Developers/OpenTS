---
key: CraterChance
summary: The chance that a blast leaves a crater on a cell that it does not scorch.
see_also: ["CraterPercentAtMax", "ScorchChance", "CellSpread", "Crater", "system:warheads"]
when_omitted:
  kind: value
  value: "0%"
---

`CraterChance` is the chance that a blast from this warhead leaves a crater on a cell it affects. The roll is made only when the cell's [`ScorchChance`](/keys/scorchchance/) roll failed, so one blast never leaves both on a cell. It accepts a percentage or a plain fraction such as `0.25`. A value below `0%` counts as `0%`, and one above `100%` as `100%`.

```ini title="rules.ini"
[MyShellWH] ; example WarheadType
ScorchChance=50%
CraterChance=50% ; half of the remaining half, so 25% overall
```

With [`CellSpread`](/keys/cellspread/) at `0` or more, every cell in the radius gets its own roll, and [`CraterPercentAtMax`](/keys/craterpercentatmax/) can lower the chance toward the edge. Without `CellSpread`, only the cell the blast lands in gets a roll, at the full chance.

The crater is picked from the smudge types with [`Crater=yes`](/keys/crater/#scope-smudgetype) that fit the cell. If none fits, the cell gets no crater. It is a flat mark that does not change the height of the ground; [`Deform`](/keys/deform/) does that.

The blast must be close to the ground. [Marks and animations on cells](/systems/warheads/#marks-and-animations-on-cells) gives the limit and the order of the rolls.
