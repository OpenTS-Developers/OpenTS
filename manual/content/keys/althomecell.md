---
key: AltHomeCell
summary: Waypoint where the view starts in a mission if global variable 0 is set.
section: mission-settings#starting-view
see_also: [HomeCell]
when_omitted:
  kind: value
  value: "98"
---

The map needs this waypoint. If it is missing, the view normally starts near the edge of the map, or in the middle if [`HomeCell`](/keys/homecell/) has the same number.

Setting the variable during this mission only has an effect on the next one.

:::danger
Don't use a number below `0` or above `100`, or the game can crash.
:::
