---
key: CellAnimChance
summary: The chance that a blast starts an animation on a cell.
see_also: ["CellAnim", "CellAnimPercentAtMax", "CellSpread", "system:warheads"]
when_omitted:
  kind: value
  value: "0%"
---

`CellAnimChance` is the chance that a blast from this warhead starts an animation on a cell it affects. It accepts a percentage or a plain fraction such as `0.25`. A value below `0%` counts as `0%`, and one above `100%` as `100%`.

```ini title="rules.ini"
[MyFlameWH] ; example WarheadType
CellSpread=2
CellAnimChance=40%
CellAnim=MYFIRE_SM,MYFIRE_MD ; example AnimTypes
```

The animation is picked at random from the warhead's [`CellAnim`](/keys/cellanim/#scope-warheadtype) list, or from [`OnFire`](/keys/onfire/) when that list is empty. It starts at ground level in the center of the cell.

With [`CellSpread`](/keys/cellspread/) at `0` or more, every cell in the radius gets its own roll, and [`CellAnimPercentAtMax`](/keys/cellanimpercentatmax/) can lower the chance toward the edge. Without `CellSpread`, only the cell the blast lands in gets a roll, at the full chance.

The roll does not depend on whether the cell got a scorch mark or a crater. The kind of ground does not matter either, so flames can appear on water. The blast must be close to the ground, as [Marks and animations on cells](/systems/warheads/#marks-and-animations-on-cells) explains.

:::danger[Leave this off a FlameDamage2 warhead with a radius]
Do not set `CellAnimChance` on the [`FlameDamage2`](/keys/flamedamage2/) warhead, which is `Fire2` in the stock rules, if that warhead has a `CellSpread` above `0`. A damaging animation, such as a fire, deals its damage as blasts from that warhead, so each fire can start several more until the game hangs. `CellSpread=2` with `CellAnimChance=30%` hung the game after a single fire.
:::
