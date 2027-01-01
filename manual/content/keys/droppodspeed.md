---
key: DropPodSpeed
summary: Lowest speed of a falling drop pod, in leptons per frame.
section: drop-pods#flight
see_also: [DropPodAngle, DropPodHeight]
when_omitted:
  kind: value
  value: "40"
---

Higher above the ground, the pod is usually faster than this, so a higher value may only change the last part of the fall. With `0`, the pod still lands, but is very slow just above the ground.
