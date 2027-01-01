---
key: ExtraLight
summary: Makes the building brighter or darker than the ground it stands on.
section: building-animations#lighting-and-depth
see_also: ["TerrainPalette", "BibShape", "UnderDoorAnim"]
when_omitted:
  kind: value
  value: "0"
---

The value is added to the brightness of the ground, which is `1000` in normal light. The building doesn't get darker below a total of `0`, or brighter above about `2000`.

It has no effect on:

- the door of a factory ([`DoorAnim`](/keys/dooranim/))
- voxel turrets and barrels
- [gates](/systems/walls-and-gates/#gates) while they are open or moving
- buildings with [`TerrainPalette=yes`](/keys/terrainpalette/)
