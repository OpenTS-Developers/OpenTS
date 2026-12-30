---
key: PowersUpToLevel
summary: How many upgrade slots the upgrade takes. For a wall tower, it also selects the turret.
section: [base-adjacency#upgrades, base-adjacency#wall-tower-upgrades]
when_omitted:
  kind: value
  value: "-1"
---

With `-1`, the upgrade takes the next free slot. With `1`, `2` or `3`, it takes this many slots, or all of them if there are fewer, and can only be placed on a building that has no upgrades yet. With any other number, the upgrade can't be placed.

:::danger
Only use `2` and `3` for upgrades with `Turret=yes` on the [`WallTower`](/keys/walltower/). Otherwise, the game can crash when the upgrade and then the building are sold, even by the AI.
:::
