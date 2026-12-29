---
key: IsLaser
summary: Shows a laser beam from the barrel to the target.
section: firing-geometry#lasers
see_also: ["LaserInnerColor", "LaserOuterColor", "LaserOuterSpread", "LaserDuration", "IsBigLaser", "Charges"]
when_omitted:
  kind: value
  value: "no"
---

The beam always goes to the center of the target, even through hills and buildings.

If the unit has an [`Elite`](/keys/elite/) weapon, the beam uses its colors and duration at elite rank, so set them there too.
