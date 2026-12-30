---
key: Size
scope: scenarios
label: Maps
summary: Width and height of the whole map in cells.
section: mission-settings#map-area
see_also: [LocalSize]
when_omitted:
  kind: value
  value: "1,1,50,50"
---

Only the last two numbers matter. Write `0,0` for the others.

:::danger
Together, the width and the height can't be more than 512, or the game can crash.
:::
