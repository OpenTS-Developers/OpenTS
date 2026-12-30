---
key: AIWallTowers
scope: side
label: Sides
summary: Lists the towers on which the AI of this side puts its base defenses.
section: ai-base-building#wall-towers
see_also: [WallTower, AIWallDefense, AIWallDefenseCoefficient]
when_omitted:
  kind: computed
  note: "The first side uses [`WallTower`](/keys/walltower/). Other sides have none."
---

A tower whose upgrades have `IsBaseDefense=yes` has to be in the list. Otherwise, the AI can choose one of these upgrades without having a tower for it, and then builds no defense.

Only the tower set as [`WallTower`](/keys/walltower/) can replace a finished wall section, and only if the wall is the 3rd overlay in `[OverlayTypes]` (`GAWALL`). For any other tower or wall, set [`AIWallDefense`](/keys/aiwalldefense/) and [`AIWallDefenseCoefficient`](/keys/aiwalldefensecoefficient/) to `0`, because the AI can't place these towers in its wall.

If a later file, such as a map, sets `WallTower`, it replaces the list of the first side.
