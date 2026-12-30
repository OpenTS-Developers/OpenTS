---
key: TiberiumSpawnType
summary: The Tiberium overlay that a debris or meteor animation plants when it lands.
section: debris#tiberium
see_also: ["IsTiberium", "TiberiumSpreadRadius", "system:tiberium"]
when_omitted:
  kind: value
  value: none
---

Set the first overlay of a Tiberium type, such as `TIB01`. Each cell gets this overlay or one of the three after it in `[OverlayTypes]`, at random, so all four have to belong to the same type.

:::danger
The overlay has to be in `[OverlayTypes]`, with at least three others after it, or the game can crash when the animation lands.
:::
