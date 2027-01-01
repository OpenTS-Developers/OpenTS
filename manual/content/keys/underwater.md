---
key: Underwater
summary: Makes the unit or building submerged while it is cloaked.
section: cloaking#submarines
see_also: [AS, Cloakable, Sinks, Wake]
when_omitted:
  kind: value
  value: "no"
---

A vehicle with `Underwater=yes` leaves no [wake](/keys/wake/), even while it is visible. When it is destroyed on water, it normally explodes instead of sinking, unless you set [`Sinks=yes`](/keys/sinks/).
