---
key: Buildup
summary: SHP file with the construction animation of the building.
section: building-animations#construction-animation
see_also: ["BuildupTime", "GateStages", "Unsellable", "system:production"]
when_omitted:
  kind: value
  value: ""
  note: The building has no construction animation.
---

With only one image, the construction normally never ends.

If the building has [`Theater=yes`](/keys/theater/), the game first looks for the file with the extension of the theater, such as `.TEM`, and then for the `.SHP`.

Without a buildup, the AI and triggers normally can't sell the building either. If only players shouldn't be able to sell it, set [`Unsellable=yes`](/keys/unsellable/) instead.
