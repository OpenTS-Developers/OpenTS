---
key: DropPodHeight
summary: Height above the ground at which drop pods appear, in leptons.
section: drop-pods#flight
see_also: [DropPodAngle, DropPodSpeed]
when_omitted:
  kind: value
  value: "1500"
---

With a higher value, the fall takes longer, and the pod starts further to the side.

A lower value doesn't make the landing slower. Lower [`DropPodSpeed`](/keys/droppodspeed/) for that.
