---
key: LightRedTint
summary: Amount of red that the light of a building adds to the terrain.
section: lighting#building-lights
see_also: [LightGreenTint, LightBlueTint, LightIntensity, LightVisibility]
when_omitted:
  kind: value
  value: "1000"
---

Set all three tints on every building with a light. The default of `1000` is so high that a missing `LightRedTint` normally makes the light bright red and the ground patchy.

`1` adds as much red as a map with [`Red=1`](/keys/red/) has. A negative value removes red.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the building, or it loses its decimals: `.7` becomes `0`, and `1.5` becomes `1`.
