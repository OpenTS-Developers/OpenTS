---
key: ColorList
summary: Colors that a spark or a particle of a railgun trail goes through.
section: particle-systems#colors
see_also: ["ColorSpeed", "StartColor1", "StartColor2", "BehavesLike"]
when_omitted:
  kind: value
  value: ""
---

:::danger
Set at least two colors, or the game can crash when the particle is visible. This is a [resetting key](/formats/ini-syntax/#resetting-keys): repeat it in every rules file or map that has the section of the particle, or the list is empty.
:::

Put each color in parentheses, and don't use spaces between them. After a space, the red of the next color is read as `0`.
