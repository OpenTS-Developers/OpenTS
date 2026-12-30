---
key: AltHomeCell
summary: Waypoint where the view starts in a mission if global variable 0 is set.
section: mission-settings#starting-view
see_also: [HomeCell]
when_omitted:
  kind: value
  value: "98"
---

If the map doesn't place this waypoint, or the number is outside the range `0` to `32766`, the view starts in the middle of the map.

Setting the variable during this mission only has an effect on the next one.
