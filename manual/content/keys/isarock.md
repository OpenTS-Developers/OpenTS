---
key: IsARock
summary: "Units on a slope beside this overlay aren't hidden by it."
section: terrain#drawing-order
see_also: [DrawFlat, High]
when_omitted:
  kind: value
  value: "no"
---

Use it for rocks next to slopes, together with [`DrawFlat=no`](/keys/drawflat/).

`IsARock` only works if the overlay is directly below the unit on the screen or to its lower left or lower right. An overlay in another of these three cells can prevent `IsARock` from taking effect.
