---
key: LightBlueTint
summary: Amount of blue that the light of a building adds to the terrain.
section: lighting#building-lights
see_also: [LightRedTint, LightGreenTint, LightIntensity, LightVisibility]
when_omitted:
  kind: value
  value: "1000"
---

Set all three tints on every building with a light. The default of `1000` is so high that a missing `LightBlueTint` normally makes the light bright blue and the ground patchy.

`1` adds as much blue as a map with [`Blue=1`](/keys/blue/) has. A negative value removes blue.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the building, or it loses its decimals: `.7` becomes `0`, and `1.5` becomes `1`.
