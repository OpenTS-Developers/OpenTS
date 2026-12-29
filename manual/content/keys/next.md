---
key: Next
summary: Animation that this one turns into when it ends.
section: animations#next-animation
see_also: ["LoopCount", "Start", "Surface", "Rate", "End"]
when_omitted:
  kind: value
  value: "none"
---

The next animation needs [`Start=0`](/keys/start/), or it begins with the wrong frame. Don't set [`Reverse=yes`](/keys/reverse/) on either of the two: the next animation would play in the wrong direction, and can stay on the map as an invisible animation that never ends.

[`Surface`](/keys/surface/) and [`YSortAdjust`](/keys/ysortadjust/) of the first animation also apply to the next one. If the first one is thrown through the air, such as with [`Bouncer=yes`](/keys/bouncer/), the next one continues the flight.
