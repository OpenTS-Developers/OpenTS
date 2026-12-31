---
key: Upgrades
summary: How many upgrades fit on the building.
section: base-adjacency#upgrades
when_omitted:
  kind: value
  value: "0"
---

They can be the same or different ones. An upgrade with [`PowersUpToLevel`](/keys/powersuptolevel/) can take more than one slot.

:::danger
Set it to `1`, `2` or `3` on every building that has upgrades, except on the [`WallTower`](/keys/walltower/). With `0`, players can still place an upgrade, but it has no effect, and the game can crash. With more than `3`, it can crash after the fourth upgrade.
:::
