---
key: DropPodAngle
summary: Angle at which drop pods fall, in radians.
section: drop-pods#flight
see_also: [DropPodHeight, DropPodSpeed]
when_omitted:
  kind: value
  value: "1.178"
---

45 degrees is `0.79` radians. Values outside the range from `0.393` (22.5 degrees) to `1.178` (67.5 degrees) are set to the nearest limit, so `45` gives the steepest fall.

With a lower value, the pod starts further to the side and takes longer to land. It is also more likely to hit a hill or cliff on its way and land there too early.
