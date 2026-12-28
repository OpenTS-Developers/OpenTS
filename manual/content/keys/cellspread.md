---
key: CellSpread
summary: The radius of a warhead's blast in cells, with damage that falls evenly toward the edge.
see_also: ["PercentAtMax", "Spread", "MinDamage", "system:warheads"]
when_omitted:
  kind: value
  value: "-1"
  note: The blast reaches one and a half cells, and Spread thins its damage.
---

`CellSpread` sets how far a blast from this warhead reaches, in cells. It accepts fractions such as `1.5`. Damage falls evenly from the full amount at the impact to the [`PercentAtMax`](/keys/percentatmax/) share at the edge.

```ini title="rules.ini"
[MyArtilleryWH] ; example WarheadType
CellSpread=3 ; damages objects up to three cells away
PercentAtMax=25% ; a quarter of the damage is left at three cells
```

With a value of `0` or more, the warhead's [`Spread`](/keys/spread/#scope-warheadtype) no longer affects blast damage. The blast can also damage walls and set off Tiberium in every cell it reaches, instead of only the cell it lands in. [Blasts with a radius in cells](/systems/warheads/#blasts-with-a-radius-in-cells) gives the formula and shows how distance is measured.

At `0`, the blast damages only an object exactly at the impact point, or a structure standing in the impact's cell. Use a small radius such as `0.5` for a shot that should still damage a target it narrowly misses.

A negative value turns the radius off, so `Spread` applies again. A value above `1024` counts as `1024`, which is wider than any map.

`CellSpread` does not change the radius of an [`EMEffect=yes`](/keys/emeffect/) pulse or a [`Webby=yes`](/keys/webby/) web. The computer also ignores it when it rates a weapon, and still uses [`Spread`](/keys/spread/#scope-warheadtype) for that.
