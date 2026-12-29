---
key: Buildup
summary: SHP file with the construction animation of the building.
section: building-animations#construction-animation
see_also: ["BuildupTime", "DemandLoadBuildup", "GateStages", "Unsellable", "system:production"]
when_omitted:
  kind: value
  value: ""
  note: The building has no construction animation.
---

With only one image, the construction normally never ends.

If the building has [`Theater=yes`](/keys/theater/), also set [`DemandLoadBuildup=yes`](/keys/demandloadbuildup/). Otherwise, the animation shows its shadow frames as images at the end and ignores [`BuildupTime`](/keys/builduptime/).

Without a buildup, the AI and triggers normally can't sell the building either. If only players shouldn't be able to sell it, set [`Unsellable=yes`](/keys/unsellable/) instead.
