---
key: LightIntensity
summary: How much brighter the light of a building makes the cells around it, as a fraction of normal brightness.
section: lighting#building-lights
see_also: [LightVisibility, LightRedTint, LightGreenTint, LightBlueTint, HasSpotlight, "system:power"]
when_omitted:
  kind: value
  value: "0"
---

`0` turns off the whole light, even if it has tints. For a light that only adds a color, use a small value such as `.01`, but at least `.001`. A negative value makes the surroundings darker.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the building, or it loses its decimals: `.2` becomes `0`, and the light is gone.
