---
key: MaxXYVel
scope: animtype
label: Animations
summary: Highest sideways speed along each map axis, in leptons per frame. The actual speed is random.
section: debris#debris-animations
see_also: ["MinZVel", "Bouncer", "IsMeteor"]
when_omitted:
  kind: value
  value: "15"
---

:::danger
Set it to at least `0.5`, or the game crashes when the debris or meteor appears. With `0.5`, debris goes almost straight up.
:::
