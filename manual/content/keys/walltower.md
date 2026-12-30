---
key: WallTower
summary: The tower that connects to GDI walls and sandbags on all four sides.
section: walls-and-gates#wall-connections
when_omitted:
  kind: value
  value: none
---

It is also the tower that the AI of the first side builds, unless its side has its own list in [`AIWallTowers`](/keys/aiwalltowers/).

Leave [`IsBaseDefense=no`](/keys/isbasedefense/#scope-buildingtype) on the tower, or the game can crash when the AI takes over the base of a player.

When the tower is destroyed or sold, the undamaged wall sections to its north, east, south and west are hit with 200 damage. If the [`Strength`](/keys/strength/#scope-overlaytype) of the wall is 200 or less, they always lose a damage level.
