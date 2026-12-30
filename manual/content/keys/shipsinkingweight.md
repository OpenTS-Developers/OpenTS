---
key: ShipSinkingWeight
summary: The lowest Weight with which naval vehicles sink when they are destroyed. Lighter ones explode.
section: destruction-and-debris#sinking-ships
see_also: ["Sinks", "Weight", "Naval"]
when_omitted:
  kind: value
  value: "3"
---

With `0`, all naval vehicles sink, except those with [`Underwater=yes`](/keys/underwater/). [`Sinks`](/keys/sinks/) changes this for a single vehicle.
