---
key: Wall
scope: buildingtype
label: Buildings
summary: Makes the building a wall, which turns into an overlay when it is placed.
section: walls-and-gates#walls
when_omitted:
  kind: value
  value: "no"
---

Unlike other buildings, a wall can also be placed near the player's own walls, within its [`Adjacent`](/keys/adjacent/) range. Its build time is multiplied by [`WallBuildSpeedCoefficient`](/keys/wallbuildspeedcoefficient/).

:::danger
Every building with `Wall=yes` needs a [`ToOverlay`](/keys/tooverlay/), or the game crashes when it is placed.
:::
